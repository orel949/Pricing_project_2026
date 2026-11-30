#pragma once
#include "EuropeanDigitalOption.h"

class EuropeanDigitalCallOption :public EuropeanDigitalOption {
public:
	EuropeanDigitalCallOption(double expiry, double strike);
	double payoff(double prix) const override;
	optionType GetOptionType() override;

};
