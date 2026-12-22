#include "ringbuffer.h"

#include <cassert>
#include <cstdint>
#include <iostream>

int main()
{
	RingBuffer buf;
	assert(buf.TotalLength() == 0);
	assert(buf.TotalFree() == RingBuffer::kBufferSize);

	std::int16_t input[4] = {1000, -1000, 20000, -20000};
	assert(buf.Push(input, 4));
	assert(buf.TotalLength() == 4);

	std::int16_t overlay[4] = {500, -500, 20000, -20000};
	buf.SetWriteIndex(buf.GetReadIndex());
	buf.Mix(overlay, 4);

	std::int16_t out[4] = {};
	assert(buf.Pop(out, 4));
	assert(out[0] == 1500);
	assert(out[1] == -1500);
	assert(out[2] == 32767);
	assert(out[3] == -32768);
	assert(buf.TotalLength() == 0);

	std::cout << "test_ringbuffer passed\n";
	return 0;
}
