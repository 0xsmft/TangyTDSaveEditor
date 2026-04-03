#pragma once

template<typename Ty, int N>
struct Array
{
	uint32_t Count = 0;
	Ty Elements[ N ]{};
};
