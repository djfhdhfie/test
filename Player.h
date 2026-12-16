#pragma once
#include <memory>
#include <string>
#include "NPC.h"
#include "Enums.h"

class GameEvents;

class Player
{
private:
	std::unique_ptr<NPC> currentCharecter;
	GameEvents* events = nullptr;

public:
	void SetEvents(GameEvents& events);

	void Create(std::unique_ptr<NPC> hero);

	bool HasCharacter() const;
	void ShowInfo() const;
	void LvlUp();
	void SetWeaponQuality(WeaponQuality quality);

	bool Save(const std::string& filename) const;
	bool Load(const std::string& filename);
};
