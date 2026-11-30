#include "TournamentManager.h"
#include "Athletes.h"
#include "Utils.h"
#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

TournamentManager::TournamentManager(const string& name, const string& filename)
    : tournamentName(name), dataFilename(filename), stateFilename("state_lab6.dat"), nextId(1) {
    Runner::Register();
    Swimmer::Register();
    TeamPlayer::Register();
    Boxer::Register();
    Gymnast::Register();

    federations.push_back(new AthleticsFederation());
    federations.push_back(new AquaticsFederation());
    federations.push_back(new TeamSportsFederation());
    federations.push_back(new BoxingFederation());
    federations.push_back(new GymnasticsFederation());

    ifstream checkState(stateFilename);
    ifstream checkTable(dataFilename);
    if (!checkState.good() || !checkTable.good()) {
        checkState.close();
        checkTable.close();
        initDefaultFile();
    }
    else {
        checkState.close();
        checkTable.close();
        loadFromFile();
    }
}

TournamentManager::~TournamentManager() {
    clearParticipants();
    for (SportFederation* fed : federations) {
        delete fed;
    }
    federations.clear();
}

void TournamentManager::clearParticipants() {
    for (Participant* p : participants) {
        delete p;
    }
    participants.clear();
}

void TournamentManager::printTableHeader(const string& title, ostream& out) const {
    string line(108, '=');
    string subline(108, '-');
    out << "\n" << line << "\n";

    if (&out == &cout) setConsoleColor(13);
    out << "  " << title << "\n";
    if (&out == &cout) setConsoleColor(7);

    out << line << "\n";
    out << "| " << left << setw(4) << "ID"
        << "| " << left << setw(15) << "Категория"
        << "| " << left << setw(36) << "ФИО спортсмена"
        << "| " << left << setw(5) << "Возр."
        << " | " << left << setw(7) << "Рейтинг"
        << " | " << left << setw(30) << "Специализация / Доп. инфо" << "\n";
    out << subline << "\n";
}

void TournamentManager::printTableFooter(ostream& out) const {
    out << string(108, '=') << "\n";
}

void TournamentManager::displayAll(ostream& out) const {
    string border(108, '=');
    out << "\n" << border << "\n";

    if (&out == &cout) setConsoleColor(13);
    out << "   СОСТОЯНИЕ ТУРНИРА: " << tournamentName << " (Всего участников: " << participants.size() << ")\n";
    if (&out == &cout) setConsoleColor(7);

    out << border << "\n";
    printTableHeader("СПИСОК ЗАРЕГИСТРИРОВАННЫХ СПОРТСМЕНОВ (5 ТИПОВ ОБЪЕКТОВ):", out);

    if (participants.empty()) {
        out << "| Список участников пуст.\n";
    }
    else {
        for (const Participant* p : participants) {
            p->displayRow(out);
        }
    }
    printTableFooter(out);
}

void TournamentManager::registerNewParticipant(Participant* p, const string& patternInfo) {
    if (!p) {
        cout << "\n[!] Ошибка создания объекта.\n";
        return;
    }
    p->setId(nextId++);
    participants.push_back(p);
    saveToFile("Создание объекта через паттерн «" + patternInfo + "» [ID: " + to_string(p->getId()) + " - " + p->getFullName() + "]");
    cout << "\n[OK] Создан объект через паттерн «" << patternInfo << "» (ID: " << p->getId() << "). Файл обновлён.\n";
    displayAll();
}

// 1. ПАТТЕРН «ФАБРИЧНЫЙ МЕТОД»
void TournamentManager::addViaFactoryMethod() {
    setConsoleColor(13);
    cout << "\n--- ПАТТЕРН 1: ФАБРИЧНЫЙ МЕТОД (enum + switch) ---\n";
    setConsoleColor(7);

    cout << "1. Бегун (Runner)\n";
    cout << "2. Пловец (Swimmer)\n";
    cout << "3. Командный игрок (TeamPlayer)\n";
    cout << "4. Боксёр (Boxer)\n";
    cout << "5. Гимнаст (Gymnast)\n";
    cout << "0. Отмена\n";

    int ch = getSafeInt("Выберите тип: ", 0, 5);
    if (ch == 0) return;

    Participant* p = createParticipantFactoryMethod(static_cast<SportType>(ch));
    if (p) {
        cout << "\nЗаполните данные для созданного объекта:\n";
        p->inputData();
    }
    registerNewParticipant(p, "Фабричный метод");
}

