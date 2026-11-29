#include "BlackScholesPricer.h"
using namespace std;
#include <cmath>

BlackScholesPricer::BlackScholesPricer(
    EuropeanVanillaOption* opt, double prix, double r, double vol)
    : _opt(opt), _digital(nullptr), _prix(prix), _r(r), _vol(vol)
{

}
BlackScholesPricer::BlackScholesPricer(
    EuropeanDigitalOption* option, double asset_price, double interest_rate, double volatility)
    : _opt(nullptr), _digital(option), _prix(asset_price), _r(interest_rate), _vol(volatility)
{

}
double BlackScholesPricer::operator()()
{
    if (_digital != nullptr)
    {
        // option digitale : formule fermee
        double k = _digital->_strike;
        double t = _digital->getExpiry();

        double volTemps = _vol * sqrt(t);
        double d2 = (log(_prix/k) + (_r - 0.5*_vol*_vol) * t) / volTemps;
        double actu = exp(-_r*t);

        if (_digital->GetOptionType() == EuropeanDigitalOption::optionType::call)
        {
            return actu * 0.5*erfc(-d2/sqrt(2.0));
        }
        return actu * 0.5*erfc(d2/sqrt(2.0));
    }

    double k= _opt->_strike;
    double t= _opt->getExpiry();

    double volTemps = _vol * sqrt(t);
    double d1= (log(_prix/k) + (_r+0.5*_vol*_vol) * t) / volTemps;
    double d2=d1 - volTemps;

    double nd1= 0.5*erfc(-d1/sqrt(2.0));
    double nd2= 0.5*erfc(-d2/sqrt(2.0));

    double actu = exp(-_r*t);

    if (_opt->GetOptionType() == EuropeanVanillaOption::optionType::call)
    {
        return _prix*nd1 - k*actu*nd2;
    }

    return k*actu * (1.0-nd2) -_prix * (1.0 -nd1);
}
double BlackScholesPricer::delta()
{
    if (_digital != nullptr)
    {
        // option digitale : formule fermee
        double k = _digital->_strike;
        double t = _digital->getExpiry();

        double volTemps = _vol * sqrt(t);
        double d2 = (log(_prix/k) + (_r - 0.5*_vol*_vol) * t) / volTemps;
        double densite = exp(-0.5*d2*d2) / sqrt(2.0*3.14159265358979323846);
        double deltaCall = exp(-_r*t) * densite / (_prix * volTemps);

        if (_digital->GetOptionType() == EuropeanDigitalOption::optionType::call)
        {
            return deltaCall;
        }
        return -deltaCall;
    }

    double k= _opt->_strike;
    double t= _opt->getExpiry();

    double volTemps = _vol * sqrt(t);
    double d1 = (log(_prix/k) + (_r+0.5*_vol*_vol) * t) / volTemps;
    double nd1 = 0.5*erfc(-d1/sqrt(2.0));

    if (_opt->GetOptionType() == EuropeanVanillaOption::optionType::call)
    {
        return  nd1;
    }

    return nd1 -1.0;
}
