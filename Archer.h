#pragma once
#include <iosfwd>
#include <vector>
#include "NPC.h"
#include "Weapon.h"

class Archer : virtual public NPC
{
protected:
	short agility{ 35 };
	std::vector<Weapon> weapons;

public:
	Archer();
	void Create() override;
	void GetInfo() const override;
	void Relaculate() override;
	void GetWeapon();
	void SetWeaponQuality(WeaponQuality quality) override;

	void Save(std::ostream& out) const override;
	bool Load(std::istream& in) override;

	PlayerClass GetClass() const override
	{
		return PlayerClass::archer;
	}

	~Archer() override;
};
