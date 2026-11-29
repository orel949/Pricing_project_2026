#pragma once
#include "AsianOption.h"

class AsianPutOption : public AsianOption{
    private:
        double strike_k;
    public:
        AsianPutOption(std::vector<double>, double);
        double payoff(const double) const override;
};