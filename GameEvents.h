#pragma once
#include <vector>
#include "IGameEventListener.h"

class GameEvents {
private:
	std::vector<IGameEventListener*> listeners;
public:
	void Subscribe(IGameEventListener& listener);
	/*listeners.push_back(&log);
	listeners.push_back(&statistics);

	for (IGameEventListener* listener : listeners) //код расширяемый, можем добавлять, не изменяя ничего в классах
		listener->OnlyUp("Gena", 3);
	statistics.Show();
	*/

	void NotifyLvlUp(const std::string& name, int lvl);
};
