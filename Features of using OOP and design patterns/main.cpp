#include "TournamentManager.h"
#include "Utils.h"
#include <iostream>
#include <windows.h>

using namespace std;

void printMainMenu() {
    cout << "\n+----------------------------------------------------------------------\n";
    setConsoleColor(13);
    cout << "|   УЧЕТ УЧАСТНИКОВ СПОРТИВНЫХ МЕРОПРИЯТИЙ (ПАТТЕРНЫ ПРОЕКТИРОВАНИЯ)\n";
    setConsoleColor(7);
    cout << "+----------------------------------------------------------------------\n";
    cout << "|  1. Просмотр списка всех участников (вывод таблицы на экран)\n";
    cout << "|  2. Создать участника: Паттерн «Фабричный метод» (enum + switch)\n";
    cout << "|  3. Создать участника: Паттерн «Фабричный метод с аргументами» (Spec)\n";
    cout << "|  4. Создать участника: Паттерн «Фабричный конструктор» (Реестр)\n";
    cout << "|  5. Создать участника: Паттерн «Полиморфная фабрика» (Федерации)\n";
    cout << "|  6. Создать участника: Паттерн «Полиморфное копирование» (clone)\n";
    cout << "|  7. Редактировать участника по ID\n";
    cout << "|  8. Удалить участника по ID\n";
    cout << "|  9. Работа с файлом данных (participants_lab6.txt)\n";
    cout << "|  0. Выход из программы\n";
    cout << "+----------------------------------------------------------------------\n";
}

void menuFiles(TournamentManager& manager) {
    while (true) {
        system("cls");
        setConsoleColor(13);
        cout << "\n--- РАБОТА С ФАЙЛОМ (participants_lab6.txt) ---\n";
        setConsoleColor(7);
        cout << "1. Просмотреть содержимое файла participants_lab6.txt в консоли\n";
        cout << "2. Принудительно сохранить текущее состояние в файл\n";
        cout << "3. Перезагрузить данные из файла\n";
        cout << "4. Сбросить и пересоздать файл с начальными 5 типами спортсменов\n";
        cout << "0. Назад в главное меню\n";

        int ch = getSafeInt("Выберите действие: ", 0, 4);
        if (ch == 0) break;
        switch (ch) {
        case 1: manager.viewRawFileInConsole(); break;
        case 2: manager.saveToFile("Ручное сохранение пользователем"); cout << "[OK] Данные сохранены.\n"; break;
        case 3: manager.loadFromFile(); cout << "[OK] Данные загружены из файла.\n"; manager.displayAll(); break;
        case 4: manager.initDefaultFile(); cout << "[OK] Файл пересоздан.\n"; manager.displayAll(); break;
        }
        waitForKey();
    }
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    TournamentManager manager("Открытый кубок БГУИР (Паттерны)", "participants_lab6.txt");

    while (true) {
        system("cls");
        manager.displayAll();
        printMainMenu();

        int choice = getSafeInt("Выберите пункт меню: ", 0, 9);
        switch (choice) {
        case 1:
            system("cls");
            manager.displayAll();
            waitForKey();
            break;
        case 2:
            manager.addViaFactoryMethod();
            waitForKey();
            break;
        case 3:
            manager.addViaFactoryWithSpec();
            waitForKey();
            break;
        case 4:
            manager.addViaDynamicRegistry();
            waitForKey();
            break;
        case 5:
            manager.addViaPolymorphicFactory();
            waitForKey();
            break;
        case 6:
            manager.addViaPolymorphicCloning();
            waitForKey();
            break;
        case 7:
            manager.editParticipantById();
            waitForKey();
            break;
        case 8:
            manager.deleteParticipantById();
            waitForKey();
            break;
        case 9:
            menuFiles(manager);
            break;
        case 0:
            cout << "\nЗавершение работы. Данные сохранены в participants_lab6.txt.\n";
            return 0;
        }
    }
}