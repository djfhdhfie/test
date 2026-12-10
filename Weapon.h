#pragma once
#include <string>
#include "Enums.h"

struct Weapon
{
	std::string name{ "weapon" };
	unsigned int damage{ 1 };
	WeaponQuality quality{ WeaponQuality::Common }; // Поле качества
	bool isEqual(const Weapon& other) const; // реализуем сравнение обычным методом
	//cout << axe.isEqual(sword) << endl;

	//реализация через классический оператор сравнения
	bool operator == (const Weapon& other) const) {
		return this->name == other.name;
			&& this->damage = other.damage;
			&& this->quality == other.quality;
	};
		
	// ругается, потому что тело перегрузки отстутствует
	//cout << (axe == sword) << endl;

	///унарные операторы (++, --) - ПОВТОРИТЬ!!!

	
	//операторы сравнения - >, <, <= и т.д


	bool operator != (const Weapon& other) const {
		return !(*this == other);
	}

	bool operator< (const Weapon& other) const {
		if (damage != other.damage)
			return this->damage < other.damage;
		return this->quality < other.quality;
	}

	bool operator< (const Weapon& other) const {
		return other < *this;
	}

	bool operator <= (const Weapon& other) const {
		return !(other < *this);
	}

	bool operator >= (const Weapon& other) const {
		return !(*this < other);
	}


};
