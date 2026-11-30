/*
android_nosdl.c - android backend
Copyright (C) 2016 mittorn

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.
*/
#include "common.h"
#include "client.h"

#include <pthread.h>
#include <jni.h>
#include <sys/prctl.h>
#include <android/log.h>
#include <android/asset_manager_jni.h>

#include "SDL_system.h"

#include "tier1/strtools.h"

static struct jnimethods_s
{
	jclass actcls;
	JNIEnv *env;
	jmethodID vibrate;
	jmethodID messageBox;
	jmethodID getAndroidId;
	jmethodID saveID;
	jmethodID loadID;
	jmethodID shellExecute;
	jmethodID getAssetManager;
	jmethodID getDisplayDPI;
	jmethodID logToBugly;
} jni;


/*
=====================================================
JNI callbacks

On application start, setenv and onNativeResize called from
ui thread to set up engine configuration
nativeInit called directly from engine thread and will not return until exit.
These functions may be called from other threads at any time:
nativeKey
nativeTouch
onNativeResize
nativeString
nativeSetPause
=====================================================
*/
#define DECLARE_JNI_INTERFACE( ret, name, ... ) \
	extern "C" JNIEXPORT ret JNICALL Java_in_celest_xash3d_XashActivity_##name( JNIEnv *env, jclass clazz, __VA_ARGS__ )
#define DECLARE_JNI_INTERFACE_VOID( ret, name ) \
	extern "C" JNIEXPORT ret JNICALL Java_in_celest_xash3d_XashActivity_##name( JNIEnv *env, jclass clazz )

DECLARE_JNI_INTERFACE_VOID( int, nativeGetBuildVersion )
{
	return Q_buildnum();
}

DECLARE_JNI_INTERFACE_VOID( void, nativeOnLowMemory )
{
    return Sys_LowMemory();
}

static JNIEnv *Android_GetJNIEnv()
{
	JNIEnv *env = (JNIEnv *)SDL_AndroidGetJNIEnv();
	return env ? env : jni.env;
}

void Android_SetupJNI()
{
	/* Init callbacks. */
	auto env = (JNIEnv *)SDL_AndroidGetJNIEnv();
	jni.env = env;
	if( jni.actcls )
	{
		env->DeleteGlobalRef( jni.actcls );
		jni.actcls = nullptr;
	}
	jclass localCls = env->FindClass("in/celest/xash3d/XashActivity");
	if( localCls )
	{
		jni.actcls = (jclass)env->NewGlobalRef( localCls );
		env->DeleteLocalRef( localCls );
	}
	if( !jni.actcls )
		return;
	jni.vibrate = env->GetStaticMethodID(jni.actcls, "vibrate", "(I)V" );
	jni.messageBox = env->GetStaticMethodID(jni.actcls, "messageBox", "(Ljava/lang/String;Ljava/lang/String;)V");
	jni.getAndroidId = env->GetStaticMethodID(jni.actcls, "getAndroidID", "()Ljava/lang/String;");
	jni.saveID = env->GetStaticMethodID(jni.actcls, "saveID", "(Ljava/lang/String;)V");
	jni.loadID = env->GetStaticMethodID(jni.actcls, "loadID", "()Ljava/lang/String;");
	jni.shellExecute = env->GetStaticMethodID(jni.actcls, "shellExecute", "(Ljava/lang/String;)V");
	jni.getAssetManager = env->GetStaticMethodID(jni.actcls, "getAssetManager", "()Landroid/content/res/AssetManager;");
	jni.getDisplayDPI = env->GetStaticMethodID(jni.actcls, "getDisplayDPIf", "()F");
	jni.logToBugly = env->GetStaticMethodID(jni.actcls, "logToBugly", "(Ljava/lang/String;)V");
}

void *Android_GetNativeObject( const char *objName )
{
	static const char *availObjects[] = { "JNIEnv", "ActivityClass", NULL };
	void *object = NULL;

	if( !objName )
	{
		object = (void*)availObjects;
	}
	else if( !strcasecmp( objName, "JNIEnv" ) )
	{
		object = (void*)Android_GetJNIEnv();
	}
	else if( !strcasecmp( objName, "ActivityClass" ) )
	{
		object = (void*)jni.actcls;
	}

	return object;
}

void Android_MessageBox(const char *title, const char *text)
{
	JNIEnv *env = Android_GetJNIEnv();
	if( !env || !jni.actcls || !jni.messageBox )
	{
		__android_log_print( ANDROID_LOG_ERROR, "Xash", "%s: %s", title ? title : "Error", text ? text : "" );
		return;
	}
	jstring jTitle = env->NewStringUTF( title ? title : "CSMoE Error" );
	jstring jText = env->NewStringUTF( text ? text : "" );
	env->CallStaticVoidMethod( jni.actcls, jni.messageBox, jTitle, jText );
	if( jTitle ) env->DeleteLocalRef( jTitle );
	if( jText ) env->DeleteLocalRef( jText );
}

