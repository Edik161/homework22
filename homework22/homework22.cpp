// homework22.cpp: определяет точку входа для приложения.
//

#include "homework22.h"
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <limits>


//Task1 Нужно реализовать простой рыбный справочник. В нем
//хранится название рыбы и место (пара), где она водятся.
//Task2 Сделайте проверку на то, что рыба добавлена в словарь (когда
//выбираете 2 пункт из пред задания, вводите рыбу, то если такой рыбы нет,
//вывести сообщение)
//Task3 Реализуйте возможность удалить водного обитателя в случае,
//если он неправильно записан
//Task4 Конечно все рыбные справочники содержат в себе больше
//информации, поэтому давайте его расширять.
//Пусть у нас есть рыба, место ее ловли и контакт этой турбазы. То есть щуку
//можно ловить в Москве, Истре, Сенеж и тд. Пользователь вводит рыбу,
//место, где он живет, а ему выдается телефон этой турбазы.

using namespace std;
// Структура для хранения информации о месте ловли и контакте
struct FishingInfo 
{
    string location;
    string phone;
};

class FishDirectory 
{
private:
    // Для задачи 1-3: рыба -> место обитания
    map<string, string> fishData;
    
    // Для задачи 4: рыба -> список мест ловли с контактами
    map<string, vector<FishingInfo>> extendedFishData;

public:
    // Задача 1: Добавление рыб в справочник (базовая версия)
    void addFish() 
    {
        cout << "Вы нажали кнопку «1» в данный момент в справочнике " 
             << fishData.size() << " обитателей." << "\n";
        cout << "Сколько объектов хотите добавить в словарь? (Рыба и место ее обитания)" << "\n";
        
        int count;
        cin >> count;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        for (int i = 0; i < count; i++) 
        {
            string fish, location;
            cout << "Введите рыбу: ";
            getline(cin, fish);
            cout << "Введите место обитания: ";
            getline(cin, location);
            
            fishData[fish] = location;
        }
        
        cout << "____Данные добавлены______" << "\n";
    }

    // Задача 4: Расширенное добавление
    void addExtendedFish() 
    {
        cout << "Вы нажали кнопку «1» в данный момент в справочнике " 
             << extendedFishData.size() << " записей." << "\n";
        cout << "Сколько объектов хотите добавить в словарь? (Рыба, город, телефон)" << "\n";
        
        int count;
        cin >> count;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        for (int i = 0; i < count; i++) 
        {
            string fish, location, phone;
            cout << "Введите рыбу: ";
            getline(cin, fish);
            cout << "Введите город: ";
            getline(cin, location);
            cout << "Введите телефон: ";
            getline(cin, phone);
            
            FishingInfo info;
            info.location = location;
            info.phone = phone;
            extendedFishData[fish].push_back(info);
        }
        
        cout << "____Данные добавлены______" << "\n";
    }

    // Задача 1-2: Поиск рыбы в справочнике
    void findFish() 
    {
        cout << "Вы нажали кнопку «2» Что вы хотите найти?" << "\n";
        
        string fish;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, fish);
        
        auto it = fishData.find(fish);
        if (it != fishData.end()) 
        {
            cout << "Обитает в => " << it->second << "\n";
        } 
else 
        {
            cout << "Данной рыбы нет в справочнике" << "\n";
        }
        
        cout << "____Поиск закончен______" << "\n";
    }

    // Задача 4: Расширенный поиск
    void findExtendedFish() 
    {
        cout << "Вы нажали кнопку «2» Что вы хотите найти?" << "\n";
        
        string fish, location;
        cout << "Введите рыбу: ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, fish);
        cout << "Введите город: ";
        getline(cin, location);
        
        auto it = extendedFishData.find(fish);
        if (it != extendedFishData.end()) 
        {
            bool found = false;
            for (const auto& info : it->second) 
            {
                if (info.location == location) 
                {
                    cout << "Телефон базы: " << info.phone << "\n";
                    found = true;
                    break;
                }
            }
            if (!found) 
            {
                cout << "Для данной рыбы в указанном городе нет информации" << "\n";
            }
        } else 
        {
            cout << "Данной рыбы нет в справочнике" << "\n";
        }
        
        cout << "____Поиск закончен______" << "\n";
    }

    // Задача 3: Удаление рыбы из справочника
    void deleteFish() {
        cout << "Вы нажали кнопку «4» Кого вы хотите удалить?" << "\n";
        
        string fish;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, fish);
        
        auto it = fishData.find(fish);
        if (it != fishData.end()) 
        {
            fishData.erase(it);
            cout << "____Данные удалены______" << "\n";
        } 
        else 
        {
            cout << "Данной рыбы нет в справочнике" << "\n";
        }
    }

    // Выбор режима работы
    int selectMode() 
    {
        int mode;
        cout << "Выберите режим работы:" << "\n";
        cout << "1: Базовый справочник (рыба - место обитания)" << "\n";
        cout << "2: Расширенный справочник (рыба - город - телефон)" << "\n";
        cout << "Ваш выбор: ";
        cin >> mode;
        return mode;
    }
};

int main() 
{
    setlocale(LC_ALL, "Rus");
    
    FishDirectory directory;
    int choice;
    int mode = 1; // 1 - базовый, 2 - расширенный
    
    cout << "===Программа справочник по обитателям вод===" << "\n";
    
    // Выбор режима при старте
    mode = directory.selectMode();
    
    do 
    {
        cout << "\nВыберите одну из кнопок программы" << "\n";
        cout << "1: Добавить в справочник" << "\n";
        cout << "2: Найти в справочнике" << "\n";
        cout << "3: Выйти" << "\n";
        cout << "4: Удалить запись" << "\n";
        cout << "5: Сменить режим" << "\n";
        
        cin >> choice;
        
        switch (choice) 
        {
            case 1:
                if (mode == 1) 
                {
                    directory.addFish();
                } 
                else 
                {
                    directory.addExtendedFish();
                }
                break;
            case 2:
                if (mode == 1) 
                {
                    directory.findFish();
                } 
                else 
                {
                    directory.findExtendedFish();
                }
                break;
            case 3:
                cout << "Вы нажали кнопку «3». Хорошего дня!" << "\n";
                break;
            case 4:
                if (mode == 1) 
                {
                    directory.deleteFish();
                } 
                else 
                {
                    cout << "Удаление в расширенном режиме не реализовано" << "\n";
                }
                break;
            case 5:
                mode = directory.selectMode();
                break;
            default:
                cout << "Неверный выбор! Попробуйте снова." << "\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
        }
        
    } 
    while (choice != 3);
    
    return 0;
}