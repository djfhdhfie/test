#include "Player.h"
#include <fstream>
#include <iostream>
#include <utility>
#include "characterfactory.h"
#include "GameEvents.h"

void Player::SetEvents(GameEvents& events)
{
	this->events = &events;
	if (currentCharecter)
		currentCharecter->SetEvents(events);
}

void Player::Create(std::unique_ptr<NPC> hero)
{
	if (!hero)
		return;
	currentCharecter = std::move(hero);
	if (events)
		currentCharecter->SetEvents(*events);
	currentCharecter->Create();
}

bool Player::HasCharacter() const
{
	return static_cast<bool>(currentCharecter);
}

void Player::ShowInfo() const
{
	if (currentCharecter)
		currentCharecter->GetInfo();
}

void Player::LvlUp()
{
	if (currentCharecter)
		currentCharecter->LvlUp();
}

void Player::SetWeaponQuality(WeaponQuality quality)
{
	if (currentCharecter)
		currentCharecter->SetWeaponQuality(quality);
}

bool Player::Save(const std::string& filename) const
{
	if (!currentCharecter)
	{
		return false;
	}

	std::ofstream file(filename, std::ios::trunc);
	if (!file)
	{
		return false;
	}

	file << "AGRARNII_SAVE_V1" << '\n';
	file << static_cast<int>(
		currentCharecter->GetClass()
		) << '\n';
	currentCharecter->Save(file);

	file.close();
	return static_cast<bool>(file);
}

bool Player::Load(const std::string& filename)
{
	std::ifstream file(filename);
	if (!file)
	{
		return false;
	}

	std::string version;
	int type = 0;
	if (!(file >> version >> type))
	{
		return false;
	}
	if (version != "AGRARNII_SAVE_V1")
	{
		return false;
	}

	if (type < static_cast<int>(PlayerClass::warrior)
		|| type > static_cast<int>(PlayerClass::rogue))
	{
		return false;
	}

	auto hero = CreateCharacter(
		static_cast<PlayerClass>(type)
	);
	if (!hero)
	{
		return false;
	}

	if (!hero->Load(file))
	{
		return false;
	}
	if (events)
		hero->SetEvents(*events);
	
	currentCharecter = std::move(hero);
	return true;
}
