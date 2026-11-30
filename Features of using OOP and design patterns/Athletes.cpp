#include "Athletes.h"
#include "Factories.h"
#include "Utils.h"
#include <iomanip>

using namespace std;

// 1. RUNNER 
Runner::Runner() : Participant(0, "Новичок (Бег)", 19, 55.0), distance("100 м") {}
Runner::Runner(int id, const string& name, int age, double rating, const string& distance)
    : Participant(id, name, age, rating), distance(distance) {
}
Runner::Runner(const RunnerSpec* spec)
    : Participant(0, spec->fullName, spec->age, spec->rating), distance(spec->distance) {
}

void Runner::inputData() {
    Participant::inputData();
    distance = getSafeString("Введите дистанцию (напр. 100 м, 400 м, марафон): ");
}

void Runner::editData() {
    setConsoleColor(13);
    cout << "\n--- Редактирование бегуна [ID: " << id << "] ---\n";
    setConsoleColor(7);

    cout << "1. ФИО (" << fullName << ")\n";
    cout << "2. Возраст (" << age << ")\n";
    cout << "3. Рейтинг (" << rating << ")\n";
    cout << "4. Дистанция (" << distance << ")\n";
    int ch = getSafeInt("Выберите поле для изменения (0 - отмена): ", 0, 4);
    switch (ch) {
    case 1: fullName = getSafeString("Новое ФИО: "); break;
    case 2: age = getSafeInt("Новый возраст: ", 10, 100); break;
    case 3: rating = getSafeDouble("Новый рейтинг (10-100): ", 10.0, 100.0); break;
    case 4: distance = getSafeString("Новая дистанция: "); break;
    default: break;
    }
}

void Runner::displayRow(ostream& out) const {
    string extra = "Дистанция: " + distance;
    out << "| " << left << setw(4) << id
        << "| " << left << setw(15) << "Бегун"
        << "| " << left << setw(36) << fullName.substr(0, 35)
        << "| " << right << setw(5) << age
        << " | " << right << setw(7) << fixed << setprecision(1) << rating
        << " | " << left << setw(30) << extra.substr(0, 29) << "\n";
}

string Runner::getTypeName() const { return "Runner"; }
void Runner::saveToStream(ofstream& out) const {
    Participant::saveToStream(out);
    out << distance << '\n';
}
Runner* Runner::clone() const { return new Runner(*this); }
Participant* Runner::makeDefault() { return new Runner(); }
void Runner::Register() { DynamicFactoryRegistry::registerType("Бегун (Runner)", Runner::makeDefault); }

// 2. SWIMMER 
Swimmer::Swimmer() : Participant(0, "Новичок (Плавание)", 18, 60.0), swimStyle("Кроль") {}
Swimmer::Swimmer(int id, const string& name, int age, double rating, const string& swimStyle)
    : Participant(id, name, age, rating), swimStyle(swimStyle) {
}
Swimmer::Swimmer(const SwimmerSpec* spec)
    : Participant(0, spec->fullName, spec->age, spec->rating), swimStyle(spec->swimStyle) {
}

void Swimmer::inputData() {
    Participant::inputData();
    swimStyle = getSafeString("Введите стиль плавания (кроль, брасс, баттерфляй): ");
}

void Swimmer::editData() {
    setConsoleColor(13);
    cout << "\n--- Редактирование пловца [ID: " << id << "] ---\n";
    setConsoleColor(7);

    cout << "1. ФИО (" << fullName << ")\n";
    cout << "2. Возраст (" << age << ")\n";
    cout << "3. Рейтинг (" << rating << ")\n";
    cout << "4. Стиль плавания (" << swimStyle << ")\n";
    int ch = getSafeInt("Выберите поле для изменения (0 - отмена): ", 0, 4);
    switch (ch) {
    case 1: fullName = getSafeString("Новое ФИО: "); break;
    case 2: age = getSafeInt("Новый возраст: ", 10, 100); break;
    case 3: rating = getSafeDouble("Новый рейтинг (10-100): ", 10.0, 100.0); break;
    case 4: swimStyle = getSafeString("Новый стиль: "); break;
    default: break;
    }
}

