#include "AmericanCallOption.h"

#include <algorithm>

AmericanCallOption::AmericanCallOption(double expiry, double strike)
	: AmericanOption(std::vector<double>{expiry}), _strike(strike)
{
}

double AmericanCallOption::payoff(double price) const
{
	return std::max(price - _strike, 0.0);
}
