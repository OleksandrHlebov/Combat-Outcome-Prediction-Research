#include "LogisticRegression.h"
#include <cmath>
#include <vector>
#include <cassert>


sov::LogisticRegression::LogisticRegression(std::vector<std::vector<double>>&& input, int epoch, double learningRate) 
	: m_InputValues	{ std::move(input) }
	, m_LearningRate{ learningRate }
{
	// expected last input value is binary outcome
	// hence -1 to not consider it as weight
	const size_t attributeCount{ m_InputValues[0].size() - 1 };
	m_Weights.resize(attributeCount, 1.f / attributeCount);
	Learn(epoch);
	CalculateAccuracy();
}

double sov::LogisticRegression::Predict(const std::vector<double>& input)
{
	double x{};
	assert(input.size() >= m_Weights.size());
	for (int attributeIndex{}; attributeIndex < m_Weights.size(); ++attributeIndex)
		x += m_Weights[attributeIndex] * input[attributeIndex];
	return Activation(x);
}

void sov::LogisticRegression::CalculateAccuracy()
{
	int correctGuesses{};
	for (int caseIndex{}; caseIndex < m_InputValues.size(); ++caseIndex)
	{
		std::vector<double>& studiedCase{ m_InputValues[caseIndex] };

		const double prediction{ Predict(studiedCase) };
		const double actual{ studiedCase.back() };

		const bool correct{ static_cast<int>(actual) == ((prediction >= .5) ? 1 : 0) };

		correctGuesses += correct;
	}
	m_Accuracy = static_cast<double>(correctGuesses) / m_InputValues.size();
}

double sov::LogisticRegression::Activation(double x)
{
	return Sigmoid(x);
}

double sov::LogisticRegression::Sigmoid(double x)
{
	return 1 / (1 + std::exp(-x));
}

void sov::LogisticRegression::Learn(int epoch)
{
	for (int nEpoch{}; nEpoch < epoch; ++nEpoch)
	{
		for (int caseIndex{}; caseIndex < m_InputValues.size(); ++caseIndex)
		{
			std::vector<double>& studiedCase{ m_InputValues[caseIndex] };

			const double prediction{ Predict(studiedCase) };
			const double actual{ studiedCase.back() };

			const double error{ prediction - actual };

			// update weights
			for (int index{}; index < m_Weights.size(); ++index)
			{
				const double gradientDescent{ error * studiedCase[index] };
				m_Weights[index] -= m_LearningRate * gradientDescent;
			}
		}
	}
}
