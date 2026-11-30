#include "Factories.h"
#include <iostream>

using namespace std;

Participant* createParticipantFactoryMethod(SportType type) {
    switch (type) {
    case TYPE_RUNNER:      return new Runner();
    case TYPE_SWIMMER:     return new Swimmer();
    case TYPE_TEAM_PLAYER: return new TeamPlayer();
    case TYPE_BOXER:       return new Boxer();
    case TYPE_GYMNAST:     return new Gymnast();
    default:               return nullptr;
    }
}

Participant* createParticipantWithSpec(const ParticipantSpec* spec) {
    if (!spec) return nullptr;
    switch (spec->getSpecType()) {
    case TYPE_RUNNER:
        return new Runner(static_cast<const RunnerSpec*>(spec));
    case TYPE_SWIMMER:
        return new Swimmer(static_cast<const SwimmerSpec*>(spec));
    case TYPE_TEAM_PLAYER:
        return new TeamPlayer(static_cast<const TeamPlayerSpec*>(spec));
    case TYPE_BOXER:
        return new Boxer(static_cast<const BoxerSpec*>(spec));
    case TYPE_GYMNAST:
        return new Gymnast(static_cast<const GymnastSpec*>(spec));
    default:
        return nullptr;
    }
}

vector<pair<int, pair<string, ParticipantCreator>>> DynamicFactoryRegistry::registry;
int DynamicFactoryRegistry::typeCounter = 0;

void DynamicFactoryRegistry::registerType(const string& label, ParticipantCreator creator) {
    typeCounter++;
    registry.push_back(make_pair(typeCounter, make_pair(label, creator)));
}

int DynamicFactoryRegistry::getRegisteredCount() {
    return static_cast<int>(registry.size());
}

void DynamicFactoryRegistry::printRegisteredTypes() {
    for (const auto& item : registry) {
        cout << item.first << ". " << item.second.first << "\n";
    }
}

Participant* DynamicFactoryRegistry::createByIndex(int index) {
    if (index < 1 || index > static_cast<int>(registry.size())) {
        return nullptr;
    }
    ParticipantCreator creator = registry[index - 1].second.second;
    return creator();
}

Runner* AthleticsFederation::recruitAthlete() const {
    return new Runner(0, "Сборник (Лёгкая атлетика)", 21, 85.0, "200 м");
}

Swimmer* AquaticsFederation::recruitAthlete() const {
    return new Swimmer(0, "Сборник (Плавание)", 20, 88.5, "Баттерфляй");
}

TeamPlayer* TeamSportsFederation::recruitAthlete() const {
    return new TeamPlayer(0, "Сборник (Командный)", 23, 82.0, "Сборная РБ", "Капитан");
}

Boxer* BoxingFederation::recruitAthlete() const {
    return new Boxer(0, "Сборник (Бокс)", 24, 86.0, "До 81 кг");
}

Gymnast* GymnasticsFederation::recruitAthlete() const {
    return new Gymnast(0, "Сборник (Гимнастика)", 18, 91.0, "Кольца");
}
