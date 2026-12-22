#ifndef MM_EXT_VOICE2_RINGBUFFER_H
#define MM_EXT_VOICE2_RINGBUFFER_H

#include <cstddef>
#include <cstdint>

/* Fixed-size PCM16 ring buffer used to mix incoming TCP voice streams. */
class RingBuffer
{
public:
	static constexpr std::size_t kBufferSize = 32768;

	RingBuffer();

	bool Pop(std::int16_t* data, std::size_t samples);
	bool Push(const std::int16_t* data, std::size_t samples);
	void Mix(const std::int16_t* data, std::size_t samples);

	std::size_t TotalLength() const;
	std::size_t TotalFree() const;
	std::size_t CurrentLength() const;
	std::size_t CurrentFree() const;

	std::size_t GetReadIndex() const;
	std::size_t GetWriteIndex() const;
	void SetWriteIndex(std::size_t write_index);

private:
	std::size_t m_ReadIndex;
	std::size_t m_WriteIndex;
	std::size_t m_Length;
	std::int16_t m_Buffer[kBufferSize];
};

#endif
