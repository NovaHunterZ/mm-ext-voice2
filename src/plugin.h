#ifndef MM_EXT_VOICE2_PLUGIN_H
#define MM_EXT_VOICE2_PLUGIN_H

#include "version_info.h"

#ifdef MM_EXT_VOICE2_WITH_METAMOD
#include <ISmmPlugin.h>

/* CS2Fixes-style Metamod:Source plugin entry class. */
class Voice2Plugin : public ISmmPlugin
{
public:
	bool Load(PluginId id, ISmmAPI* ismm, char* error, size_t maxlen, bool late) override;
	bool Unload(char* error, size_t maxlen) override;
	bool Pause(char* error, size_t maxlen) override;
	bool Unpause(char* error, size_t maxlen) override;
	void AllPluginsLoaded() override;

public:
	const char* GetAuthor() override { return PLUGIN_AUTHOR; }
	const char* GetName() override { return PLUGIN_DISPLAY_NAME; }
	const char* GetDescription() override { return PLUGIN_DESCRIPTION; }
	const char* GetURL() override { return PLUGIN_URL; }
	const char* GetLicense() override { return PLUGIN_LICENSE; }
	const char* GetVersion() override { return PLUGIN_FULL_VERSION; }
	const char* GetDate() override { return __DATE__; }
	const char* GetLogTag() override { return PLUGIN_LOGTAG; }
};

extern Voice2Plugin g_Voice2Plugin;

PLUGIN_GLOBALVARS();
#endif

#endif
