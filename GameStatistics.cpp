#include "GameStatistics.h"
#include <iostream>

void GameStatistics::OnLvlUp(const std::string&, int)
{
	++lvlUps;
}

void GameStatistics::Show() const
{
	std::cout << "Повышений уровня: " << lvlUps << '\n';
}
