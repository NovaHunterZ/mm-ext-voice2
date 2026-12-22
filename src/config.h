#ifndef MM_EXT_VOICE2_CONFIG_H
#define MM_EXT_VOICE2_CONFIG_H

#include <cstdint>
#include <string>
#include <vector>

/* Runtime configuration for mm-ext-voice2. */
struct VoiceConfig
{
	int logging = 0;
	std::string addr = "127.0.0.1";
	int port = 27020;
	int sample_rate_hz = 22050;
	int bit_rate_kbps = 64;
	int frame_size = 512;
	int packet_size = 64;
	int complexity = 10;
	int call_original_broadcast = 1;
	std::string debug_celt_data;
	std::string whitelisted_ips = "172.17.0.0/16";
	std::vector<std::string> parsed_whitelist;

	bool LoadFromFile(const std::string& path);
	bool ApplyKeyValue(const std::string& key, const std::string& value);
	void ClampValues();
	void ParseWhitelist();
	bool IsIpAllowed(const std::string& ip) const;
};

#endif