const char *Android_GetAndroidID( void )
{
	static char id[65];

	if( id[0] )
		return id;

	JNIEnv *env = Android_GetJNIEnv();
	if( !env || !jni.actcls || !jni.getAndroidId )
		return NULL;

	jstring resultJNIStr = (jstring)env->CallStaticObjectMethod( jni.actcls, jni.getAndroidId );
	if( !resultJNIStr )
		return NULL;
	const char *resultCStr = env->GetStringUTFChars( resultJNIStr, NULL );
	if( resultCStr )
	{
		Q_strncpy( id, resultCStr, 64 );
		env->ReleaseStringUTFChars( resultJNIStr, resultCStr );
	}
	env->DeleteLocalRef( resultJNIStr );

	if( !id[0] )
		return NULL;

	return id;
}

const char *Android_LoadID( void )
{
	static char id[65];
	JNIEnv *env = Android_GetJNIEnv();
	if( !env || !jni.actcls || !jni.loadID )
		return id;

	jstring resultJNIStr = (jstring)env->CallStaticObjectMethod( jni.actcls, jni.loadID );
	if( !resultJNIStr )
		return id;
	const char *resultCStr = env->GetStringUTFChars( resultJNIStr, NULL );
	if( resultCStr )
	{
		Q_strncpy( id, resultCStr, 64 );
		env->ReleaseStringUTFChars( resultJNIStr, resultCStr );
	}
	env->DeleteLocalRef( resultJNIStr );
	return id;
}

void Android_SaveID( const char *id )
{
	JNIEnv *env = Android_GetJNIEnv();
	if( !env || !jni.actcls || !jni.saveID || !id )
		return;
	jstring jId = env->NewStringUTF( id );
	env->CallStaticVoidMethod( jni.actcls, jni.saveID, jId );
	if( jId ) env->DeleteLocalRef( jId );
}

void Android_Vibrate( float life, char flags )
{
	JNIEnv *env = Android_GetJNIEnv();
	if( life && env && jni.actcls && jni.vibrate )
		env->CallStaticVoidMethod( jni.actcls, jni.vibrate, (int)life );
}

void Android_ShellExecute( const char *path, const char *parms )
{
	if( !path )
		return; // useless

	JNIEnv *env = Android_GetJNIEnv();
	if( !env || !jni.actcls || !jni.shellExecute )
		return;

	// get java.lang.String
	jstring jstr = env->NewStringUTF( path );

	// open browser
	env->CallStaticVoidMethod(jni.actcls, jni.shellExecute, jstr);

	if( jstr ) env->DeleteLocalRef( jstr );
}

AAssetManager *Android_GetAssetManager()
{
	static AAssetManager *s_cachedMgr = nullptr;
	static jobject s_cachedAmGlobal = nullptr;
	if( s_cachedMgr )
		return s_cachedMgr;

	JNIEnv *env = Android_GetJNIEnv();
	if( !env || !jni.actcls || !jni.getAssetManager )
		return nullptr;

	jobject am = env->CallStaticObjectMethod(jni.actcls, jni.getAssetManager);
	if( !am )
		return nullptr;

	s_cachedAmGlobal = env->NewGlobalRef(am);
	env->DeleteLocalRef(am);
	s_cachedMgr = AAssetManager_fromJava(env, s_cachedAmGlobal);
	return s_cachedMgr;
}

void Android_AssetList(stringlist_t *list, const char *path, void (*stringlistappend)( stringlist_t *list, const char *text ))
{
	JNIEnv *env = Android_GetJNIEnv();
	if( !env || !jni.actcls || !jni.getAssetManager )
		return;

	jobject assetManager_object = env->CallStaticObjectMethod(jni.actcls, jni.getAssetManager);
	if( !assetManager_object )
		return;

	jclass amClass = env->GetObjectClass(assetManager_object);
	jmethodID list_method = env->GetMethodID(amClass, "list", "(Ljava/lang/String;)[Ljava/lang/String;");
	jstring path_object = env->NewStringUTF(path ? path : "");
	jobjectArray files_object = (jobjectArray)env->CallObjectMethod( assetManager_object, list_method, path_object);
	env->DeleteLocalRef(path_object);
	env->DeleteLocalRef(amClass);
	env->DeleteLocalRef(assetManager_object);

	if( env->ExceptionCheck() )
	{
		env->ExceptionClear();
		if( files_object ) env->DeleteLocalRef(files_object);
		return;
	}
	if( !files_object )
		return;

	int length = env->GetArrayLength(files_object);

	for (int i = 0; i < length; i++)
	{
		jstring jstr = (jstring)env->GetObjectArrayElement(files_object, i);
		if( !jstr )
			continue;

		const char * filename = env->GetStringUTFChars(jstr, NULL);

		if (filename != NULL)
		{
			stringlistappend(list, filename);
			env->ReleaseStringUTFChars(jstr, filename);
		}

		env->DeleteLocalRef(jstr);
	}
	env->DeleteLocalRef(files_object);
}

float Android_GetDisplayDPI()
{
	JNIEnv *env = Android_GetJNIEnv();
	if( !env || !jni.actcls || !jni.getDisplayDPI )
		return 1.0f;
	return env->CallStaticFloatMethod(jni.actcls, jni.getDisplayDPI);
}


void Android_Log(const char *str)
{
	if( !str )
		return;
	__android_log_print( ANDROID_LOG_DEBUG, "Xash", "%s", str );
}
