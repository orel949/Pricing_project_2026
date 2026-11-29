#include "EuropeanDigitalPutOption.h"
using namespace std;

EuropeanDigitalPutOption::EuropeanDigitalPutOption(double expiry, double strike) :EuropeanDigitalOption(expiry, strike)
{

}
EuropeanDigitalOption::optionType EuropeanDigitalPutOption::GetOptionType()
{
	return optionType::put;
}
double EuropeanDigitalPutOption::payoff(double prix) const
{
	if (prix <= _strike)
	{
		return 1.0;
	}
	return 0.0;
}
