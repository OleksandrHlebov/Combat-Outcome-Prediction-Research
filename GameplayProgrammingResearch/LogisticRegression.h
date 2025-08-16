// inspired by: https://github.com/anirudhdggl/logistic-regression-cpp
#pragma once
#include <vector>

namespace sov
{
	class LogisticRegression final
	{
	public:
		LogisticRegression(std::vector<std::vector<double>>&& input, int epoch, double learningRate);

		double Predict(const std::vector<double>& input);
		double Accuracy() { return m_Accuracy; }

	private:
		double Activation(double x);
		double Sigmoid(double x);
		void Learn(int epoch);
		void CalculateAccuracy();

		std::vector<std::vector<double>> m_InputValues;
		std::vector<double> m_Weights;
		double m_LearningRate;
		double m_Accuracy{};
	};
}