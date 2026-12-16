#pragma once
#include <string>

//интерфейс подписчика на игровые события
class IGameEventListener
{
public:
	virtual ~IGameEventListener() = default;
	virtual void OnLvlUp(const std::string& name, int lvl) = 0;
};
