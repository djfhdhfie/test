#include "Rogue.h"
#include <iostream>
#include <ostream>
#include <istream>
#include "Enums.h"

Rogue::Rogue()
{
	name = "Разбойник";
	damage = 25;
	health = 18;
	armor = 5;
}

void Rogue::Create()
{
	std::cout << "Вы создали разбойника\nЗадайте имя игрока" << std::endl;
	ReadName();
	GetWeapon();
	GetInfo();
}

void Rogue::GetInfo() const
{
	NPC::GetInfo();
	std::cout << "скрытность: " << stealth << std::endl;
	for (const Weapon& weapon : weapons)
	{
		std::cout << "оружие: " << weapon.name << ", урон " << weapon.damage
			<< ", качество: " << GetQualityName(weapon.quality) << std::endl;
	}
}

void Rogue::GetWeapon()
{
	Weapon dagger;
	dagger.damage = 12;
	dagger.name = "Отравленный кинжал";
	dagger.quality = WeaponQuality::Legendary;
	weapons.push_back(dagger);

	std::cout << name << " взял в руки оружие " << weapons[0].name << std::endl;
	std::cout << "Качество оружия: " << GetQualityName(weapons[0].quality) << std::endl;
}

void Rogue::SetWeaponQuality(WeaponQuality quality)
{
	if (!weapons.empty())
		weapons.front().quality = quality;
}

void Rogue::Relaculate()
{
	NPC::Relaculate();
	damage += stealth / 10;
}

void Rogue::Save(std::ostream& out) const
{
	NPC::Save(out);
	out << stealth << '\n';
	SaveWeapons(out, weapons);
}

bool Rogue::Load(std::istream& in)
{
	return NPC::Load(in) && (in >> stealth) && LoadWeapons(in, weapons);
}

Rogue::~Rogue()
{
	std::cout << name << " скрылся в дебрях" << std::endl;
}
