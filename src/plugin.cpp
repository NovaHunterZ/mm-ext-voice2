#include "plugin.h"
#include "config.h"
#include "convars.h"
#include "ringbuffer.h"
#include "tcp_server.h"

#ifdef _WIN32
#define MM_VOICE_EXPORT __declspec(dllexport)
#else
#define MM_VOICE_EXPORT __attribute__((visibility("default")))
#endif

namespace
{
VoiceConfig g_Config;
RingBuffer g_Buffer;
VoiceTcpServer g_Server(g_Buffer);
}

#ifdef MM_EXT_VOICE2_WITH_METAMOD
Voice2Plugin g_Voice2Plugin;
PLUGIN_EXPOSE(Voice2Plugin, g_Voice2Plugin);

bool Voice2Plugin::Load(PluginId id, ISmmAPI* ismm, char* error, size_t maxlen, bool late)
{
	PLUGIN_SAVEVARS();

	GET_V_IFACE_CURRENT(GetEngineFactory, g_pCVar, ICvar, CVAR_INTERFACE_VERSION);
	ConVar_Register(FCVAR_RELEASE | FCVAR_CLIENT_CAN_EXECUTE | FCVAR_GAMEDLL);

	g_Config.LoadFromFile("addons/voice2/config.cfg");
	SyncConfigFromConVars(g_Config);

	return g_Server.Start(g_Config);
}

bool Voice2Plugin::Unload(char* error, size_t maxlen)
{
	g_Server.Stop();
	return true;
}

bool Voice2Plugin::Pause(char* error, size_t maxlen)
{
	return true;
}

bool Voice2Plugin::Unpause(char* error, size_t maxlen)
{
	return true;
}

void Voice2Plugin::AllPluginsLoaded()
{
}
#endif

/* Standalone C-ABI exports for loading and testing without hl2sdk. */
extern "C"
{
MM_VOICE_EXPORT bool MMVoice_Load(const char* config_path)
{
	if (config_path && config_path[0] != '\0')
		g_Config.LoadFromFile(config_path);
	else
		g_Config.LoadFromFile("addons/voice2/config.cfg");

	return g_Server.Start(g_Config);
}

MM_VOICE_EXPORT void MMVoice_Unload()
{
	g_Server.Stop();
}

MM_VOICE_EXPORT void MMVoice_Tick(double now_seconds)
{
	g_Server.Poll(g_Config, now_seconds);
}

MM_VOICE_EXPORT const char* MMVoice_Author() { return PLUGIN_AUTHOR; }
MM_VOICE_EXPORT const char* MMVoice_Name() { return PLUGIN_DISPLAY_NAME; }
MM_VOICE_EXPORT const char* MMVoice_Description() { return PLUGIN_DESCRIPTION; }
MM_VOICE_EXPORT const char* MMVoice_URL() { return PLUGIN_URL; }
MM_VOICE_EXPORT const char* MMVoice_License() { return PLUGIN_LICENSE; }
MM_VOICE_EXPORT const char* MMVoice_Version() { return PLUGIN_FULL_VERSION; }
MM_VOICE_EXPORT const char* MMVoice_LogTag() { return PLUGIN_LOGTAG; }

#ifndef MM_EXT_VOICE2_WITH_METAMOD
MM_VOICE_EXPORT void* CreateInterface(const char* /*name*/, int* return_code)
{
	if (return_code)
		*return_code = 1;
	return nullptr;
}
#endif
}
