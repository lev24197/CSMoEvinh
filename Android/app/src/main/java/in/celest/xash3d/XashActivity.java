package in.celest.xash3d;

import static android.view.View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION;

import android.app.*;
import android.content.*;
import android.content.res.AssetManager;
import android.view.*;
import android.os.*;
import android.util.*;
import android.net.Uri;

import java.io.BufferedReader;
import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.InputStreamReader;
import java.io.PrintWriter;
import java.io.StringWriter;
import java.nio.charset.StandardCharsets;
import java.util.LinkedList;
import java.util.List;

import in.celest.xash3d.csbtem.BuildConfig;
import android.provider.Settings.Secure;

import org.libsdl.app.SDLActivity;
/**
 Xash Activity
 */
public class XashActivity extends SDLActivity {

	// Main components
	protected static XashActivity mSingleton;
	public static final String TAG = "CSMoE:XashActivity";
	public static Vibrator mVibrator;
	public static SharedPreferences mPref = null;
	public static AssetManager mAssetManager;
	private static boolean sNativeLoaded = false;

	public static native int  nativeGetBuildVersion();

	private void showCopyableDialog(final String title, final String body, final boolean exitOnClose)
	{
		runOnUiThread(new Runnable() {
			@Override
			public void run() {
				try {
					new AlertDialog.Builder(XashActivity.this)
						.setTitle(title)
						.setMessage(body)
						.setPositiveButton("Copy lỗi", new DialogInterface.OnClickListener() {
							@Override
							public void onClick(DialogInterface dialog, int which) {
								try {
									ClipboardManager cm = (ClipboardManager) getSystemService(Context.CLIPBOARD_SERVICE);
									if (cm != null) {
										cm.setPrimaryClip(ClipData.newPlainText("CSMoE Crash", body));
									}
								} catch (Throwable ignored) {}
								if (exitOnClose) finish();
							}
						})
						.setNegativeButton(exitOnClose ? "Thoát" : "Tiếp tục", new DialogInterface.OnClickListener() {
							@Override
							public void onClick(DialogInterface dialog, int which) {
								if (exitOnClose) finish();
							}
						})
						.setCancelable(!exitOnClose)
						.show();
				} catch (Throwable t) {
					Log.e(TAG, "Dialog failed: " + t.getMessage());
				}
			}
		});
	}

	private void saveFileText(String name, String text)
	{
		try {
			File dir = new File(getExternalFilesDir());
			File out = new File(dir, name);
			try (FileOutputStream fos = new FileOutputStream(out)) {
				fos.write(text.getBytes(StandardCharsets.UTF_8));
			}
		} catch (Throwable ignored) {}
	}

	private String readFileText(String name)
	{
		try {
			File f = new File(getExternalFilesDir(), name);
			if (!f.isFile()) return "";
			StringBuilder sb = new StringBuilder();
			try (BufferedReader br = new BufferedReader(new InputStreamReader(new java.io.FileInputStream(f), StandardCharsets.UTF_8))) {
				String line;
				while ((line = br.readLine()) != null && sb.length() < 4000) {
					sb.append(line).append('\n');
				}
			}
			return sb.toString();
		} catch (Throwable ignored) {
			return "";
		}
	}

	private String captureLogcatTail()
	{
		StringBuilder sb = new StringBuilder();
		try {
			java.lang.Process p = Runtime.getRuntime().exec(new String[] { "logcat", "-d", "-t", "60", "*:W" });
			try (BufferedReader br = new BufferedReader(new InputStreamReader(p.getInputStream(), StandardCharsets.UTF_8))) {
				String line;
				while ((line = br.readLine()) != null && sb.length() < 3000) {
					sb.append(line).append('\n');
				}
			}
			p.destroy();
		} catch (Throwable ignored) {}
		return sb.toString();
	}

	private void saveCrashText(String text)
	{
		saveFileText("last_crash.txt", text);
	}

