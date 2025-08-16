#pragma once
#include "Troops.h"
#include <vector>
#include <memory>
#include <unordered_map>

namespace sov
{
	class Army final
	{
	public:
		Army() = default;
		~Army() = default;

		double CalculateAvgAttritionRate()
		{
			return std::reduce(m_Troops.begin(), m_Troops.end(), .0,
							   [](double value, const std::unique_ptr<sov::Troop>& troop)->double
							   {
								   return value + troop->CalculateAttritionRate();
							   }) / m_Troops.size();
		}

		template<std::derived_from<Troop> TroopType>
		int TroopCount()
		{
			return m_TroopGroups[typeid(TroopType).name()];
		}

		template<std::derived_from<Troop> TroopType>
		void AddTroops(int amount)
		{
			std::generate_n(std::back_inserter(m_Troops), amount, [] { return std::make_unique<TroopType>(); });
			m_TroopGroups[typeid(TroopType).name()] += amount;
		}

		int Size() { return static_cast<int>(m_Troops.size()); }

	private:
		std::vector<std::unique_ptr<sov::Troop>> m_Troops;
		std::unordered_map<std::string, int> m_TroopGroups;
	};
}