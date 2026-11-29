#pragma once 
#include "EuropeanVanillaOption.h"

class PutOption :public EuropeanVanillaOption {
public:
	PutOption(double expiry, double strike);
	double payoff(double prix) const override;
	optionType GetOptionType() override;

};