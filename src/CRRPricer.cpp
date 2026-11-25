#include "CRRPricer.h"
#include <stdexcept>
#include <cmath>


using namespace std;

CRRPricer::CRRPricer(Option* option, int depth, double asset_price, double up, double down, double interest_rate)
{
	_option = option;
	_depth = depth;
	_asset_price = asset_price;
	_up = up;
	_down = down;
	_interest_rate = interest_rate;
	initialize();
}

CRRPricer::CRRPricer(Option* option, int depth, double asset_price, double r, double volatility)
{
	const double expiry = option->getExpiry();

	const double h = expiry / depth;
	const double drift = (r + volatility * volatility / 2.0) * h;
	const double volatilityStep = volatility * sqrt(h);

	_option = option;
	_depth = depth;
	_asset_price = asset_price;
	_up = exp(drift + volatilityStep) - 1.0;
	_down = exp(drift - volatilityStep) - 1.0;
	_interest_rate = exp(r * h) - 1.0;
	initialize();
}

void CRRPricer::initialize()
{
	if (_option == nullptr)
	{
		throw invalid_argument("CRRPricer requires an option");
	}
	if (_depth <= 0)
	{
		throw invalid_argument("Depth must be positive");
	}
	if (_option->isAsianOption())
	{
		throw invalid_argument("CRRPricer cannot evaluate an asian option");
	}
	if (!isfinite(_up) || !isfinite(_down) || !isfinite(_interest_rate))
	{
		throw invalid_argument("CRR factors must be finite");
	}
	if (_interest_rate <= _down || _interest_rate >= _up)
	{
		throw invalid_argument("The condition down < interest rate < up isn't met");
	}

	_q = (_interest_rate - _down) / (_up - _down);
	_tree.setDepth(_depth);
	_exercise.setDepth(_depth);
	_computed = false;
}

void CRRPricer::compute()
{
	const bool american = _option->isAmericanOption();

	for (int i = 0; i <= _depth;i++)
	{
		double stockPrice = _asset_price * pow(1 + _up, i) * pow(1 + _down, _depth - i);
		_tree.setNode(_depth, i, _option->payoff(stockPrice));
		_exercise.setNode(_depth, i, american);
	}

	for (int n = _depth - 1; n >= 0;n--)
	{
		for (int i = 0;i <= n;i++)
		{
			double valueUp = _tree.getNode(n + 1, i + 1);
			double valueDown = _tree.getNode(n + 1, i);
			double continuation = (_q * valueUp + (1 - _q) * valueDown) / (1 + _interest_rate);
			double value = continuation;

			if (american)
			{
				double stockPrice = _asset_price * pow(1 + _up, i) * pow(1 + _down, n - i);
				double intrinsic = _option->payoff(stockPrice);
				const bool exercise = intrinsic >= continuation;
				_exercise.setNode(n, i, exercise);
				if (exercise)
				{
					value = intrinsic;
				}
			}
			else
			{
				_exercise.setNode(n, i, false);
			}

			_tree.setNode(n, i, value);
		}
	}

	_computed = true;
}

double CRRPricer::get(int n, int i)
{
	return _tree.getNode(n, i);
}

bool CRRPricer::getExercise(int n, int i)
{
	return _exercise.getNode(n, i);
}

double CRRPricer::operator()(bool closed_form)
{
	if (closed_form == true && !_option->isAmericanOption())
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