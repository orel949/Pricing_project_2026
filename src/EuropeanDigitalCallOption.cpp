#include "EuropeanDigitalCallOption.h"
using namespace std;

EuropeanDigitalCallOption::EuropeanDigitalCallOption(double expiry, double strike) :EuropeanDigitalOption(expiry, strike)
{

}
EuropeanDigitalOption::optionType EuropeanDigitalCallOption::GetOptionType()
{
	return optionType::call;
}
double EuropeanDigitalCallOption::payoff(double prix) const
{
	if (prix >= _strike)
	{
		return 1.0;
	}
	return 0.0;
}
