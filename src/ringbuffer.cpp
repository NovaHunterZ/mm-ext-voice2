#include "ringbuffer.h"

#include <algorithm>
#include <cstring>

RingBuffer::RingBuffer()
	: m_ReadIndex(0), m_WriteIndex(0), m_Length(0), m_Buffer{}
{
}

bool RingBuffer::Pop(std::int16_t* data, std::size_t samples)
{
	if (samples > m_Length)
		return false;

	std::size_t first = std::min(samples, kBufferSize - m_ReadIndex);
	std::memcpy(data, m_Buffer + m_ReadIndex, first * sizeof(std::int16_t));
	m_ReadIndex = (m_ReadIndex + first) % kBufferSize;
	m_Length -= first;

	std::size_t remaining = samples - first;
	if (remaining > 0)
	{
		std::memcpy(data + first, m_Buffer + m_ReadIndex, remaining * sizeof(std::int16_t));
		m_ReadIndex += remaining;
		m_Length -= remaining;
	}

	return true;
}

bool RingBuffer::Push(const std::int16_t* data, std::size_t samples)
{
	if (samples > TotalFree())
		return false;

	std::size_t first = std::min(samples, kBufferSize - m_WriteIndex);
	std::memcpy(m_Buffer + m_WriteIndex, data, first * sizeof(std::int16_t));
	m_WriteIndex = (m_WriteIndex + first) % kBufferSize;
	m_Length += first;

	std::size_t remaining = samples - first;
	if (remaining > 0)
	{
		std::memcpy(m_Buffer + m_WriteIndex, data + first, remaining * sizeof(std::int16_t));
		m_WriteIndex += remaining;
		m_Length += remaining;
	}

	return true;
}

void RingBuffer::Mix(const std::int16_t* data, std::size_t samples)
{
	std::size_t mix_count = std::min(samples, m_Length);
	for (std::size_t i = 0; i < mix_count; ++i)
	{
		std::size_t idx = (m_WriteIndex + i) % kBufferSize;
		std::int32_t mixed = static_cast<std::int32_t>(m_Buffer[idx]) + static_cast<std::int32_t>(data[i]);
		if (mixed > 32767)
			mixed = 32767;
		else if (mixed < -32768)
			mixed = -32768;
		m_Buffer[idx] = static_cast<std::int16_t>(mixed);
	}
	m_WriteIndex = (m_WriteIndex + mix_count) % kBufferSize;

	if (samples > mix_count)
	{
		Push(data + mix_count, samples - mix_count);
	}
}

std::size_t RingBuffer::TotalLength() const
{
	return m_Length;
}

std::size_t RingBuffer::TotalFree() const
{
	return kBufferSize - m_Length;
}

std::size_t RingBuffer::CurrentLength() const
{
	if (m_WriteIndex >= m_ReadIndex)
		return m_Length;
	return kBufferSize - m_ReadIndex;
}

std::size_t RingBuffer::CurrentFree() const
{
	if (m_WriteIndex >= m_ReadIndex)
		return kBufferSize - m_WriteIndex;
	return m_ReadIndex - m_WriteIndex;
}

std::size_t RingBuffer::GetReadIndex() const
{
	return m_ReadIndex;
}

std::size_t RingBuffer::GetWriteIndex() const
{
	return m_WriteIndex;
}

void RingBuffer::SetWriteIndex(std::size_t write_index)
{
	m_WriteIndex = write_index % kBufferSize;
}