	private void checkPreviousCrash()
	{
		if (Build.VERSION.SDK_INT < 30 || mPref == null)
			return;
		try {
			ActivityManager am = (ActivityManager) getSystemService(Context.ACTIVITY_SERVICE);
			if (am == null) return;
			List<ApplicationExitInfo> reasons = am.getHistoricalProcessExitReasons(getPackageName(), 0, 1);
			if (reasons == null || reasons.isEmpty()) return;
			ApplicationExitInfo info = reasons.get(0);
			int reason = info.getReason();
			boolean isCrash = (reason == ApplicationExitInfo.REASON_CRASH
				|| reason == ApplicationExitInfo.REASON_CRASH_NATIVE
				|| reason == ApplicationExitInfo.REASON_SIGNALED
				|| reason == ApplicationExitInfo.REASON_ANR);
			if (!isCrash) return;

			long ts = info.getTimestamp();
			long lastShown = mPref.getLong("last_crash_ts", 0L);
			if (ts <= lastShown) return;
			mPref.edit().putLong("last_crash_ts", ts).apply();

			StringBuilder sb = new StringBuilder();
			sb.append("Android ").append(Build.VERSION.RELEASE)
			  .append(" (API ").append(Build.VERSION.SDK_INT).append(") ")
			  .append(Build.MANUFACTURER).append(" ").append(Build.MODEL).append("\n");
			sb.append("Reason: ").append(reason)
			  .append(" Status: ").append(info.getStatus()).append("\n");
			if (info.getDescription() != null) {
				sb.append("Desc: ").append(info.getDescription()).append("\n");
			}
			String javaCrash = readFileText("java_crash.txt");
			if (!javaCrash.isEmpty()) {
				sb.append("\n--- java_crash.txt ---\n").append(javaCrash);
			}
			try (InputStream is = info.getTraceInputStream()) {
				if (is != null) {
					sb.append("\n--- system trace ---\n");
					BufferedReader br = new BufferedReader(new InputStreamReader(is, StandardCharsets.UTF_8));
					String line;
					int lines = 0;
					while ((line = br.readLine()) != null && lines < 45 && sb.length() < 3500) {
						sb.append(line).append('\n');
						lines++;
					}
				}
			} catch (Throwable ignored) {}
			String logcat = captureLogcatTail();
			if (!logcat.isEmpty()) {
				sb.append("\n--- logcat (*:W) ---\n").append(logcat);
			}

			String report = sb.toString();
			saveFileText("last_crash.txt", report);
			showCopyableDialog("Báo cáo lỗi lần chạy trước", report, false);
		} catch (Throwable t) {
			Log.w(TAG, "checkPreviousCrash error: " + t.getMessage());
		}
	}

	// Setup
	@Override
	protected void onCreate( Bundle savedInstanceState ) 
	{
		Log.v( TAG, "onCreate()" );
		
		// So we can call stuff from static callbacks
		mSingleton = this;

		// fullscreen (requestWindowFeature must run before super.onCreate)
		requestWindowFeature( Window.FEATURE_NO_TITLE );
		
		int flags = WindowManager.LayoutParams.FLAG_FULLSCREEN | 
			WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON;
		getWindow().setFlags( flags, flags );

		if (android.os.Build.VERSION.SDK_INT >= android.os.Build.VERSION_CODES.P) {
			WindowManager.LayoutParams lp = getWindow().getAttributes();
			lp.layoutInDisplayCutoutMode = WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES;
			getWindow().setAttributes(lp);
		}

		mVibrator = ( Vibrator )getSystemService( Context.VIBRATOR_SERVICE );
		mPref = this.getSharedPreferences( "engine", 0 );
		mAssetManager = this.getAssets();

		Thread.setDefaultUncaughtExceptionHandler(new Thread.UncaughtExceptionHandler() {
			final Thread.UncaughtExceptionHandler prev = Thread.getDefaultUncaughtExceptionHandler();
			@Override
			public void uncaughtException(Thread t, Throwable e) {
				StringWriter sw = new StringWriter();
				e.printStackTrace(new PrintWriter(sw));
				saveFileText("java_crash.txt", "Uncaught Java Exception on " + t.getName() + ":\n" + sw.toString());
				if (prev != null) prev.uncaughtException(t, e);
			}
		});

		Throwable loadError = null;
		if (!sNativeLoaded) {
			try {
				System.loadLibrary("UE4");
				sNativeLoaded = true;
			} catch (Throwable t) {
				loadError = t;
				Log.e(TAG, "Failed to load libUE4.so", t);
			}
		}

		if (sNativeLoaded) {
			try {
				nativeSetenv("XASH3D_BASEDIR", resolveBaseDir());
			} catch (Throwable t) {
				loadError = t;
				Log.e(TAG, "nativeSetenv failed", t);
			}
		}

		super.onCreate(savedInstanceState);

		try {
			final View decorView = getWindow().getDecorView();
			decorView.setSystemUiVisibility(View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN | View.SYSTEM_UI_FLAG_LAYOUT_STABLE | SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION);
		} catch (Throwable ignored) {}

		if (loadError != null) {
			StringWriter sw = new StringWriter();
			loadError.printStackTrace(new PrintWriter(sw));
			String msg = "Không nạp được libUE4.so trên Android " + Build.VERSION.RELEASE + ":\n" + sw.toString();
			saveCrashText(msg);
			showCopyableDialog("Lỗi nạp thư viện game", msg, true);
			return;
		}

		checkPreviousCrash();
	}

	@Override
	protected String[] getLibraries() {
		return new String[] {
				"UE4"
		};
	}

	@Override
	protected String[] getArguments() {
		return new String[]{ "-dev", "3", "-log", "-game", "csmoe" };
	}

	private static boolean hasGameData(File dir)
	{
		if (dir == null || !dir.isDirectory() || !dir.canRead() || !dir.canWrite())
			return false;
		File csmoeModels = new File(dir, "csmoe/models");
		File cstrikeMaps = new File(dir, "cstrike/maps");
		File cstrikeDir = new File(dir, "cstrike");
		File valveDir = new File(dir, "valve");
		return (csmoeModels.isDirectory() && csmoeModels.list() != null && csmoeModels.list().length > 0)
			|| (cstrikeMaps.isDirectory() && cstrikeMaps.list() != null && cstrikeMaps.list().length > 0)
			|| (cstrikeDir.isDirectory() && valveDir.isDirectory());
	}

