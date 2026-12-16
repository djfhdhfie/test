#pragma once
#include <memory>
#include "NPC.h"
#include "playerclass.h"

//cоздаkb пустой объект нужного класса (для меню и для загрузки из файла). для PlayerClass::none и неизвестных значений возвращает nullptr.
std::unique_ptr<NPC> CreateCharacter(PlayerClass type);
