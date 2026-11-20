#pragma once
#include "Option.h"

class BlackScholesMCPricer{
    private:
        Option* _option;
        double _initial_price;
        double _interest_rate;
        double _volatility;
        double _nbPaths;
        double _payoff_sum;
        double _squared_payoff_sum;
    public:
        BlackScholesMCPricer(Option*,double,double,double);
        double getNbPaths()const;
        void generate(int);
};