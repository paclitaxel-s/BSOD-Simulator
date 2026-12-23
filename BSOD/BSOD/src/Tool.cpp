
#include "Tool.h"

int IntRandom(int begin, int end)
{
	if (begin > end)
	{
		std::swap(begin, end);
	}
	static std::random_device rd;
	static std::mt19937 gen(rd());
	std::uniform_int_distribution<int> dist(begin, end);
	return dist(gen);
}

int floorDiv(int a, int b)
{
	return (a >= 0) ? (a / b) : -((-a + b - 1) / b);
}