// 2. ПАТТЕРН «ФАБРИЧНЫЙ МЕТОД С АРГУМЕНТАМИ»
void TournamentManager::addViaFactoryWithSpec() {
    setConsoleColor(13);
    cout << "\n--- ПАТТЕРН 2: ФАБРИЧНЫЙ МЕТОД С АРГУМЕНТАМИ (Иерархия Spec) ---\n";
    setConsoleColor(7);

    cout << "1. Бегун (RunnerSpec)\n";
    cout << "2. Пловец (SwimmerSpec)\n";
    cout << "3. Командный игрок (TeamPlayerSpec)\n";
    cout << "4. Боксёр (BoxerSpec)\n";
    cout << "5. Гимнаст (GymnastSpec)\n";
    cout << "0. Отмена\n";

    int ch = getSafeInt("Выберите тип спецификации: ", 0, 5);
    if (ch == 0) return;

    string name = getSafeString("Введите ФИО спортсмена: ");
    int age = getSafeInt("Введите возраст: ", 10, 100);
    double rating = getSafeDouble("Введите рейтинг (10-100): ", 10.0, 100.0);

    ParticipantSpec* spec = nullptr;
    if (ch == 1) {
        string dist = getSafeString("Введите дистанцию: ");
        spec = new RunnerSpec(name, age, rating, dist);
    }
    else if (ch == 2) {
        string style = getSafeString("Введите стиль плавания: ");
        spec = new SwimmerSpec(name, age, rating, style);
    }
    else if (ch == 3) {
        string team = getSafeString("Введите название команды: ");
        string pos = getSafeString("Введите позицию: ");
        spec = new TeamPlayerSpec(name, age, rating, team, pos);
    }
    else if (ch == 4) {
        string weight = getSafeString("Введите весовую категорию: ");
        spec = new BoxerSpec(name, age, rating, weight);
    }
    else if (ch == 5) {
        string app = getSafeString("Введите снаряд / дисциплину: ");
        spec = new GymnastSpec(name, age, rating, app);
    }

    Participant* p = createParticipantWithSpec(spec);
    delete spec;
    registerNewParticipant(p, "Фабричный метод с аргументами (Spec)");
}

// 3. ПАТТЕРН «ФАБРИЧНЫЙ КОНСТРУКТОР» (РЕЕСТР) 
void TournamentManager::addViaDynamicRegistry() {
    setConsoleColor(13);
    cout << "\n--- ПАТТЕРН 3: ФАБРИЧНЫЙ КОНСТРУКТОР (Динамический реестр типов) ---\n";
    setConsoleColor(7);

    cout << "Зарегистрированные в реестре классы (без использования enum/switch):\n";
    DynamicFactoryRegistry::printRegisteredTypes();
    cout << "0. Отмена\n";

    int maxIdx = DynamicFactoryRegistry::getRegisteredCount();
    int ch = getSafeInt("Выберите ID типа из реестра: ", 0, maxIdx);
    if (ch == 0) return;

    Participant* p = DynamicFactoryRegistry::createByIndex(ch);
    if (p) {
        cout << "\nЗаполните данные для сконструированного объекта:\n";
        p->inputData();
    }
    registerNewParticipant(p, "Фабричный конструктор (Реестр)");
}

