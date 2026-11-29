#include "BlackScholesMCPricer.h"
#include "MT.h"
#include "AsianOption.h"
#include <cmath>
#include <vector>
#include <stdexcept>

BlackScholesMCPricer::BlackScholesMCPricer(Option* option,double initial_price,double interest_rate,double volatility){
    this->option=option;
    this->initial_price=initial_price;
    this->interest_rate=interest_rate;
    this->volatility=volatility;
    this->nbPaths=0.0;
    this->payoff_sum=0.0;
    this->squared_payoff_sum=0.0;
}

double BlackScholesMCPricer::getNbPaths() const{
    return this->nbPaths;
}

void BlackScholesMCPricer::generate(int nb_paths){
    if (option->isAsianOption()==false){ //european option
        double t=option->getExpiry(); //for an european option, only the price at maturity matters, so we compute S_T directly

        for (int i=0;i<nb_paths;i++){
            double price_at_maturity= initial_price*std::exp((interest_rate-volatility*volatility/2)*t+volatility*std::sqrt(t)*MT::rand_norm());
            double discounted_payoff=option->payoff(price_at_maturity)*std::exp(-interest_rate*t); //we multiply by exp(-r*t) to get its present value
            payoff_sum+=discounted_payoff;
            squared_payoff_sum+=discounted_payoff*discounted_payoff;
        }
    }
    else{ //asian option
        std::vector<double>time_steps=dynamic_cast<AsianOption*>(option)->getTimeSteps(); //converts option to an asian option to get the 'getTimeSteps' method that belongs to asianOption
        std::vector<double>pricePath(time_steps.size()); //we already know the size of the vector
        for (int i=0;i<nb_paths;i++){
            double current_price=initial_price;
            for (int j=0;j<time_steps.size();j++){
                double delta_time=0.0;
                if (j==0){
                    delta_time=time_steps[j]-0.0;
                }
                else{
                    delta_time=time_steps[j]-time_steps[j-1];
                }
                current_price=current_price*std::exp((interest_rate-volatility*volatility/2)*(delta_time)+volatility*std::sqrt(delta_time)*MT::rand_norm());
                pricePath[j]=current_price;
            }
            double discounted_payoff=option->payoffPath(pricePath)*std::exp(-interest_rate*option->getExpiry());
            payoff_sum+=discounted_payoff;
            squared_payoff_sum+=discounted_payoff*discounted_payoff;
        }
    }
    nbPaths+=nb_paths;
}

double BlackScholesMCPricer::operator()()const{
    if (nbPaths==0){
        throw std::logic_error("no path generated") ;
    }
    return payoff_sum/nbPaths;
}

std::vector<double> BlackScholesMCPricer::confidenceInterval()const{
    if (nbPaths==0){
        throw std::logic_error("no path generated");
    }
    double mean=payoff_sum/nbPaths;
    double variance=squared_payoff_sum/nbPaths - mean*mean;
    std::vector<double>confInterval(2);
    confInterval[0]=(mean-1.96*std::sqrt(variance/nbPaths)); //we use 1.96 because it's the value corresponding to a 95% confidence interval in a normal distrib
    confInterval[1]=(mean+1.96*std::sqrt(variance/nbPaths));
    return confInterval;
}
