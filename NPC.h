#pragma once

#include <string>



class NPC
{
protected:
    std::string name{ "npc" };
    unsigned int damage{ 2 };
    unsigned int health{ 5 };
    short lvl = 1;
    unsigned int armor = 2;

private:
    bool isEnemy = true;

public:
	void 
	virtual ~NPC() = default;
    unsigned int GetDamage();
    unsigned int GetHealth();
    void SetHealth(unsigned int health);

    void GetInfo();

    virtual void Create();
    void LvlUp(GameEvents& events);
    void Relaculate();

    friend void TakeDamage(NPC* npc, unsigned int damage);

    virtual ~NPC() = default;


	bool operator == (const Weapon& other) const) {
		return this->name == other.name;
		&& this->damage = other.damage;
		&& this->quality == other.quality;
	};

	// ругается, потому что тело перегрузки отстутствует
	//cout << (axe == sword) << endl;

	///унарные операторы (++, --) - ПОВТОРИТЬ!!!


	//операторы сравнения - >, <, <= и т.д


	bool operator != (const NPC& other) const {
		return !(*this == other);
	}

	bool operator< (const NPC& other) const {
		
		return this->lvl < other.lvl;

	}

	bool operator> (const NPC& other) const {
		return other > *this;
	}

	bool operator <= (const NPC& other) const {
		return !(other < *this);
	}

	bool operator >= (const NPC& other) const {
		return !(*this < other);
	}


};

//реализация оператора сравнени для персонажей!!! паладин и волшебник!!
// по уровню, по амуниции (потом)
//(<=,>=)