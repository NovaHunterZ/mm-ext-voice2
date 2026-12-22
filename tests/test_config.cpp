#include "config.h"

#include <cassert>
#include <iostream>

int main()
{
	VoiceConfig cfg;
	assert(cfg.port == 27020);
	assert(cfg.addr == "127.0.0.1");
	assert(cfg.sample_rate_hz == 22050);
	assert(cfg.bit_rate_kbps == 64);
	assert(cfg.frame_size == 512);
	assert(cfg.packet_size == 64);
	assert(cfg.complexity == 10);
	assert(cfg.call_original_broadcast == 1);

	assert(cfg.ApplyKeyValue("mm_voice_port", "27099"));
	assert(cfg.port == 27099);

	assert(cfg.ApplyKeyValue("mm_voice_port", "80"));
	assert(cfg.port == 1025);

	assert(cfg.ApplyKeyValue("mm_voice_whitelisted_ips", "10.0.0.0/8, 192.168.1.50"));
	assert(cfg.IsIpAllowed("127.0.0.1"));
	assert(cfg.IsIpAllowed("10.1.2.3"));
	assert(cfg.IsIpAllowed("192.168.1.50"));
	assert(!cfg.IsIpAllowed("192.168.1.51"));

	std::cout << "test_config passed\n";
	return 0;
}
