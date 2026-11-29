#include "AsianCallOption.h"

AsianCallOption::AsianCallOption(std::vector<double> time_steps, double strike):AsianOption(time_steps){
    strike_k=strike;
}

double AsianCallOption::payoff(double mean) const{
    if (mean-strike_k>0.0){
        return mean-strike_k;
    }
    return 0.0;
}