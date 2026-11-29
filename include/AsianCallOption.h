#pragma once
#include "AsianOption.h"

class AsianCallOption : public AsianOption{
    private:
        double strike_k;
    public:
        AsianCallOption(std::vector<double>, double);
        double payoff(const double) const override;
};