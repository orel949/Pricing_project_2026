#include "CallOption.h"

CallOption::CallOption(double expiry, double strike) :EuropeanVanillaOption(expiry, strike)
{

}
EuropeanVanillaOption::optionType CallOption::GetOptionType()
{
	return optionType::call;
}
double CallOption::payoff(double prix) const
{
	if (prix >= _strike)
	{
		return prix - _strike;
	}
	return 0.0;
}