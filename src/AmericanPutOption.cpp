#include "AmericanPutOption.h"

#include <algorithm>

AmericanPutOption::AmericanPutOption(double expiry, double strike)
	: AmericanOption(std::vector<double>{expiry}), _strike(strike)
{
}

double AmericanPutOption::payoff(double price) const
{
	return std::max(_strike - price, 0.0);
}
