#include "CRRPricer.h"
#include <stdexcept>
#include <cmath>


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

void CRRPricer::compute()
{
	for (int i = 0; i <= _depth;i++)
	{
		double stockPrice = _asset_price * pow(1 + _up, i) * pow(1 + _down, _depth - i);
		_tree.setNode(_depth, i, _option->payoff(stockPrice));
	}

	for (int n = _depth - 1; n >= 0;n--)
	{
		for (int i = 0;i <= n;i++)
		{
			double valueUp = _tree.getNode(n + 1, i + 1);
			double valueDown = _tree.getNode(n + 1, i);
			double value = (_q * valueUp + (1 - _q) * valueDown) / (1 + _interest_rate);
			_tree.setNode(n, i, value);
		}
	}

	_computed = true;
}

double CRRPricer::get(int n, int i)
{
	return _tree.getNode(n, i);
}

double CRRPricer::operator()(bool closed_form)
{
	if (closed_form == true)
	{
		double somme = 0;
		for (int i = 0; i <= _depth;i++)
		{
			double stockPrice = _asset_price * pow(1 + _up, i) * pow(1 + _down, _depth - i);
			
			double coef = 1;
			for (int j = 1;j <= i;j++)
			{
				coef = coef * (_depth - i + j) / j;
			}
			
			
			somme += coef * pow(_q, i) * pow(1 - _q, _depth - i) * _option->payoff(stockPrice);
		}
		return somme / pow(1 + _interest_rate, _depth);
	}
	
	
	if (_computed  == false)
	{
		compute();
	}
	return _tree.getNode(0, 0);
}