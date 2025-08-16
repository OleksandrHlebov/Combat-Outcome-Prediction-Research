#include "Helper.h"
#include <iostream>
#include <vector>
#include <ranges>
#include <algorithm>
#include <memory>
#include <numeric>
#include <cfloat>
#include <cmath>
#include <random>
#include <fstream>
#include "Army.h"

void sov::GenerateDataFile(int samples)
{
	const int attritionOrder{ 2 }; // demo is ranged only and 2 suits base for ranged combat
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<> dist(0, 100);

	std::ofstream output{ "data.csv" };

	for (int index{}; index < samples; ++index)
	{
		sov::Army firstArmy{};

		{
			int rifleAmount{ dist(gen) };
			int sniperAmount{ dist(gen) };
			int minigunAmount{ dist(gen) };

			firstArmy.AddTroops<sov::Rifle>(rifleAmount);
			firstArmy.AddTroops<sov::Sniper>(sniperAmount);
			firstArmy.AddTroops<sov::Minigun>(minigunAmount);
		}

		sov::Army secondArmy{};
		{
			int rifleAmount{ dist(gen) };
			int sniperAmount{ dist(gen) };
			int minigunAmount{ dist(gen) };

			secondArmy.AddTroops<sov::Rifle>(rifleAmount);
			secondArmy.AddTroops<sov::Sniper>(sniperAmount);
			secondArmy.AddTroops<sov::Minigun>(minigunAmount);
		}

		const double avgAttritionRateA{ firstArmy.CalculateAvgAttritionRate() };
		const double avgAttritionRateB{ secondArmy.CalculateAvgAttritionRate() };

		const double outcome{ avgAttritionRateA * std::pow(firstArmy.Size(), attritionOrder) - avgAttritionRateB * std::pow(secondArmy.Size(), attritionOrder) };
		const bool firstWon{ outcome > 0 };
		const double remainder{ std::pow(abs(outcome) / ((firstWon) ? avgAttritionRateA : avgAttritionRateB), 1. / attritionOrder) };
		output	 << firstArmy.TroopCount<sov::Rifle>() - secondArmy.TroopCount<sov::Rifle>()	 <<
			", " << firstArmy.TroopCount<sov::Sniper>() - secondArmy.TroopCount<sov::Sniper>()	 <<
			", " << firstArmy.TroopCount<sov::Minigun>() - secondArmy.TroopCount<sov::Minigun>() <<
			", " << static_cast<int>(firstWon) << '\n';
	}
}
