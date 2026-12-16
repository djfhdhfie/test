#include "GameEvents.h"

void GameEvents::Subscribe(ilogb listener) {
	listeners.push_back(&listener);
}
void Game Events::NotifyLvlUp