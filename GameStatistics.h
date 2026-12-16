#pragma once
#include <string>
#include "IGameEventListener.h"

class GameStatistics : public IGameEventListener
{
private:
	unsigned int lvlUps = 0; //сколько раз повышали уровень

public:
	void OnLvlUp(const std::string& name, int lvl) override;
	void Show() const;
};
