#pragma once

#include <string>
#include <iosfwd>
#include "playerclass.h"
#include "Enums.h"

class GameEvents;

class NPC
{
protected:
	std::string name{ "npc" };
	unsigned int damage{ 2 };
	unsigned int health{ 5 };
	short lvl = 1;
	unsigned int armor = 2;
	GameEvents* events = nullptr; //подписчики на события (не владеем)

	void ReadName(); //ввод имени с пробелами

private:
	bool isEnemy = true;

public:
	virtual ~NPC() = default;

	unsigned int GetDamage() const;
	unsigned int GetHealth() const;
	void SetHealth(unsigned int health);
	void SetEvents(GameEvents& events);

	virtual void GetInfo() const;
	virtual void Create();
	virtual void LvlUp();
	virtual void Relaculate();
	virtual void SetWeaponQuality(WeaponQuality) {} //по умолчанию оружия нет

	virtual void Save(std::ostream& out) const;
	virtual bool Load(std::istream& in);

	virtual PlayerClass GetClass() const
	{
		return PlayerClass::none;
	}

	friend void TakeDamage(NPC* npc, unsigned int damage);

	//сравнение персонажей по уровню
	bool operator==(const NPC& other) const { return lvl == other.lvl; }
	bool operator!=(const NPC& other) const { return !(*this == other); }
	bool operator<(const NPC& other) const { return lvl < other.lvl; }
	bool operator>(const NPC& other) const { return other < *this; }
	bool operator<=(const NPC& other) const { return !(other < *this); }
	bool operator>=(const NPC& other) const { return !(*this < other); }
};

void TakeDamage(NPC* npc, unsigned int damage);
