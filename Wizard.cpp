#include <cstddef>
#include <iostream>
#include <ostream>
#include <istream>
#include <iomanip>
#include "Wizard.h"

using namespace std;

Wizard::Wizard()
{
	damage = 27;
	health = 21;
	armor = 10;
}

Wizard::Wizard(string name, unsigned int lvl) : Wizard()
{
	this->name = name;
	for (std::size_t i = 0; i < static_cast<std::size_t>(lvl); ++i)
	{
		LvlUp();
	}
}

void Wizard::Create()
{
	std::cout << "Вы создали волшебника\nЗадайте имя игрока" << std::endl;
	ReadName();

	LearnSpell();
	GetInfo();
}

void Wizard::GetInfo() const
{
	NPC::GetInfo();
	std::cout << "интеллект: " << intellect << std::endl;
	for (const Spell& spell : spells)
	{
		std::cout << "заклинание: " << spell.name << ", урон " << spell.damage
			<< ", качество: " << GetQualityName(spell.quality) << std::endl;
	}
}

void Wizard::LearnSpell()
{
	Spell spell;
	spell.damage = 2;
	spell.name = "вспышка";
	spells.push_back(spell);

	std::cout << name << " изучил заклинание " << spells[0].name << std::endl;
	std::cout << " добавка к урону = " << spells[0].damage << std::endl;
}

void Wizard::SetWeaponQuality(WeaponQuality quality)
{
	for (Spell& spell : spells)
		spell.quality = quality;
}

void Wizard::Relaculate()
{
	NPC::Relaculate();
	damage += intellect / 10;
}

Wizard::~Wizard()
{
	std::cout << name << " испарился в дым" << std::endl;
}

void Wizard::SaveWizard(std::ostream& out) const //сохраняем загружаем
{
	out << intellect << '\n';
	out << spells.size() << '\n';
	for (const Spell& spell : spells)
	{
		out << std::quoted(spell.name) << ' '
			<< spell.damage << ' '
			<< static_cast<int>(spell.quality) << '\n';
	}
}

bool Wizard::LoadWizard(std::istream& in)
{
	std::size_t count = 0;
	if (!(in >> intellect >> count) || count > 1000)
	{
		return false;
	}
	spells.clear();
	for (std::size_t i = 0; i < count; ++i)
	{
		Spell spell;
		int quality = 0;
		if (!(in >> std::quoted(spell.name)
			>> spell.damage >> quality))
		{
			return false;
		}
		if (quality < static_cast<int>(WeaponQuality::Common)
			|| quality > static_cast<int>(WeaponQuality::Legendary))
		{
			return false;
		}
		spell.quality = static_cast<WeaponQuality>(quality);
		spells.push_back(spell);
	}
	return true;
}

void Wizard::Save(std::ostream& out) const
{
	NPC::Save(out);
	SaveWizard(out);
}

bool Wizard::Load(std::istream& in)
{
	return NPC::Load(in) && LoadWizard(in);
}
