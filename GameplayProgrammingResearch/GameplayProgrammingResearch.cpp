// GameplayProgrammingResearch.cpp
// https://www.gameaipro.com/GameAIPro3/GameAIPro3_Chapter25_Combat_Outcome_Prediction_for_Real-Time_Strategy_Games.pdf
// https://www.v7labs.com/blog/logistic-regression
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
#include <sstream>
#include <iomanip>
#include "Army.h"
#include "Helper.h"
#include "LogisticRegression.h"

int main()
{
	const int attritionOrder{ 2 }; // demo is ranged only and 2 suits base for ranged combat

	// data is simulated by strength-based estimate
	// so trained model will try to match those estimate values
	// as there is no real game to simulate battles
	constexpr static bool GENERATE_TRAINING_DATA{ false };
	constexpr static int SAMPLES{ 10000 };
	if constexpr(GENERATE_TRAINING_DATA)
		sov::GenerateDataFile(SAMPLES);

	const int epoch{ 150 };
	const double learningRate{ .001 };

	std::unique_ptr<sov::LogisticRegression> logisticRegression{  };
	std::ifstream trainingData;
	std::vector<std::vector<double>> inputDataSet;

	trainingData.open("data.csv");
	if (!trainingData)
	{
		std::cerr << "Failed to open file.\n";
		return 1;
	}
	std::string line{};
	while (std::getline(trainingData, line))
	{
		inputDataSet.emplace_back(std::vector<double>{});
		std::stringstream sstream{ line };
		std::string value;
		while (std::getline(sstream, value, ','))
		{
			inputDataSet.back().emplace_back(std::stod(value));
		}
	}
	logisticRegression = std::make_unique<sov::LogisticRegression>(std::move(inputDataSet), epoch, learningRate);
	
	inputDataSet.clear();

	while(true)
	{
		sov::Army firstArmy{};

		{
			int rifleAmount		{  };
			int sniperAmount	{  };
			int minigunAmount	{  };

			std::cout << "Enter first army troop amount (Format: rifle sniper minigun): ";
			std::cin >> rifleAmount >> sniperAmount >> minigunAmount;

			firstArmy.AddTroops<sov::Rifle>(rifleAmount);
			firstArmy.AddTroops<sov::Sniper>(sniperAmount);
			firstArmy.AddTroops<sov::Minigun>(minigunAmount);
		}

		sov::Army secondArmy{};
		{
			int rifleAmount		{  };
			int sniperAmount	{  };
			int minigunAmount	{  };

			std::cout << "Enter second army troop amount (Format: rifle sniper minigun): ";
			std::cin >> rifleAmount >> sniperAmount >> minigunAmount;

			secondArmy.AddTroops<sov::Rifle>(rifleAmount);
			secondArmy.AddTroops<sov::Sniper>(sniperAmount);
			secondArmy.AddTroops<sov::Minigun>(minigunAmount);
		}

		std::cout << "What prediction method to use:\n" << "\t1.\t Strength-based estimate\n" << "\t2.\t Logistic regression based on a database\n\n";
		int input{ 1 };
		std::cin >> input;
		switch (input)
		{
		case 1:
		{
			const double avgAttritionRateA{ firstArmy.CalculateAvgAttritionRate() };
			const double avgAttritionRateB{ secondArmy.CalculateAvgAttritionRate() };

			const double outcome{ avgAttritionRateA * std::pow( firstArmy.Size(), attritionOrder) 
								- avgAttritionRateB * std::pow(secondArmy.Size(), attritionOrder) };
			const bool firstWon{ outcome > 0 };
			const double remainder{ std::pow(abs(outcome) / ((firstWon) ? avgAttritionRateA : avgAttritionRateB), 1. / attritionOrder) }; // following GameAiPro book, is extremely inaccurate

			if (abs(outcome) > DBL_EPSILON)
				std::cout << ((firstWon) ? "First" : "Second") << " army would win with " << static_cast<int>(remainder) << " units left(inaccurate)\n";
			else
				std::cout << "Battle would result in a draw\n";
			break;
		}
		case 2:
			std::vector<double> differences
			{
				static_cast<double>(firstArmy.TroopCount<sov::Rifle>() - secondArmy.TroopCount<sov::Rifle>()),
				static_cast<double>(firstArmy.TroopCount<sov::Sniper>() - secondArmy.TroopCount<sov::Sniper>()),
				static_cast<double>(firstArmy.TroopCount<sov::Minigun>() - secondArmy.TroopCount<sov::Minigun>())
			};
			const double outcome{ logisticRegression->Predict(differences) };
			const bool firstWon{ outcome >= .5 };
			std::cout << ((firstWon) ? "First" : "Second") << std::fixed << std::setprecision(3) << " army would win with " << ((firstWon) ? outcome : 1. - outcome) * 100 << "% chance\n";
			std::cout << "Predicted with accuracy of " << logisticRegression->Accuracy() << '\n';

			break;
		}
		char ans{};
		do 
		{
			std::cout << "Continue? (Y/N) ";
			std::cin >> ans;
		}
		while (ans != 'Y' && ans != 'N');
		if (ans == 'N')
			break;
	}
}
