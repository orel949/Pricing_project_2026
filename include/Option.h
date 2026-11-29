#pragma once
#include <vector>

class Option{
    private:
        double _expiry;
    public:
        Option(double);
        double getExpiry() const; //const ensures that the object is not modified
        virtual double payoff(double) const = 0;
        virtual ~Option() = default; 
        virtual double payoffPath(const std::vector<double>&) const;
        virtual bool isAsianOption() const;
        virtual bool isAmericanOption() const;
};