#include "BlackScholesPricer.h"
using namespace std;
#include <cmath>

BlackScholesPricer::BlackScholesPricer(
    EuropeanVanillaOption* opt, double prix, double r, double vol)
    : _opt(opt), _prix(prix), _r(r), _vol(vol)
{

}
double BlackScholesPricer::operator()()
{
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
