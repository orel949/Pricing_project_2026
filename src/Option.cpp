#include "Option.h"

Option::Option(double e):_expiry(e){}

double Option::getExpiry() const{
    return _expiry;
}

double Option::payoffPath(const std::vector<double>& stm) const { //evite de modifier Stm le const et & evite la copie
    return payoff(stm[stm.size()-1]); //last payoff option europeenne
}

bool Option::isAsianOption() const{
    return false; //by default, the option is not an asian option
}


