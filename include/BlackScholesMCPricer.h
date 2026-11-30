#pragma once
#include "Option.h"
#include <vector>

class BlackScholesMCPricer{
    private:
        Option* option;
        double initial_price;
        double interest_rate;
        double volatility;
        double nbPaths;
        double payoff_sum;
        double squared_payoff_sum;
    public:
        BlackScholesMCPricer(Option*,double,double,double);
        double getNbPaths()const;
        void generate(int);
        double operator()() const;
        std::vector<double> confidenceInterval() const;
};