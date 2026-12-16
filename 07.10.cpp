#include <iostream> 
#include <vector>
#include <memory>
#include <string>

#include <cstdlib>
#include "Enums.h"
#include "NPC.h"
#include "Weapon.h"
#include "Spell.h"
#include "Warrior.h"
#include "Wizard.h"
#include "Paladin.h"
#include "Archer.h"
#include "Rogue.h"
#include "Evil.h"
#include "Player.h"

#include <SFML/Graphics.hpp>
#include <imgui.h>
#include <imgui-SFML.h>

#include <GameEvents.h>
#include <GameLog.h>
//добавить остальные


using namespace std;

void ClearScreen() {
#ifdef _WIN32
	system("cls");
#else
	system("clear");
#endif
}

//реализуем сравнение обычным методом (внутри класса - в оружие)
//bool isEqual(const Weapon& other) const;


void TakeDamage(NPC* npc, unsigned int damage)
{
	npc->SetHealth(npc->GetHealth() - damage);
	cout << "Вам нанесли урон: " << endl;
	cout << "Оставшееся здоровье = " << npc->GetHealth() << endl; //используем геттер, так как health защищен
}

string GetQualityName(WeaponQuality quality) {
	switch (quality) {
	case WeaponQuality::Common: return "Обычное";
	case WeaponQuality::Uncommon: return "Необычное";
	case WeaponQuality::Rare: return "Редкое";
	case WeaponQuality::Epic: return "Эпическое";
	case WeaponQuality::Legendary: return "Легендарное";
	default: return "Неизвестно";
	}
}




int main()
{
	
	GameLog log;
	GameStatistics statistics;
	GameEvents events;



	GameLog log;
	GameStatistics statistics;

	vector<IGameEventListener*> listeners;

	listeners.push_back(&log);
	listeners.push_back(&statistics);

	for (IGameEventListener* listener : listeners) //код расширяемый, можем добавлять, не изменяя ничего в классах
		listener->OnlyUp("Gena", 3);
	statistics.Show();


	Player player;
	GameStatistics currentState = GameState::MainMenu;

	/*IGameEventListener& listener = log; //создалась ссылка на объект, это не сам объект
	listener.OnLvlUp("Arthur", 2);
	*/



	system("chcp 1251");
	setlocale(LC_ALL, "Rus");

	Player player;

	int choice = 0;
	cout << "Присядь путник у костра и расскажи, кто ты:" << endl;
	cout << "\t1 - воин\n\t2 - волшебник\n\t3 - паладин\n\t4 - лучник\n\t5 - разбойник" << endl;
	cin >> choice;

	if (cin.fail() || choice < 1 || choice > 5) {
		cout << "Таких героев еще не было в наших краях.\nПопытай удачу в поле!" << endl;
		return 0;
	}

	CharacterType type = static_cast<CharacterType>(choice);

	switch (type)
	{
	case CharacterType::Warrior:
		cout << "Воин — мастер ближнего боя, высокая броня и сила.\n";
		player.Create(make_unique<Warrior>());
		break;
	case CharacterType::Wizard:
		cout << "Маг — повелитель стихий, большой урон, но мало здоровья.\n";
		player.Create(make_unique<Wizard>());
		break;
	case CharacterType::Paladin:
		cout << "Паладин — сочетает силу воина и магию волшебника.\n";
		player.Create(make_unique<Paladin>());
		break;
	case CharacterType::Archer:
		cout << "Лучник — быстрый стрелок, бьёт издалека.\n";
		player.Create(make_unique<Archer>());
		break;
	case CharacterType::Rogue:
		cout << "Разбойник — скрытный убийца с высоким уроном.\n";
		player.Create(make_unique<Rogue>());
		break;
	}

	int q = 0;
	cout << "\nВыберите качество оружия:" << endl;
	cout << "\t1 - Обычное\n\t2 - Необычное\n\t3 - Редкое\n\t4 - Эпическое\n\t5 - Легендарное" << endl;
	cin >> q;

	if (cin.fail() || q < 1 || q > 5) {
		cout << "Некорректное качество оружия." << endl;
		return 0;
	}

	//п.6 преобразование числа в enum class и вывод в консоль
	WeaponQuality quality = static_cast<WeaponQuality>(q);
	cout << "\n[Пункт 6] Индекс выбранного персонажа: " << static_cast<int>(type) << endl;
	cout << "[Пункт 6] Индекс выбранного качества:   " << static_cast<int>(quality) << endl;

	cout << "\n=== Свойства выбранного оружия ===" << endl;
	switch (quality)
	{
	case WeaponQuality::Common:
		cout << "Качество: Обычное\nРедкость: повсеместно встречается\nБонус к урону: +0\nСтоимость: 10 золота\n"; break;
	case WeaponQuality::Uncommon:
		cout << "Качество: Необычное\nРедкость: встречается нечасто\nБонус к урону: +2\nСтоимость: 50 золота\n"; break;
	case WeaponQuality::Rare:
		cout << "Качество: Редкое\nРедкость: редкость, достойная внимания\nБонус к урону: +5\nСтоимость: 200 золота\n"; break;
	case WeaponQuality::Epic:
		cout << "Качество: Эпическое\nРедкость: легенды слагают о таком\nБонус к урону: +10\nСтоимость: 1000 золота\n"; break;
	case WeaponQuality::Legendary:
		cout << "Качество: Легендарное\nРедкость: единственное в своём роде\nБонус к урону: +20\nСтоимость: бесценно\n"; break;
	}

	return 0;



	Weapon axe, sword;
	axe.damage = 25; sword.damage = 25;
	axe.quality = WeaponQuality::Common; sword.quality = WeaponQuality::Epic;
	axe.name = "Топор", sword.name = "Меч";
	if (axe != sword)
		cout << "разное оружие" << endl;
	else
		cout << "одинаковое оружие" << endl;

	if (axe>= sword)
		cout << "одинаковое оружие" << endl;
	else
		cout << "топор дает больше урона" << endl;

	if (axe <= sword)
		cout << "меч лучше топора" << endl;
	else
		cout << "топор лучше меча" << endl;
 }


