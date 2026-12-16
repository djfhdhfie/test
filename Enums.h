#pragma once
#include <string>

enum class WeaponQuality { Common = 1, Uncommon, Rare, Epic, Legendary };

enum class GameState { MainMenu, Exit };

std::string GetQualityName(WeaponQuality quality);
