#include "tcp_server.h"

#include <algorithm>
#include <cstring>

#ifdef _WIN32
#include <ws2tcpip.h>
#else
#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <poll.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

namespace
{
bool SetNonBlocking(VoiceSocket sock)
{
#ifdef _WIN32
	u_long mode = 1;
	return ioctlsocket(sock, FIONBIO, &mode) == 0;
#else
	int flags = fcntl(sock, F_GETFL, 0);
	if (flags < 0)
		return false;
	return fcntl(sock, F_SETFL, flags | O_NONBLOCK) == 0;
#endif
}
}

VoiceTcpServer::VoiceTcpServer(RingBuffer& buffer)
	: m_Buffer(buffer)
{
}

VoiceTcpServer::~VoiceTcpServer()
{
	Stop();
}

void VoiceTcpServer::CloseSocket(VoiceSocket& sock)
{
	if (sock == kInvalidVoiceSocket)
		return;
#ifdef _WIN32
	closesocket(sock);
#else
	close(sock);
#endif
	sock = kInvalidVoiceSocket;
}

bool VoiceTcpServer::IsRunning() const
{
	return m_ListenSocket != kInvalidVoiceSocket;
}

bool VoiceTcpServer::Start(const VoiceConfig& config)
{
	Stop();

#ifdef _WIN32
	WSADATA wsa = {};
	if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
		return false;
#endif

	m_ListenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (m_ListenSocket == kInvalidVoiceSocket)
		return false;

	int reuse = 1;
	setsockopt(m_ListenSocket, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&reuse), sizeof(reuse));
	if (!SetNonBlocking(m_ListenSocket))
	{
		Stop();
		return false;
	}

	sockaddr_in addr = {};
	addr.sin_family = AF_INET;
	addr.sin_port = htons(static_cast<std::uint16_t>(config.port));
	if (inet_pton(AF_INET, config.addr.c_str(), &addr.sin_addr) != 1)
		addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

	if (bind(m_ListenSocket, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) != 0 ||
		listen(m_ListenSocket, static_cast<int>(kMaxClients)) != 0)
	{
		Stop();
		return false;
	}

	return true;
}

void VoiceTcpServer::Stop()
{
	for (ClientSlot& client : m_Clients)
		CloseSocket(client.socket);

	CloseSocket(m_ListenSocket);
}

void VoiceTcpServer::HandleAccept(const VoiceConfig& config)
{
	sockaddr_in client_addr = {};
	socklen_t addr_len = sizeof(client_addr);
	VoiceSocket accepted = accept(m_ListenSocket, reinterpret_cast<sockaddr*>(&client_addr), &addr_len);
	if (accepted == kInvalidVoiceSocket)
		return;

	char ip_buf[INET_ADDRSTRLEN] = {};
	inet_ntop(AF_INET, &client_addr.sin_addr, ip_buf, sizeof(ip_buf));
	if (!config.IsIpAllowed(ip_buf))
	{
		CloseSocket(accepted);
		return;
	}

	for (ClientSlot& slot : m_Clients)
	{
		if (slot.socket == kInvalidVoiceSocket)
		{
			SetNonBlocking(accepted);
			slot = ClientSlot{};
			slot.socket = accepted;
			return;
		}
	}

	CloseSocket(accepted);
}

void VoiceTcpServer::HandleClientData(ClientSlot& client, double now_seconds)
{
	unsigned char raw[4096];
#ifdef _WIN32
	int received = recv(client.socket, reinterpret_cast<char*>(raw), sizeof(raw), 0);
#else
	ssize_t received = recv(client.socket, raw, sizeof(raw), 0);
#endif

	if (received == 0)
	{
		CloseSocket(client.socket);
		return;
	}
	if (received < 0)
		return;

	std::size_t byte_count = static_cast<std::size_t>(received);
	std::size_t offset = 0;

	if (client.has_odd_byte)
	{
		std::int16_t sample = static_cast<std::int16_t>(
			static_cast<std::uint16_t>(client.remainder) |
			(static_cast<std::uint16_t>(raw[0]) << 8));
		client.has_odd_byte = false;
		offset = 1;

		m_Buffer.SetWriteIndex(m_Buffer.GetReadIndex());
		m_Buffer.Mix(&sample, 1);
	}

	std::size_t remaining = byte_count - offset;
	std::size_t samples = remaining / 2;
	if (remaining & 1)
	{
		client.has_odd_byte = true;
		client.remainder = raw[byte_count - 1];
	}

	if (samples > 0)
	{
		const std::int16_t* pcm = reinterpret_cast<const std::int16_t*>(raw + offset);
		m_Buffer.SetWriteIndex(m_Buffer.GetReadIndex());
		m_Buffer.Mix(pcm, samples);
		client.last_valid_data = now_seconds;
		client.is_new = false;
	}
}

void VoiceTcpServer::Poll(const VoiceConfig& config, double now_seconds)
{
	if (!IsRunning())
		return;

#ifdef _WIN32
	WSAPOLLFD fds[1 + kMaxClients] = {};
	ULONG nfds = 0;
#else
	pollfd fds[1 + kMaxClients] = {};
	nfds_t nfds = 0;
#endif

	fds[nfds].fd = m_ListenSocket;
	fds[nfds].events = POLLIN;
	++nfds;

	std::size_t slot_map[1 + kMaxClients] = {};
	for (std::size_t i = 0; i < kMaxClients; ++i)
	{
		if (m_Clients[i].socket != kInvalidVoiceSocket)
		{
			slot_map[nfds] = i;
			fds[nfds].fd = m_Clients[i].socket;
			fds[nfds].events = POLLIN;
			++nfds;
		}
	}

#ifdef _WIN32
	int ready = WSAPoll(fds, nfds, 0);
#else
	int ready = poll(fds, nfds, 0);
#endif
	if (ready <= 0)
		return;

	if (fds[0].revents & POLLIN)
		HandleAccept(config);

	for (std::size_t i = 1; i < static_cast<std::size_t>(nfds); ++i)
	{
		if (fds[i].revents & (POLLIN | POLLHUP | POLLERR))
			HandleClientData(m_Clients[slot_map[i]], now_seconds);
	}
}
