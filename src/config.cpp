#include "config.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <sstream>

namespace
{
std::string Trim(const std::string& s)
{
	std::size_t start = 0;
	while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start])))
		++start;

	std::size_t end = s.size();
	while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1])))
		--end;

	return s.substr(start, end - start);
}

bool ParseIpv4(const std::string& ip, std::uint32_t& out)
{
	std::uint32_t parts[4] = {};
	char dot = 0;
	std::istringstream iss(ip);
	if (!(iss >> parts[0] >> dot >> parts[1] >> dot >> parts[2] >> dot >> parts[3]))
		return false;
	if (!iss.eof())
		return false;
	for (std::uint32_t p : parts)
	{
		if (p > 255)
			return false;
	}
	out = (parts[0] << 24) | (parts[1] << 16) | (parts[2] << 8) | parts[3];
	return true;
}
}

bool VoiceConfig::LoadFromFile(const std::string& path)
{
	std::ifstream file(path);
	if (!file.is_open())
		return false;

	std::string line;
	while (std::getline(file, line))
	{
		std::string trimmed = Trim(line);
		if (trimmed.empty() || trimmed[0] == '#' || trimmed[0] == ';')
			continue;
		if (trimmed.size() >= 2 && trimmed[0] == '/' && trimmed[1] == '/')
			continue;

		std::size_t eq = trimmed.find('=');
		if (eq == std::string::npos)
			continue;

		std::string key = Trim(trimmed.substr(0, eq));
		std::string val = Trim(trimmed.substr(eq + 1));
		if (val.size() >= 2 && val.front() == '"' && val.back() == '"')
			val = val.substr(1, val.size() - 2);

		ApplyKeyValue(key, val);
	}

	ClampValues();
	ParseWhitelist();
	return true;
}

bool VoiceConfig::ApplyKeyValue(const std::string& key, const std::string& value)
{
	try
	{
		if (key == "logging" || key == "mm_voice_logging")
			logging = std::stoi(value);
		else if (key == "addr" || key == "mm_voice_addr")
			addr = value;
		else if (key == "port" || key == "mm_voice_port")
			port = std::stoi(value);
		else if (key == "sample_rate_hz" || key == "mm_voice_sample_rate_hz")
			sample_rate_hz = std::stoi(value);
		else if (key == "bit_rate_kbps" || key == "mm_voice_bit_rate_kbps")
			bit_rate_kbps = std::stoi(value);
		else if (key == "frame_size" || key == "mm_voice_frame_size")
			frame_size = std::stoi(value);
		else if (key == "packet_size" || key == "mm_voice_packet_size")
			packet_size = std::stoi(value);
		else if (key == "complexity" || key == "mm_voice_complexity")
			complexity = std::stoi(value);
		else if (key == "call_original_broadcast" || key == "mm_voice_call_original_broadcast")
			call_original_broadcast = std::stoi(value);
		else if (key == "debug_celt_data" || key == "mm_voice_debug_celt_data")
			debug_celt_data = value;
		else if (key == "whitelisted_ips" || key == "mm_voice_whitelisted_ips")
			whitelisted_ips = value;
		else
			return false;
	}
	catch (...)
	{
		return false;
	}

	ClampValues();
	ParseWhitelist();
	return true;
}

void VoiceConfig::ClampValues()
{
	port = std::clamp(port, 1025, 65535);
	sample_rate_hz = std::clamp(sample_rate_hz, 11050, 48000);
	bit_rate_kbps = std::clamp(bit_rate_kbps, 24, 128);
	complexity = std::clamp(complexity, 0, 10);
	if (frame_size <= 0)
		frame_size = 512;
	if (packet_size <= 0)
		packet_size = 64;
}

void VoiceConfig::ParseWhitelist()
{
	parsed_whitelist.clear();
	std::istringstream iss(whitelisted_ips);
	std::string entry;
	while (std::getline(iss, entry, ','))
	{
		std::string trimmed = Trim(entry);
		if (!trimmed.empty())
			parsed_whitelist.push_back(trimmed);
	}
}

bool VoiceConfig::IsIpAllowed(const std::string& ip) const
{
	if (ip == "127.0.0.1" || ip == "::1")
		return true;

	std::uint32_t addr_val = 0;
	if (!ParseIpv4(ip, addr_val))
		return false;

	for (const std::string& entry : parsed_whitelist)
	{
		std::size_t slash = entry.find('/');
		if (slash == std::string::npos)
		{
			if (entry == ip)
				return true;
			continue;
		}

		std::string net_str = entry.substr(0, slash);
		int prefix = 0;
		try
		{
			prefix = std::stoi(entry.substr(slash + 1));
		}
		catch (...)
		{
			continue;
		}
		if (prefix < 0 || prefix > 32)
			continue;

		std::uint32_t net_val = 0;
		if (!ParseIpv4(net_str, net_val))
			continue;

		std::uint32_t mask = (prefix == 0) ? 0U : (0xFFFFFFFFU << (32 - prefix));
		if ((addr_val & mask) == (net_val & mask))
			return true;
	}

	return false;
}
