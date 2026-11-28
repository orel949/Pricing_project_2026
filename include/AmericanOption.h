#pragma once
#include "Option.h"
#include <vector>

class AmericanOption : public Option{
    private:
        std::vector<double> timeSteps;
    public:
        AmericanOption(std::vector<double>);
        std::vector<double> getTimeSteps() const;
        double payoffPath(const std::vector<double>&) const override;
        bool isAmericanOption() const override;
};