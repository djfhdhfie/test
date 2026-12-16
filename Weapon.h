#pragma once
#include <string>
#include <vector>
#include <iosfwd>
#include "Enums.h"

struct Weapon
{
	std::string name{ "weapon" };
	unsigned int damage{ 1 };
	WeaponQuality quality{ WeaponQuality::Common };

	bool isEqual(const Weapon& other) const; //обычный метод сравнения

	bool operator==(const Weapon& other) const //через перегрузку оператора ==
	{
		return name == other.name
			&& damage == other.damage
			&& quality == other.quality;
	}

	bool operator!=(const Weapon& other) const
	{
		return !(*this == other);
	}

	bool operator<(const Weapon& other) const
	{
		if (damage != other.damage)
			return damage < other.damage;
		return quality < other.quality;
	}

	bool operator>(const Weapon& other) const
	{
		return other < *this;
	}

	bool operator<=(const Weapon& other) const
	{
		return !(other < *this);
	}

	bool operator>=(const Weapon& other) const
	{
		return !(*this < other);
	}
};

void SaveWeapons(std::ostream& out, const std::vector<Weapon>& weapons);
bool LoadWeapons(std::istream& in, std::vector<Weapon>& weapons);
