#pragma once
#include "Option.h"

class EuropeanVanillaOption :public Option {
private:
	double _strike;
	friend class CallOption;
	friend class PutOption;
	friend class BlackScholesPricer;
public:
	enum class optionType {
		call,
		put
	};
	EuropeanVanillaOption(double expiry, double strike);
	virtual optionType GetOptionType() = 0;
	
	

};

