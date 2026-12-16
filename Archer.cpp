#include "Archer.h"
#include <iostream>
#include <ostream>
#include <istream>
#include "Enums.h" //для WeaponQuality и GetQualityName

Archer::Archer()
{
	name = "Лучник";
	damage = 15;
	health = 25;
	armor = 10;
}

void Archer::Create()
{
	std::cout << "Вы создали лучника\nЗадайте имя игрока" << std::endl;
	ReadName();
	GetWeapon();
	GetInfo();
}

void Archer::GetInfo() const
{
	NPC::GetInfo();
	std::cout << "ловкость: " << agility << std::endl;
	for (const Weapon& weapon : weapons)
	{
		std::cout << "оружие: " << weapon.name << ", урон " << weapon.damage
			<< ", качество: " << GetQualityName(weapon.quality) << std::endl;
	}
}

void Archer::GetWeapon()
{
	Weapon bow;
	bow.damage = 8;
	bow.name = "Длинный лук";
	bow.quality = WeaponQuality::Common;
	weapons.push_back(bow);

	std::cout << name << " взял в руки оружие " << weapons[0].name << std::endl;
	std::cout << "Качество оружия: " << GetQualityName(weapons[0].quality) << std::endl;
}

void Archer::SetWeaponQuality(WeaponQuality quality)
{
	if (!weapons.empty())
		weapons.front().quality = quality;
}

void Archer::Relaculate()
{
	NPC::Relaculate();
	damage += agility / 10;
}

void Archer::Save(std::ostream& out) const
{
	NPC::Save(out);
	out << agility << '\n';
	SaveWeapons(out, weapons);
}

bool Archer::Load(std::istream& in)
{
	return NPC::Load(in) && (in >> agility) && LoadWeapons(in, weapons);
}

Archer::~Archer()
{
	std::cout << name << " сдался без боя" << std::endl;
}