// 4. ПАТТЕРН «ПОЛИМОРФНАЯ ФАБРИКА» 
void TournamentManager::addViaPolymorphicFactory() {
    setConsoleColor(13);
    cout << "\n--- ПАТТЕРН 4: ПОЛИМОРФНАЯ ФАБРИКА (Спортивные федерации) ---\n";
    setConsoleColor(7);

    cout << "Каждая федерация сама определяет тип выпускаемого спортсмена:\n";
    for (size_t i = 0; i < federations.size(); ++i) {
        cout << (i + 1) << ". " << federations[i]->getFederationName() << "\n";
    }
    cout << "0. Отмена\n";

    int ch = getSafeInt("Выберите федерацию: ", 0, static_cast<int>(federations.size()));
    if (ch == 0) return;

    Participant* p = federations[ch - 1]->recruitAthlete();
    if (p) {
        cout << "\nЗаполните данные для спортсмена, выпущенного федерацией:\n";
        p->inputData();
    }
    registerNewParticipant(p, "Полиморфная фабрика (" + federations[ch - 1]->getFederationName() + ")");
}

// 5. ПАТТЕРН «ПОЛИМОРФНОЕ КОПИРОВАНИЕ» (CLONE) 
void TournamentManager::addViaPolymorphicCloning() {
    if (participants.empty()) {
        cout << "\nСписок участников пуст — нечего клонировать!\n";
        return;
    }
    displayAll();

    setConsoleColor(13);
    cout << "\n--- ПАТТЕРН 5: ПОЛИМОРФНОЕ КОПИРОВАНИЕ (Метод clone()) ---\n";
    setConsoleColor(7);

    int targetId = getSafeInt("Введите ID участника для создания его копии (0 - отмена): ", 0);
    if (targetId == 0) return;

    Participant* found = nullptr;
    for (Participant* p : participants) {
        if (p->getId() == targetId) {
            found = p;
            break;
        }
    }

    if (!found) {
        cout << "\n[!] Участник с ID " << targetId << " не найден.\n";
        return;
    }

    Participant* copyObj = found->clone();
    copyObj->setFullName(found->getFullName() + " (Копия)");
    registerNewParticipant(copyObj, "Полиморфное копирование clone() от ID " + to_string(targetId));
}

// РЕДАКТИРОВАНИЕ И УДАЛЕНИЕ 

void TournamentManager::editParticipantById() {
    if (participants.empty()) {
        cout << "\nСписок участников пуст!\n";
        return;
    }
    displayAll();
    int targetId = getSafeInt("Введите ID участника для редактирования (0 - отмена): ", 0);
    if (targetId == 0) return;

    for (Participant* p : participants) {
        if (p->getId() == targetId) {
            p->editData();
            saveToFile("Редактирование участника [ID: " + to_string(targetId) + " - " + p->getFullName() + "]");
            cout << "\n[OK] Данные обновлены. Файл синхронизирован.\n";
            displayAll();
            return;
        }
    }
    cout << "\n[!] Участник с ID " << targetId << " не найден.\n";
}

