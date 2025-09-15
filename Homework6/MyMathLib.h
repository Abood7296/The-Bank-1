#pragma once
#include <cmath>

namespace MyMathLib
{
	int MyABS(int Number)
	{
		if (Number > 0)
			return Number;
		else
			return Number * -1;
	}
	void Swap(int& A, int& B)
	{
		int Temp;

		Temp = A;
		A = B;
		B = Temp;
	}
	int ReversNumber(int Number)
	{
		int Remainder = 0, Number2 = 0;

		while (Number > 0)
		{
			Remainder = Number % 10;
			Number = Number / 10;
			Number2 = Number2 * 10 + Remainder;
		}
		return Number2;
	}
}
