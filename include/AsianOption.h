#pragma once
#include "Option.h"
#include <vector>

class AsianOption : public Option{
    private:
        std::vector<double> timeSteps;
    public:
        AsianOption(std::vector<double>);
        std::vector<double> getTimeSteps() const;
        double payoffPath
        bool isAsianOption() const override;
};