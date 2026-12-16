#include "Weapon.h"
#include <istream>
#include <ostream>
#include <iomanip>
#include <cstddef>

bool Weapon::isEqual(const Weapon& other) const
{
	return *this == other;
}

std::string GetQualityName(WeaponQuality quality)
{
	switch (quality)
	{
	case WeaponQuality::Common: return "Обычное";
	case WeaponQuality::Uncommon: return "Необычное";
	case WeaponQuality::Rare: return "Редкое";
	case WeaponQuality::Epic: return "Эпическое";
	case WeaponQuality::Legendary: return "Легендарное";
	default: return "Неизвестно";
	}
}

void SaveWeapons(std::ostream& out, const std::vector<Weapon>& weapons)
{
	out << weapons.size() << '\n';
	for (const Weapon& weapon : weapons)
	{
		out << std::quoted(weapon.name) << ' '
			<< weapon.damage << ' '
			<< static_cast<int>(weapon.quality) << '\n';
	}
}

bool LoadWeapons(std::istream& in, std::vector<Weapon>& weapons)
{
	std::size_t count = 0;
	if (!(in >> count) || count > 1000)
		return false;

	weapons.clear();
	for (std::size_t i = 0; i < count; ++i)
	{
		Weapon weapon;
		int quality = 0;
		if (!(in >> std::quoted(weapon.name) >> weapon.damage >> quality))
			return false;
		if (quality < static_cast<int>(WeaponQuality::Common)
			|| quality > static_cast<int>(WeaponQuality::Legendary))
			return false;
		weapon.quality = static_cast<WeaponQuality>(quality);
		weapons.push_back(weapon);
	}
	return true;
}