void Swimmer::displayRow(ostream& out) const {
    string extra = "Стиль: " + swimStyle;
    out << "| " << left << setw(4) << id
        << "| " << left << setw(15) << "Пловец"
        << "| " << left << setw(36) << fullName.substr(0, 35)
        << "| " << right << setw(5) << age
        << " | " << right << setw(7) << fixed << setprecision(1) << rating
        << " | " << left << setw(30) << extra.substr(0, 29) << "\n";
}

string Swimmer::getTypeName() const { return "Swimmer"; }
void Swimmer::saveToStream(ofstream& out) const {
    Participant::saveToStream(out);
    out << swimStyle << '\n';
}
Swimmer* Swimmer::clone() const { return new Swimmer(*this); }
Participant* Swimmer::makeDefault() { return new Swimmer(); }
void Swimmer::Register() { DynamicFactoryRegistry::registerType("Пловец (Swimmer)", Swimmer::makeDefault); }

// 3. TEAM PLAYER 
TeamPlayer::TeamPlayer() : Participant(0, "Новичок (Команда)", 21, 65.0), teamName("БГУИР"), position("Нападающий") {}
TeamPlayer::TeamPlayer(int id, const string& name, int age, double rating, const string& team, const string& pos)
    : Participant(id, name, age, rating), teamName(team), position(pos) {
}
TeamPlayer::TeamPlayer(const TeamPlayerSpec* spec)
    : Participant(0, spec->fullName, spec->age, spec->rating), teamName(spec->teamName), position(spec->position) {
}

void TeamPlayer::inputData() {
    Participant::inputData();
    teamName = getSafeString("Введите название команды: ");
    position = getSafeString("Введите амплуа / позицию: ");
}

void TeamPlayer::editData() {
    setConsoleColor(13);
    cout << "\n--- Редактирование командного игрока [ID: " << id << "] ---\n";
    setConsoleColor(7);

    cout << "1. ФИО (" << fullName << ")\n";
    cout << "2. Возраст (" << age << ")\n";
    cout << "3. Рейтинг (" << rating << ")\n";
    cout << "4. Команда (" << teamName << ")\n";
    cout << "5. Позиция (" << position << ")\n";
    int ch = getSafeInt("Выберите поле для изменения (0 - отмена): ", 0, 5);
    switch (ch) {
    case 1: fullName = getSafeString("Новое ФИО: "); break;
    case 2: age = getSafeInt("Новый возраст: ", 10, 100); break;
    case 3: rating = getSafeDouble("Новый рейтинг (10-100): ", 10.0, 100.0); break;
    case 4: teamName = getSafeString("Новая команда: "); break;
    case 5: position = getSafeString("Новая позиция: "); break;
    default: break;
    }
}

void TeamPlayer::displayRow(ostream& out) const {
    string extra = teamName + " (" + position + ")";
    out << "| " << left << setw(4) << id
        << "| " << left << setw(15) << "Командный"
        << "| " << left << setw(36) << fullName.substr(0, 35)
        << "| " << right << setw(5) << age
        << " | " << right << setw(7) << fixed << setprecision(1) << rating
        << " | " << left << setw(30) << extra.substr(0, 29) << "\n";
}

string TeamPlayer::getTypeName() const { return "TeamPlayer"; }
void TeamPlayer::saveToStream(ofstream& out) const {
    Participant::saveToStream(out);
    out << teamName << '\n' << position << '\n';
}
TeamPlayer* TeamPlayer::clone() const { return new TeamPlayer(*this); }
Participant* TeamPlayer::makeDefault() { return new TeamPlayer(); }
void TeamPlayer::Register() { DynamicFactoryRegistry::registerType("Командный игрок (TeamPlayer)", TeamPlayer::makeDefault); }

// 4. BOXER
Boxer::Boxer() : Participant(0, "Новичок (Бокс)", 22, 62.0), weightCategory("До 75 кг") {}
Boxer::Boxer(int id, const string& name, int age, double rating, const string& weightCategory)
    : Participant(id, name, age, rating), weightCategory(weightCategory) {
}
Boxer::Boxer(const BoxerSpec* spec)
    : Participant(0, spec->fullName, spec->age, spec->rating), weightCategory(spec->weightCategory) {
}

void Boxer::inputData() {
    Participant::inputData();
    weightCategory = getSafeString("Введите весовую категорию (напр. до 64 кг, до 81 кг): ");
}

