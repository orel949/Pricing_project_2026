#pragma once
#include "Option.h"
#include <vector>

class AsianOption : public Option{
    private:
        std::vector<double> time_steps_h;
    public:
        AsianOption(std::vector<double>);
        std::vector<double> getTimeSteps() const;
        double payoffPath(const std::vector<double>&) const override;
        bool isAsianOption() const override;
};