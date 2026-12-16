#pragma once
#include <iosfwd>
#include <string>
#include <vector>
#include "NPC.h"
#include "Spell.h"

class Wizard : virtual public NPC
{
protected:
	short intellect{ 30 };
	std::vector<Spell> spells;

	void SaveWizard(std::ostream& out) const;
	bool LoadWizard(std::istream& in);

public:
	Wizard();
	Wizard(std::string name, unsigned int lvl);

	void Create() override;
	void GetInfo() const override;
	void LearnSpell();
	void Relaculate() override;
	void SetWeaponQuality(WeaponQuality quality) override;

	void Save(std::ostream& out) const override;
	bool Load(std::istream& in) override;

	PlayerClass GetClass() const override
	{
		return PlayerClass::wizard;
	}

	~Wizard() override;
};
