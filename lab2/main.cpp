#include <iostream>
#include "calculator.h"

int main()
{
	Calculator calc;
	double a = 12.5;
	double b = 4.2;

	std::cout << "Add(" << a << ", " << b << ") = " << calc.Add(a, b) << std::endl;
	std::cout << "Sub(" << a << ", " << b << ") = " << calc.Sub(a, b) << std::endl;

	return 0;
}
