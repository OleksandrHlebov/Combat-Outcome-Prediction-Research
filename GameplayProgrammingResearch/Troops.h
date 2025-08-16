#pragma once

namespace sov
{
	class Troop
	{
	public:
		virtual ~Troop() = 0 {}

		double CalculateAttritionRate() const
		{
			return m_Damage * m_Firerate * m_Accuracy * Health();
		}

		double Health() const { return m_CurrentHealth / m_MaxHealth; }

	protected:
		Troop(float damage, float firerate, float accuracy, float health)
			: m_Damage		{ damage }
			, m_Firerate	{ firerate }
			, m_Accuracy	{ accuracy }
			, m_MaxHealth	{ health }
		{
		}

	private:
		float m_Damage;
		float m_Firerate;
		float m_Accuracy;
		float m_MaxHealth;
		float m_CurrentHealth{ m_MaxHealth };
	};

	class Rifle final : public Troop
	{
	public:
		Rifle() : Troop(10.f, 10.f, 0.7f, 100.f) {}
	};

	class Sniper final : public Troop
	{
	public:
		Sniper() : Troop(80.f, 2.f, 0.95f, 40.f) {}
	};

	class Minigun final : public Troop
	{
	public:
		Minigun() : Troop(6.f, 30.f, 0.6f, 130.f) {}
	};

}