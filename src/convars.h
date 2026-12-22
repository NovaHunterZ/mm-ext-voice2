#ifndef MM_EXT_VOICE2_CONVARS_H
#define MM_EXT_VOICE2_CONVARS_H

#ifdef MM_EXT_VOICE2_WITH_METAMOD
#include <tier1/convar.h>

/* CS2Fixes-style Metamod convar declarations registered on plugin load. */
inline CConVar<int> mm_voice_logging(
	"mm_voice_logging", FCVAR_NOTIFY, "Log client connections", 0);
inline CConVar<CUtlString> mm_voice_addr(
	"mm_voice_addr", FCVAR_PROTECTED, "Voice server listen IP address", "127.0.0.1");
inline CConVar<int> mm_voice_port(
	"mm_voice_port", FCVAR_PROTECTED, "Voice server listen port (1025-65535)", 27020, true, 1025, true, 65535);
inline CConVar<int> mm_voice_sample_rate_hz(
	"mm_voice_sample_rate_hz", FCVAR_NOTIFY, "Sample rate in Hertz (11050-48000)", 22050, true, 11050, true, 48000);
inline CConVar<int> mm_voice_bit_rate_kbps(
	"mm_voice_bit_rate_kbps", FCVAR_NOTIFY, "Bit rate in kbps per channel (24-128)", 64, true, 24, true, 128);
inline CConVar<int> mm_voice_frame_size(
	"mm_voice_frame_size", FCVAR_NOTIFY, "Frame size per packet", 512);
inline CConVar<int> mm_voice_packet_size(
	"mm_voice_packet_size", FCVAR_NOTIFY, "Packet size for voice data", 64);
inline CConVar<int> mm_voice_complexity(
	"mm_voice_complexity", FCVAR_NOTIFY, "Encoder complexity (0-10)", 10, true, 0, true, 10);
inline CConVar<int> mm_voice_call_original_broadcast(
	"mm_voice_call_original_broadcast", FCVAR_NOTIFY, "Call original broadcast handler", 1);
inline CConVar<CUtlString> mm_voice_debug_celt_data(
	"mm_voice_debug_celt_data", FCVAR_NOTIFY, "Debug only hex voice payload", "");
inline CConVar<CUtlString> mm_voice_whitelisted_ips(
	"mm_voice_whitelisted_ips", FCVAR_PROTECTED, "Comma-separated CIDR/IP whitelist", "172.17.0.0/16");

inline void SyncConfigFromConVars(VoiceConfig& cfg)
{
	cfg.logging = mm_voice_logging.Get();
	cfg.addr = mm_voice_addr.Get().Get();
	cfg.port = mm_voice_port.Get();
	cfg.sample_rate_hz = mm_voice_sample_rate_hz.Get();
	cfg.bit_rate_kbps = mm_voice_bit_rate_kbps.Get();
	cfg.frame_size = mm_voice_frame_size.Get();
	cfg.packet_size = mm_voice_packet_size.Get();
	cfg.complexity = mm_voice_complexity.Get();
	cfg.call_original_broadcast = mm_voice_call_original_broadcast.Get();
	cfg.debug_celt_data = mm_voice_debug_celt_data.Get().Get();
	cfg.whitelisted_ips = mm_voice_whitelisted_ips.Get().Get();
	cfg.ClampValues();
	cfg.ParseWhitelist();
}
#endif

#endif
