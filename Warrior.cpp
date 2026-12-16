#include <iostream>
#include <vector>
#include <algorithm>
#include <ostream>
#include <istream>
#include <iomanip>
#include <cstddef>
#include "Warrior.h"

using namespace std;

Warrior::Warrior()
{
	damage = 20;
	health = 30;
	armor = 15;
}

Warrior::Warrior(string name, unsigned int lvl)
{
	damage = 20;
	health = 30;
	armor = 15;
	this->name = name; // this указывает на конкретный экземпляр класса
	for (size_t i = 0; i < lvl; i++)
	{
		LvlUp();
	}
}

void Warrior::Create()
{
	cout << "Вы создали воина\nЗадайте имя игрока" << endl;
	ReadName();

	GetWeapon();
	GetInfo();
}

void Warrior::GetInfo() const
{
	NPC::GetInfo();
	cout << "сила: " << strength << endl;
	for (const Weapon& weapon : weapons)
	{
		cout << "оружие: " << weapon.name << ", урон " << weapon.damage
			<< ", качество: " << GetQualityName(weapon.quality) << endl;
	}
}

void Warrior::GetWeapon()
{
	Weapon weapon;
	weapon.damage = 1;
	weapon.name = "кулаки";
	weapons.push_back(weapon);

	cout << name << " взял в руки оружие " << weapons[0].name << endl;
	cout << " добавка к урону = " << weapons[0].damage << endl;
}

void Warrior::SetWeaponQuality(WeaponQuality quality)
{
	if (!weapons.empty())
		weapons.front().quality = quality;
}

void Warrior::Relaculate()
{
	NPC::Relaculate();
	damage += strength / 10;
	health += strength / 5;
}

Warrior::~Warrior() // деструктор
{
	cout << name << " пал смертью храбрых" << endl;
}

void Warrior::SoftWeapons()
{
	if (weapons.empty())
		return;
	std::sort(weapons.begin(), weapons.end());
	auto best = std::max_element(weapons.begin(), weapons.end());
	cout << "Лучшее оружие: " << best->name << endl;
	//одинаковое оружие: auto result = std::find(weapons.begin(), weapons.end(), newWeapon);
}

void Warrior::SaveWarrior(std::ostream& out) const
{
	out << strength << '\n';
	out << weapons.size() << '\n';
	for (const Weapon& weapon : weapons)
	{
		out << std::quoted(weapon.name) << ' '
			<< weapon.damage << ' '
			<< static_cast<int>(weapon.quality) << '\n';
	}
}

bool Warrior::LoadWarrior(std::istream& in)
{
	std::size_t count = 0;
	if (!(in >> strength >> count) || count > 1000)
	{
		return false;
	}
	weapons.clear();
	for (std::size_t i = 0; i < count; ++i)
	{
		Weapon weapon;
		int quality = 0;
		if (!(in >> std::quoted(weapon.name)
			>> weapon.damage >> quality))
		{
			return false;
		}
	
		if (quality < static_cast<int>(WeaponQuality::Common)
			|| quality > static_cast<int>(WeaponQuality::Legendary))
		{
			return false;
		}
		weapon.quality = static_cast<WeaponQuality>(quality);
		weapons.push_back(weapon);
	}
	return true;
}

void Warrior::Save(std::ostream& out) const
{
	NPC::Save(out);
	SaveWarrior(out);
}

bool Warrior::Load(std::istream& in)
{
	return NPC::Load(in) && LoadWarrior(in);
}
