#pragma once
#include "Option.h"

class EuropeanDigitalOption :public Option {
private:
	double _strike;
	friend class EuropeanDigitalCallOption;
	friend class EuropeanDigitalPutOption;
	friend class BlackScholesPricer;
public:
	enum class optionType {
		call,
		put
	};
	EuropeanDigitalOption(double expiry, double strike);
	virtual optionType GetOptionType() = 0;

};
