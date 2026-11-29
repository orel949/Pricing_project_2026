#include "PutOption.h"

PutOption::PutOption(double expiry, double strike) :EuropeanVanillaOption(expiry, strike)
{

}
EuropeanVanillaOption::optionType PutOption::GetOptionType()
{
	return optionType::put;
}
double PutOption::payoff(double prix) const
{
	if (prix < _strike)
	{
		return  _strike-prix;
	}
	return 0.0;
}