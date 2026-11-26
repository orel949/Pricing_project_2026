#pragma once
#include "EuropeanVanillaOption.h"

class BlackScholesPricer
{
public:
    BlackScholesPricer(EuropeanVanillaOption* opt, double prix, double r, double vol);
    double operator()();
    double delta();

private:
    EuropeanVanillaOption* _opt;
    double _prix;
    double _r;
    double _vol;
};