#include "CRRPricer.h"
#include <stdexcept>

using namespace std;

CRRPricer::CRRPricer(Option* option, int depth, double asset_price, double up, double down, double interest_rate)
{
	if (option->isAsianOption())
	{
		throw invalid_argument("CRRPricer cannot evaluate an asian option");
	}
	if (interest_rate <= down || interest_rate >= up)
	{
		throw invalid_argument("The condition down < interest rate < up isn't met");
	}


	_option = option;
	_depth = depth;
	_asset_price = asset_price;
	_up = up;
	_down = down;
	_interest_rate = interest_rate;


	_q = (interest_rate - down) / (up - down);
	_tree.setDepth(depth);
	_computed = false;
}