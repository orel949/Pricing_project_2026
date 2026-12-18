#pragma once
#include <cmath>
#include "EuropeanVanillaOption.h"
#include "EuropeanDigitalOption.h"

class BlackScholesPricer
{
public:
    BlackScholesPricer(EuropeanVanillaOption* opt, double prix, double r, double vol);
    BlackScholesPricer(EuropeanDigitalOption* option, double asset_price, double interest_rate, double volatility);
    double operator()();
    double delta();

private:
    EuropeanVanillaOption* _opt;
    EuropeanDigitalOption* _digital;
    double _prix;
    double _r;
    double _vol;
};
