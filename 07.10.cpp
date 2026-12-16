#include <iostream>
#include <limits>
#include <memory>
#include <string>

#include <cstdlib>
#include <clocale>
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
#include "characterfactory.h"

#include "GameEvents.h"
#include "GameLog.h"
#include "GameStatistics.h"

using namespace std;

void ClearScreen() {
#ifdef _WIN32
	system("cls");
#else
	system("clear");
#endif
}

void WaitEnter()
{
	cout << "Нажмите Enter для продолжения...";
	string rest;
	getline(cin, rest);
}

//безопасное чтение числа: при мусоре очищаем поток и возвращаем false. после успешного чтения отбрасываем остаток строки
bool ReadInt(int& value)
{
	if (cin >> value)
	{
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		return true;
	}
	if (cin.eof())
		return false; // ввод закончился, очищать нечего
	cin.clear();
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	return false;
}

void PrintQualityInfo(WeaponQuality quality)
{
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
}

//выбор класса и качества оружия
bool CreateNewHero(Player& player)
{
	int choice = 0;
	cout << "Присядь путник у костра и расскажи, кто ты:" << endl;
	cout << "\t1 - воин\n\t2 - волшебник\n\t3 - паладин\n\t4 - лучник\n\t5 - разбойник" << endl;

	if (!ReadInt(choice) || choice < 1 || choice > 5) {
		cout << "Таких героев еще не было в наших краях.\nПопытай удачу в поле!" << endl;
		return false;
	}

	PlayerClass type = static_cast<PlayerClass>(choice);

	switch (type)
	{
	case PlayerClass::warrior:
		cout << "Воин — мастер ближнего боя, высокая броня и сила.\n"; break;
	case PlayerClass::wizard:
		cout << "Маг — повелитель стихий, большой урон, но мало здоровья.\n"; break;
	case PlayerClass::paladin:
		cout << "Паладин — сочетает силу воина и магию волшебника.\n"; break;
	case PlayerClass::archer:
		cout << "Лучник — быстрый стрелок, бьёт издалека.\n"; break;
	case PlayerClass::rogue:
		cout << "Разбойник — скрытный убийца с высоким уроном.\n"; break;
	default: break;
	}

	int q = 0;
	cout << "\nВыберите качество оружия:" << endl;
	cout << "\t1 - Обычное\n\t2 - Необычное\n\t3 - Редкое\n\t4 - Эпическое\n\t5 - Легендарное" << endl;

	if (!ReadInt(q) || q < 1 || q > 5) {
		cout << "Некорректное качество оружия." << endl;
		return false;
	}

	//преобразование числа в enum class и вывод в консоль
	WeaponQuality quality = static_cast<WeaponQuality>(q);
	cout << "\nИндекс выбранного персонажа: " << choice << endl;
	cout << "Индекс выбранного качества:   " << q << endl;
	PrintQualityInfo(quality);

	player.Create(CreateCharacter(type)); //фабрика создаёт объект нужного класса, Player запускает его Create()
	player.SetWeaponQuality(quality);
	cout << "\n--- Итоговые характеристики ---" << endl;
	player.ShowInfo();
	return true;
}

int main()
{
#ifdef _WIN32
	system("chcp 1251 > nul");
	setlocale(LC_ALL, "Rus");
#endif

	//подписчики на события: код расширяемый, можно добавлять новых подписчиков, не изменяя классы персонажей
	GameLog log;
	GameStatistics statistics;
	GameEvents events;
	events.Subscribe(log);
	events.Subscribe(statistics);

	Player player;
	player.SetEvents(events);

	GameState currentState = GameState::MainMenu;

	while (currentState != GameState::Exit)
	{
		switch (currentState)
		{
		case GameState::MainMenu:
		{
			ClearScreen();
			cout << "=== Agrarnii ===" << endl;
			cout << "1 - Создать нового героя" << endl;
			cout << "2 - Характеристики героя" << endl;
			cout << "3 - Повысить уровень" << endl;
			cout << "4 - Сохранить игру" << endl;
			cout << "5 - Загрузить игру" << endl;
			cout << "6 - Выход" << endl;

			int menuChoice = 0;
			if (!ReadInt(menuChoice) || menuChoice < 1 || menuChoice > 6)
			{
				if (cin.eof())
				{
					currentState = GameState::Exit;
					break;
				}
				cout << "Введите число от 1 до 6." << endl;
				WaitEnter();
				break;
			}

			switch (menuChoice)
			{
			case 1:
			{
				CreateNewHero(player);
				WaitEnter();
				break;
			}
			case 2:
			{
				if (player.HasCharacter())
					player.ShowInfo();
				else
					cout << "Сначала создайте героя." << endl;
				WaitEnter();
				break;
			}
			case 3:
			{
				if (player.HasCharacter())
					player.LvlUp();
				else
					cout << "Сначала создайте героя." << endl;
				WaitEnter();
				break;
			}
			case 4:
			{
				if (player.Save("save.txt"))
					cout << "Игра сохранена!" << endl;
				else
					cout << "Ошибка сохранения!" << endl;
				WaitEnter();
				break;
			}
			case 5:
			{
				if (player.Load("save.txt"))
					cout << "Игра загружена!" << endl;
				else
					cout << "Ошибка загрузки!" << endl;
				WaitEnter();
				break;
			}
			case 6:
			{
				currentState = GameState::Exit;
				break;
			}
			default:
				break;
			}
			break;
		}
		default:
			currentState = GameState::Exit;
			break;
		}
	}

	statistics.Show();

	Weapon axe, sword; //сравниваем
	axe.damage = 25; sword.damage = 25;
	axe.quality = WeaponQuality::Common; sword.quality = WeaponQuality::Epic;
	axe.name = "Топор", sword.name = "Меч";
	if (axe != sword)
		cout << "разное оружие" << endl;
	else
		cout << "одинаковое оружие" << endl;

	if (axe >= sword)
		cout << "топор не хуже меча" << endl;
	else
		cout << "меч лучше топора" << endl;

	return 0;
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