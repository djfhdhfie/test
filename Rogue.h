#pragma once
#include <iosfwd>
#include <vector>
#include <string>
#include "NPC.h"
#include "Weapon.h"

class Rogue : virtual public NPC
{
protected:
	short stealth{ 30 };
	std::vector<Weapon> weapons;

public:
	Rogue();
	void Create() override;
	void GetInfo() const override;
	void Relaculate() override;
	void GetWeapon();
	void SetWeaponQuality(WeaponQuality quality) override;

	void Save(std::ostream& out) const override;
	bool Load(std::istream& in) override;

	PlayerClass GetClass() const override
	{
		return PlayerClass::rogue;
	}

	~Rogue() override;
};
