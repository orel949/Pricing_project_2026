#include "AmericanOption.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace {
double expiryFrom(const std::vector<double>& timeSteps)
{
	if (timeSteps.empty())
	{
		throw std::invalid_argument("An American option needs at least one time step");
	}
	return timeSteps.back();
}
}

AmericanOption::AmericanOption(std::vector<double> timeSteps)
	: Option(expiryFrom(timeSteps)), timeSteps(std::move(timeSteps))
{
}

std::vector<double> AmericanOption::getTimeSteps() const
{
	return timeSteps;
}

double AmericanOption::payoffPath(const std::vector<double>& prices) const
{
	if (prices.empty())
	{
		throw std::invalid_argument("A price path cannot be empty");
	}

	double bestPayoff = payoff(prices.front());
	for (std::size_t i = 1; i < prices.size(); ++i)
	{
		bestPayoff = std::max(bestPayoff, payoff(prices[i]));
	}
	return bestPayoff;
}

bool AmericanOption::isAmericanOption() const
{
	return true;
}
