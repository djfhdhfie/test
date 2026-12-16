#include "Paladin.h"
#include <iostream>
#include <ostream>
#include <istream>

Paladin::Paladin()
{
	intellect = 25;
	strength = 19;
	health = 25;
	damage = 25;
	//Create() здесь не надо: его вызывает Player::Create
}

void Paladin::Create()
{
	std::cout << "Вы создали паладина \nЗадайте имя игрока" << std::endl;
	ReadName();

	GetWeapon();
	LearnSpell();
	GetInfo();
}

void Paladin::GetInfo() const
{
	Warrior::GetInfo();
	std::cout << "интеллект: " << intellect << std::endl;
	for (const Spell& spell : spells)
	{
		std::cout << "заклинание: " << spell.name << ", урон " << spell.damage
			<< ", качество: " << GetQualityName(spell.quality) << std::endl;
	}
}

// Warrior и Wizard оба переопределяют Relaculate, поэтому нужен свой вариант. NPC::Relaculate вызываем один раз, иначе общая часть вырастет дважды.
void Paladin::Relaculate()
{
	NPC::Relaculate();
	damage += strength / 10 + intellect / 10;
	health += strength / 5;
}

void Paladin::SetWeaponQuality(WeaponQuality quality)
{
	Warrior::SetWeaponQuality(quality);
	Wizard::SetWeaponQuality(quality);
}

void Paladin::Save(std::ostream& out) const
{
	NPC::Save(out);
	SaveWarrior(out);
	SaveWizard(out);
}

bool Paladin::Load(std::istream& in)
{
	return NPC::Load(in)
		&& LoadWarrior(in)
		&& LoadWizard(in);
}

Paladin::~Paladin()
{
	std::cout << "отошел в мир иной..." << std::endl;
}
