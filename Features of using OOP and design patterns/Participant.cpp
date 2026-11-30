#include "Participant.h"
#include "Utils.h"
#include <iomanip>

using namespace std;

Participant::Participant() : id(0), fullName("Неизвестно"), age(18), rating(50.0) {}

Participant::Participant(int id, const string& fullName, int age, double rating)
    : id(id), fullName(fullName), age(age), rating(rating) {
}

Participant::Participant(const Participant& other)
    : id(other.id), fullName(other.fullName), age(other.age), rating(other.rating) {
}

Participant::~Participant() {}

int Participant::getId() const { return id; }
void Participant::setId(int newId) { id = newId; }
string Participant::getFullName() const { return fullName; }
int Participant::getAge() const { return age; }
double Participant::getRating() const { return rating; }

void Participant::setFullName(const string& fullName) { this->fullName = fullName; }
void Participant::setAge(int age) { if (age >= 10 && age <= 100) this->age = age; }
void Participant::setRating(double rating) { if (rating >= 10.0 && rating <= 100.0) this->rating = rating; }

void Participant::inputData() {
    fullName = getSafeString("Введите ФИО спортсмена: ");
    age = getSafeInt("Введите возраст: ", 10, 100);
    rating = getSafeDouble("Введите рейтинг (10-100): ", 10.0, 100.0);
}

void Participant::editData() {
    setConsoleColor(13);
    cout << "\n--- Редактирование участника [ID: " << id << "] ---\n";
    setConsoleColor(7);

    cout << "1. ФИО (" << fullName << ")\n";
    cout << "2. Возраст (" << age << ")\n";
    cout << "3. Рейтинг (" << rating << ")\n";
    int ch = getSafeInt("Выберите поле для изменения (0 - отмена): ", 0, 3);
    switch (ch) {
    case 1: fullName = getSafeString("Новое ФИО: "); break;
    case 2: age = getSafeInt("Новый возраст: ", 10, 100); break;
    case 3: rating = getSafeDouble("Новый рейтинг (10-100): ", 10.0, 100.0); break;
    default: break;
    }
}

void Participant::saveToStream(ofstream& out) const {
    out << getTypeName() << '\n'
        << id << '\n'
        << fullName << '\n'
        << age << '\n'
        << rating << '\n';
}
