#include "vgui_api.h"
#include "cdll_int.h"

#include "entity_state.h"
#include "usercmd.h"
#include "ref_params.h"
#include "cl_entity.h"
#include "cdll_exp.h"

#include "winsani_in.h"

#include <FileSystem.h>
#include "tier1/interface.h"
#include "vgui/ISurface.h"
#include "vgui_controls/controls.h"
#include "render_api.h"
#include "BaseUISurface.h"
#include "GameUI/IGameConsole.h"
#include "IBaseUI.h"

#include "winsani_out.h"

#ifdef _WIN32
#include "winsani_in.h"
#include <Windows.h>
#include "winsani_out.h"
#else
#include <dlfcn.h>
#endif

namespace vgui2 {
cl_enginefunc_t gEngfuncs;
void VGui_Startup(int width, int height);
extern IGameConsole* staticGameConsole;
extern IBaseUI *staticUIFuncs;
extern vguiapi_t *g_api;
}
extern BaseUISurface* staticSurface;
extern void RegisterInterface();
extern void RegisterControls();

void VGuiWrap2_Startup();
void VGuiWrap2_Shutdown();
void VGuiWrap2_Paint();

qboolean g_bScissor;

using namespace vgui2;

int VGui2_COM_ExpandFileName(const char *fileName, char *nameOutBuffer, int nameOutBufferSize) {
    return g_pFullFileSystem->GetLocalPath(fileName, nameOutBuffer, nameOutBufferSize) != NULL;
}

void VGui2_pfnDrawSetTextColor(float r, float g, float b) {
    vgui2::surface()->DrawSetTextColor(r * 255, g * 255, b * 255, 255);
    gEngfuncs.pfnDrawSetTextColor(r, g, b);
}

int VGui2_Initialize(cl_enginefunc_t *pEnginefuncs) {
    gEngfuncs = *pEnginefuncs;

	return 0;
}

void VGui2_Startup()
{
    VGuiWrap2_Startup();
}

int VGui2_VidInit()
{
    extern void VGUI2_Draw_Init();
    VGUI2_Draw_Init();
	return 0;
}

void VGui2_Paint()
{
    VGuiWrap2_Paint();
}

int VGui2_Shutdown()
{
    VGuiWrap2_Shutdown();
    return 0;
}

#ifdef XASH_STATIC_GAMELIB
extern void Sys_PrintLog( const char *pMsg );
static void VGui2_BootLog( const char *msg ) { Sys_PrintLog( msg ); }
#else
static void VGui2_BootLog( const char *msg ) { (void)msg; }
#endif

void VGuiWrap2_Startup()
{
    if( staticUIFuncs )
        return;
    {
        char buf[160];
        snprintf(buf, sizeof(buf), "[BOOT] VGui2: Startup begin (g_api=%p)\n", (void*)g_api);
        VGui2_BootLog(buf);
    }
    RegisterInterface();
    VGui2_BootLog("[BOOT] VGui2: RegisterInterface ok\n");
    RegisterControls();
    VGui2_BootLog("[BOOT] VGui2: RegisterControls ok\n");

    CreateInterfaceFn pEngineFactory = Sys_GetFactoryThis();
    staticUIFuncs = (IBaseUI *)pEngineFactory(BASEUI_INTERFACE_VERSION, NULL);
    {
        char buf[160];
        snprintf(buf, sizeof(buf), "[BOOT] VGui2: staticUIFuncs=%p\n", (void*)staticUIFuncs);
        VGui2_BootLog(buf);
    }
    if( !staticUIFuncs )
        return;
    staticUIFuncs->Initialize(&pEngineFactory, 1);
    VGui2_BootLog("[BOOT] VGui2: BaseUI Initialize ok\n");
    staticUIFuncs->Start(NULL, 0);
    VGui2_BootLog("[BOOT] VGui2: BaseUI Start ok\n");
}

void VGuiWrap2_Shutdown()
{
    if( staticUIFuncs )
    {
        staticUIFuncs->Shutdown();
        staticUIFuncs = nullptr;
    }
}

void VGuiWrap2_Paint() {
    if (!staticUIFuncs) {
        return;
    }

    int wide, tall;
    staticSurface->GetScreenSize(wide, tall);
    g_bScissor = true;
    staticUIFuncs->Paint(0, 0, wide, tall);
    g_bScissor = false;
}

void VGuiWrap2_HideConsole()
{
    if(staticGameConsole)
        staticGameConsole->Hide();
}

void VGuiWrap2_ClearConsole()
{
    if(staticGameConsole)
        staticGameConsole->Clear();
}

void VGuiWrap2_ConPrintf(const char* msg)
{
    if(staticGameConsole)
        staticGameConsole->Printf("%s", msg);
}

void VGuiWrap2_ConDPrintf(const char* msg)
{
    if(staticGameConsole)
        staticGameConsole->DPrintf("%s", msg);
}