void Boxer::editData() {
    setConsoleColor(13);
    cout << "\n--- Редактирование боксёра [ID: " << id << "] ---\n";
    setConsoleColor(7);

    cout << "1. ФИО (" << fullName << ")\n";
    cout << "2. Возраст (" << age << ")\n";
    cout << "3. Рейтинг (" << rating << ")\n";
    cout << "4. Весовая категория (" << weightCategory << ")\n";
    int ch = getSafeInt("Выберите поле для изменения (0 - отмена): ", 0, 4);
    switch (ch) {
    case 1: fullName = getSafeString("Новое ФИО: "); break;
    case 2: age = getSafeInt("Новый возраст: ", 10, 100); break;
    case 3: rating = getSafeDouble("Новый рейтинг (10-100): ", 10.0, 100.0); break;
    case 4: weightCategory = getSafeString("Новая весовая категория: "); break;
    default: break;
    }
}

void Boxer::displayRow(ostream& out) const {
    string extra = "Вес: " + weightCategory;
    out << "| " << left << setw(4) << id
        << "| " << left << setw(15) << "Боксёр"
        << "| " << left << setw(36) << fullName.substr(0, 35)
        << "| " << right << setw(5) << age
        << " | " << right << setw(7) << fixed << setprecision(1) << rating
        << " | " << left << setw(30) << extra.substr(0, 29) << "\n";
}

string Boxer::getTypeName() const { return "Boxer"; }
void Boxer::saveToStream(ofstream& out) const {
    Participant::saveToStream(out);
    out << weightCategory << '\n';
}
Boxer* Boxer::clone() const { return new Boxer(*this); }
Participant* Boxer::makeDefault() { return new Boxer(); }
void Boxer::Register() { DynamicFactoryRegistry::registerType("Боксёр (Boxer)", Boxer::makeDefault); }

// 5. GYMNAST 
Gymnast::Gymnast() : Participant(0, "Новичок (Гимнастика)", 17, 70.0), apparatus("Вольные упражнения") {}
Gymnast::Gymnast(int id, const string& name, int age, double rating, const string& apparatus)
    : Participant(id, name, age, rating), apparatus(apparatus) {
}
Gymnast::Gymnast(const GymnastSpec* spec)
    : Participant(0, spec->fullName, spec->age, spec->rating), apparatus(spec->apparatus) {
}

void Gymnast::inputData() {
    Participant::inputData();
    apparatus = getSafeString("Введите снаряд / дисциплину (кольца, брусья, бревно): ");
}

void Gymnast::editData() {
    setConsoleColor(13);
    cout << "\n--- Редактирование гимнаста [ID: " << id << "] ---\n";
    setConsoleColor(7);

    cout << "1. ФИО (" << fullName << ")\n";
    cout << "2. Возраст (" << age << ")\n";
    cout << "3. Рейтинг (" << rating << ")\n";
    cout << "4. Дисциплина (" << apparatus << ")\n";
    int ch = getSafeInt("Выберите поле для изменения (0 - отмена): ", 0, 4);
    switch (ch) {
    case 1: fullName = getSafeString("Новое ФИО: "); break;
    case 2: age = getSafeInt("Новый возраст: ", 10, 100); break;
    case 3: rating = getSafeDouble("Новый рейтинг (10-100): ", 10.0, 100.0); break;
    case 4: apparatus = getSafeString("Новая дисциплина: "); break;
    default: break;
    }
}
void Gymnast::displayRow(ostream& out) const {
    string extra = "Снаряд: " + apparatus;
    out << "| " << left << setw(4) << id
        << "| " << left << setw(15) << "Гимнаст"
        << "| " << left << setw(36) << fullName.substr(0, 35)
        << "| " << right << setw(5) << age
        << " | " << right << setw(7) << fixed << setprecision(1) << rating
        << " | " << left << setw(30) << extra.substr(0, 29) << "\n";
}
string Gymnast::getTypeName() const { return "Gymnast"; }
void Gymnast::saveToStream(ofstream& out) const {
    Participant::saveToStream(out);
    out << apparatus << '\n';
}
Gymnast* Gymnast::clone() const { return new Gymnast(*this); }
Participant* Gymnast::makeDefault() { return new Gymnast(); }
void Gymnast::Register() { DynamicFactoryRegistry::registerType("Гимнаст (Gymnast)", Gymnast::makeDefault); }