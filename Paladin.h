#pragma once

#include "Warrior.h"
#include "Wizard.h"

//множественное наследование; NPC - общий виртуальный предок
class Paladin : public Warrior, public Wizard
{
public:
	Paladin();

	void Create() override;
	void GetInfo() const override;
	void Relaculate() override;
	void SetWeaponQuality(WeaponQuality quality) override;

	//рбщая часть NPC записывается один раз
	void Save(std::ostream& out) const override;
	bool Load(std::istream& in) override;

	PlayerClass GetClass() const override
	{
		return PlayerClass::paladin;
	}

	~Paladin() override;
};
