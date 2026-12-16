#pragma once
#include "IGameEventListener.h"

class GameStatistics : public iGameEventListener 
{
private:
	unsigned int lvlUps = 0; //cколько уровней повысили за игровую сессию
public:
	void OnLvlUp(const std::string& name, int lvl) override;
	void Show() const;
};