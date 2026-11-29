#include "AsianPutOption.h"

AsianPutOption::AsianPutOption(std::vector<double> time_steps, double strike):AsianOption(time_steps){
    strike_k=strike;
}

double AsianPutOption::payoff(double mean) const{
    if (strike_k-mean>0.0){
        return strike_k-mean;
    }
    return 0.0;
}