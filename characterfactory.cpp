#include "characterfactory.h"
#include "Warrior.h"
#include "Wizard.h"
#include "Paladin.h"
#include "Archer.h"
#include "Rogue.h"

std::unique_ptr<NPC> CreateCharacter(PlayerClass type)
{
	switch (type)
	{
	case PlayerClass::warrior: return std::make_unique<Warrior>();
	case PlayerClass::wizard:  return std::make_unique<Wizard>();
	case PlayerClass::paladin: return std::make_unique<Paladin>();
	case PlayerClass::archer:  return std::make_unique<Archer>();
	case PlayerClass::rogue:   return std::make_unique<Rogue>();
	default: return nullptr;
	}
}