	public static String resolveBaseDir()
	{
		File appExt = new File(getExternalFilesDir());
		if (hasGameData(appExt))
			return appExt.getAbsolutePath();

		// Also support common external xash/csmoe folders if readable & writable
		File extStorage = Environment.getExternalStorageDirectory();
		if (extStorage != null) {
			String[] candidates = new String[] { "xash", "csmoe", "CSMoE" };
			for (String sub : candidates) {
				File cand = new File(extStorage, sub);
				if (hasGameData(cand)) {
					Log.i(TAG, "Using external game directory: " + cand.getAbsolutePath());
					return cand.getAbsolutePath();
				}
			}
		}

		return appExt.getAbsolutePath();
	}

	public static String getExternalFilesDir()
	{
		Context ctx = XashActivity.mSingleton;
		File f = ctx.getExternalFilesDir( null );
		if (f == null)
			f = ctx.getFilesDir();

		f.mkdirs();

		return f.getAbsolutePath();
	}

	public static void vibrate( int time ) 
	{
		if( mVibrator != null && mVibrator.hasVibrator() )
		{
			mVibrator.vibrate( time );
		}
	}

	public static Context getContext() 
	{
		return mSingleton;
	}

	protected final String[] messageboxData = new String[2];
	public static void messageBox( String title, String text )
	{
		if (mSingleton == null || mSingleton.isFinishing()) {
			Log.e(TAG, title + ": " + text);
			return;
		}
		mSingleton.messageboxData[0] = title;
		mSingleton.messageboxData[1] = text;
		mSingleton.runOnUiThread( new Runnable()
		{
			@Override
			public void run()
			{
				try {
					new AlertDialog.Builder( mSingleton )
						.setTitle( mSingleton.messageboxData[0] )
						.setMessage( mSingleton.messageboxData[1] )
						.setPositiveButton( "Ok", new DialogInterface.OnClickListener()
							{
								public void onClick( DialogInterface dialog, int whichButton )
								{
									synchronized( mSingleton.messageboxData )
									{
										mSingleton.messageboxData.notify();
									}
								}
							})
						.setCancelable( false )
						.show();
				} catch (Throwable t) {
					Log.e(TAG, "messageBox failed: " + t.getMessage());
					synchronized( mSingleton.messageboxData )
					{
						mSingleton.messageboxData.notify();
					}
				}
			}
		});
		synchronized( mSingleton.messageboxData ) 
		{
			try 
			{
				mSingleton.messageboxData.wait();
			} 
			catch( InterruptedException ex )
			{
				ex.printStackTrace();
			}
		}
	}

	public static void setIcon( String path )
	{
		Log.v( TAG, "setIcon(" + path + ")" );
	}

	public static void setTitle( String title )
	{
		Log.v( TAG, "setTitle(" + title + ")" );
	}

	public static String getAndroidID()
	{
		String str = Secure.getString( mSingleton.getContentResolver(), Secure.ANDROID_ID );
		
		if( str == null )
			return "";
		
		return str;
	}

	public static String loadID()
	{
		return mPref.getString( "xash_id", "" );
	}

	public static void saveID( String id )
	{
		SharedPreferences.Editor editor = mPref.edit();

		editor.putString( "xash_id", id );
		editor.commit();
	}

	// Just opens browser or update page
	public static void shellExecute( String path )
	{
		final Intent intent = new Intent(Intent.ACTION_VIEW).setData(Uri.parse(path));
		mSingleton.startActivity(intent);
	}

	// call from c
	public static AssetManager getAssetManager()
	{
		if(XashActivity.mAssetManager != null)
			return XashActivity.mAssetManager;
		return XashActivity.mSingleton.getAssets();
	}

	List<String> getAssetsFileList(String path) throws IOException {
		List<String> result = new LinkedList<>();

		String[] fileNames = getAssets().list(path);

		if (fileNames != null && fileNames.length > 0) {
			for (String s : fileNames)
				result.addAll(getAssetsFileList(path.isEmpty() ? s : path + "/" + s));
		} else {
			result.add(path);
		}
		return result;
	}

	public static float getDisplayDPIf()
	{
		DisplayMetrics metrics = XashActivity.getContext().getResources().getDisplayMetrics();
		return metrics.density;
	}

	@Override
	public void onTrimMemory(int level)
	{
		super.onTrimMemory(level);
		if (level == TRIM_MEMORY_RUNNING_CRITICAL || level == TRIM_MEMORY_RUNNING_LOW || level == TRIM_MEMORY_RUNNING_MODERATE)
		{
			nativeLowMemory();
		}
	}

	public static void logToBugly(String str)
	{
		Log.w(TAG, str);
	}
}