///player class добавить и так далее



//ДЗ с 08.09: drawio (дорисовать диаграммку, добавить в репозиторий

//===================================== ТЕМА 22.10.26: enum class =====================================
/*
ТЕОРЕТИЧЕСКАЯ ЧАСТЬ (твой текст, перенесенный в комментарий, как просят в задании):
1)enum class - специальный тип данных, который помогает определить именованный набор констант (ограниченный список понятный имен). Например, дни недели, варианты цветов, статусы заказа).
2)отличие enum class от обычного enum:
enum:
- имена перечислений могут просочиться в глобальную область видимости или область блока, где объявлен enum (может возникнуть конфликт имен).
- значения enum неявно преобразуются в целочисленные типы (обычно int). Удобно, но небезопасно, т.к можно случайно сравнить значения из несвязанных перечислений.
enum class:
- инкапсуляция перечислителей: перечислители живут внутри самого типа enum class и доступны только через идентификатор (color::red) - решает проблему конфликтов имен и делает код более читаемым.
- отсутствия неявного преобразования в int. Значения enum class нельзя неявно присвоить целочисленной переменной. Для такого преобразования требуется явное приведение, например, с помощью static_cast<int>. Это повышает безопасность типов.
- явное указание базового типа. Можно явно задать целочисленный тип для хранения значений (например, std::uint8_t, std::uint16_t), что полезно для экономии памяти или при работе с сериализацией.
- отсутствие неявного вывода в потоки. Значения enum class нельзя напрямую вывести в поток std::cout — требуется явное приведение к типу, поддерживающему поток.
3)«Магические числа» — это числа, вписанные в код напрямую, смысл которых непонятен без контекста (например, if (userState == 3)).
Использование перечислений дает следующие плюсы:
•	Читаемость и самодокументируемость: Код if (userState == State::Blocked) говорит сам за себя, в отличие от if (userState == 3).
•	Удобство поддержки (Maintainability): Если потребуется изменить числовое значение константы, это делается в одном месте (в объявлении enum), и не нужно бегать по всему коду и менять цифры.
•	Безопасность типов: Компилятор не позволит передать в функцию бессмысленное число, если она ожидает конкретный тип перечисления. Это отсекает целый класс ошибок.
•	Рефакторинг: Современные IDE (среды разработки) могут автоматически находить все места использования конкретной именованной константы.
4)как значения перечисления связаны с целыми числами и как получить/задать числовое значение:
Под капотом каждое значение перечисления хранится как целое число.
•	По умолчанию: Первому элементу присваивается 0, второму 1 и так далее. Вы также можете задать значения явно при объявлении: enum class Code { Ok = 200, NotFound = 404 };.
•	Получить числовое значение: Из-за строгой типизации enum class не приводится к числу неявно. Чтобы получить число, нужно использовать явное приведение типов: int value = static_cast<int>(Code::NotFound); (получим 404).
•	Задать числовое значение (создать из числа): Чтобы сделать значение перечисления из числа, также используется приведение: Code c = static_cast<Code>(200);. Важно: при этом компилятор не проверяет, существует ли такое значение в перечислении, поэтому ответственность за корректность лежит на программисте.
*/