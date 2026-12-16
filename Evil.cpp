#include "Evil.h"
#include <iostream>

Evil::Evil()
{
	name = "Злодей";
	damage = 12;
	health = 40;
	armor = 8;
}

void Evil::Create()
{
	std::cout << "Появился враг: " << name << std::endl;
	GetInfo();
}
