#ifndef MM_EXT_VOICE2_TCP_SERVER_H
#define MM_EXT_VOICE2_TCP_SERVER_H

#include "config.h"
#include "ringbuffer.h"

#include <cstddef>
#include <cstdint>

#ifdef _WIN32
#include <winsock2.h>
using VoiceSocket = SOCKET;
constexpr VoiceSocket kInvalidVoiceSocket = INVALID_SOCKET;
#else
using VoiceSocket = int;
constexpr VoiceSocket kInvalidVoiceSocket = -1;
#endif

/* Non-blocking TCP server that accepts PCM16 voice streams into a RingBuffer. */
class VoiceTcpServer
{
public:
	static constexpr std::size_t kMaxClients = 16;

	explicit VoiceTcpServer(RingBuffer& buffer);
	~VoiceTcpServer();

	bool Start(const VoiceConfig& config);
	void Stop();
	void Poll(const VoiceConfig& config, double now_seconds);
	bool IsRunning() const;

private:
	struct ClientSlot
	{
		VoiceSocket socket = kInvalidVoiceSocket;
		std::size_t write_index = 0;
		std::size_t last_length = 0;
		double last_valid_data = 0.0;
		bool is_new = true;
		bool has_odd_byte = false;
		unsigned char remainder = 0;
	};

	void HandleAccept(const VoiceConfig& config);
	void HandleClientData(ClientSlot& client, double now_seconds);
	void CloseSocket(VoiceSocket& sock);

	RingBuffer& m_Buffer;
	VoiceSocket m_ListenSocket = kInvalidVoiceSocket;
	ClientSlot m_Clients[kMaxClients];
};

#endif
