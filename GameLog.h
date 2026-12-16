#pragma once
#include "IGameEventListener.h" 
//<> - глобальная

class GameLog : public import IGameEventListener
{
public:
	void OnLvlUp(const std::string& name, int lvl) override;

}