#include "AsianOption.h"

AsianOption::AsianOption(std::vector<double> time_steps) : Option(time_steps[time_steps.size()-1]){
    time_steps_h=time_steps;
}

std::vector<double> AsianOption::getTimeSteps() const{
    return time_steps_h;
}

bool AsianOption::isAsianOption() const {
    return true;
}

double AsianOption::payoffPath(const std::vector<double>& stm) const{
    double somme=0;
    for (int i=0;i<stm.size();i++){
        somme+=stm[i];
    }
    if (stm.size()!=0){
        return payoff(somme/stm.size());
    }
}