void TournamentManager::deleteParticipantById() {
    if (participants.empty()) {
        cout << "\nСписок участников пуст!\n";
        return;
    }
    displayAll();
    int targetId = getSafeInt("Введите ID участника для удаления (0 - отмена): ", 0);
    if (targetId == 0) return;

    for (auto it = participants.begin(); it != participants.end(); ++it) {
        if ((*it)->getId() == targetId) {
            string deletedName = (*it)->getFullName();
            delete* it;
            participants.erase(it);
            saveToFile("Удаление участника [ID: " + to_string(targetId) + " - " + deletedName + "]");
            cout << "\n[OK] Участник с ID " << targetId << " удалён. Файл обновлён.\n";
            displayAll();
            return;
        }
    }
    cout << "\n[!] Участник с ID " << targetId << " не найден.\n";
}
// ==================== РАБОТА С ФАЙЛАМИ ====================
void TournamentManager::initDefaultFile() {
    clearParticipants();
    nextId = 1;
    participants.push_back(new Runner(nextId++, "Иванов Алексей Сергеевич", 21, 78.5, "100 м"));
    participants.push_back(new Swimmer(nextId++, "Ковалёва Елена Викторовна", 19, 91.2, "Кроль"));
    participants.push_back(new TeamPlayer(nextId++, "Смирнов Дмитрий Игоревич", 24, 84.0, "Минск-2006", "Разыгрывающий"));
    participants.push_back(new Boxer(nextId++, "Сидоров Павел Николаевич", 22, 76.0, "До 75 кг"));
    participants.push_back(new Gymnast(nextId++, "Петрова Анна Андреевна", 18, 94.5, "Бревно"));
    ofstream clearLog(dataFilename, ios::trunc);
    clearLog.close();
    saveToFile("Инициализация стартового списка (5 типов объектов)");
}
void TournamentManager::saveRawState() const {
    ofstream out(stateFilename);
    if (!out.is_open()) return;
    out << tournamentName << '\n';
    out << participants.size() << '\n';
    for (const Participant* p : participants) {
        p->saveToStream(out);
    }
    out.close();
}
void TournamentManager::saveToFile(const string& actionDescription) const {
    saveRawState();
    ofstream out(dataFilename, ios::app);
    if (!out.is_open()) {
        cerr << "Ошибка открытия файла " << dataFilename << " для записи!\n";
        return;
    }
    out << "\n############################################################################################################\n";
    out << ">>> ДЕЙСТВИЕ: " << actionDescription << "\n";
    out << "############################################################################################################\n";
    displayAll(out);
    out << "\n\n";
    out.close();
}
Participant* TournamentManager::loadSingleParticipant(ifstream& in) {
    string type, name;
    int id, age;
    double rating;
    getline(in, type);
    in >> id; in.ignore();
    getline(in, name);
    in >> age; in.ignore();
    in >> rating; in.ignore();
    if (id >= nextId) {
        nextId = id + 1;
    }
    if (type == "Runner") {
        string dist;
        getline(in, dist);
        return new Runner(id, name, age, rating, dist);
    }
    else if (type == "Swimmer") {
        string style;
        getline(in, style);
        return new Swimmer(id, name, age, rating, style);
    }
    else if (type == "TeamPlayer") {
        string team, pos;
        getline(in, team);
        getline(in, pos);
        return new TeamPlayer(id, name, age, rating, team, pos);
    }
    else if (type == "Boxer") {
        string weight;
        getline(in, weight);
        return new Boxer(id, name, age, rating, weight);
    }
    else if (type == "Gymnast") {
        string app;
        getline(in, app);
        return new Gymnast(id, name, age, rating, app);
    }
    return nullptr;
}
void TournamentManager::loadFromFile() {
    ifstream in(stateFilename);
    if (!in.is_open()) {
        cerr << "Файл состояния не найден!\n";
        return;
    }
    clearParticipants();
    nextId = 1;
    getline(in, tournamentName);
    int cnt = 0;
    in >> cnt; in.ignore();
    for (int i = 0; i < cnt; ++i) {
        Participant* p = loadSingleParticipant(in);
        if (p) participants.push_back(p);
    }
    in.close();
}
void TournamentManager::viewRawFileInConsole() const {
    ifstream in(dataFilename);
    if (!in.is_open()) {
        cout << "Файл " << dataFilename << " не найден!\n";
        return;
    }
    setConsoleColor(13);
    cout << "\n================ СОДЕРЖИМОЕ ФАЙЛА (" << dataFilename << ") ================\n";
    setConsoleColor(7);
    string line;
    while (getline(in, line)) {
        if (line.rfind(">>> ДЕЙСТВИЕ:", 0) == 0 || line.find("СОСТОЯНИЕ ТУРНИРА:") != string::npos || line.find("СПИСОК ЗАРЕГИСТРИРОВАННЫХ") != string::npos) {
            setConsoleColor(13);
            cout << line << "\n";
            setConsoleColor(7);
        }
        else {
            cout << line << "\n";
        }
    }
    cout << "=====================================================================\n";
    in.close();
}