#pragma once
#include <iosfwd>
#include <string>
#include <vector>
#include "NPC.h"
#include "Weapon.h"

class Warrior : virtual public NPC
{
protected:
	short strength{ 21 };
	std::vector<Weapon> weapons;

	void SaveWarrior(std::ostream& out) const;
	bool LoadWarrior(std::istream& in);

public:
	Warrior();
	Warrior(std::string name, unsigned int lvl); //кастом конструктор

	void Create() override;
	void GetInfo() const override;
	void GetWeapon();
	void Relaculate() override;
	void SetWeaponQuality(WeaponQuality quality) override;
	void SoftWeapons();

	void Save(std::ostream& out) const override;
	bool Load(std::istream& in) override;

	PlayerClass GetClass() const override
	{
		return PlayerClass::warrior;
	}

	~Warrior() override;
};
