#include "AsianOption.h"

AsianOption::AsianOption(std::vector<double> time_steps) : Option(time_steps[time_steps.size()-1]){ //on gere le cas time_steps vide ?
    time_steps_h=time_steps;
}

std::vector<double> AsianOption::getTimeSteps() const{
    return time_steps_h;
}

bool AsianOption::isAsianOption() const {
    return true;
}

double AsianOption::payoffPath(const std::vector<double>& path) const{
    if (path.size()==0){
        throw std::invalid_argument("empty path"); //if empty path to avoid divide by 0 below
    }
    double somme=0;
    for (int i=0;i<path.size();i++){
        somme+=path[i];
    }
    return payoff(somme/path.size());
}