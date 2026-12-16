#include "NPC.h"

#include <iostream>
#include <istream>
#include <ostream>
#include <iomanip>
#include "GameEvents.h"
using namespace std;

void NPC::SetEvents(GameEvents& events)
{
	this->events = &events;
}

unsigned int NPC::GetDamage() const
{
	return damage;
}

unsigned int NPC::GetHealth() const
{
	return health;
}

void NPC::SetHealth(unsigned int health)
{
	this->health = health;
}

void NPC::ReadName()
{
	string input;
	cin >> ws;
	getline(cin, input);
	if (!input.empty())
		name = input;
}

void NPC::GetInfo() const
{
	cout << "имя: " << name << endl;
	cout << "здоровье: " << health << endl;
	cout << "урон: " << damage << endl;
	cout << "уровень: " << lvl << endl;
	cout << "броня: " << armor << endl;
}

void NPC::Create()
{}

void NPC::LvlUp()
{
	cout << name << " получил новый уровень" << endl;
	++lvl;
	Relaculate();

	if (events != nullptr)
	{
		events->NotifyLvlUp(name, lvl);
	}
}

void NPC::Relaculate()
{
	damage += static_cast<unsigned int>(1 + lvl * 0.1);
	health += static_cast<unsigned int>(1 + lvl * 0.1);
	armor += static_cast<unsigned int>(1 + lvl * 0.1);
}

void NPC::Save(std::ostream& out) const
{
	out << std::quoted(name) << '\n';
	out << lvl << '\n';
	out << health << '\n';
	out << damage << '\n';
	out << armor << '\n';
	out << isEnemy << '\n';
}

bool NPC::Load(std::istream& in)
{
	return static_cast<bool>(
		in >> std::quoted(name) >> lvl >> health
		>> damage >> armor >> isEnemy
		);
}

void TakeDamage(NPC* npc, unsigned int damage)
{
	//unsigned: без проверки health - damage ушло бы в огромное число
	npc->health = (damage >= npc->health) ? 0 : npc->health - damage;
	cout << "Вам нанесли урон: " << damage << endl;
	cout << "Оставшееся здоровье = " << npc->health << endl;
}
