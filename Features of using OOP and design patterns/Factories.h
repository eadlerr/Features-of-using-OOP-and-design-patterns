#pragma once

#include "Participant.h"
#include "Athletes.h"
#include <vector>
#include <utility>
#include <string>

Participant* createParticipantFactoryMethod(SportType type);

Participant* createParticipantWithSpec(const ParticipantSpec* spec);

typedef Participant* (*ParticipantCreator)();

class DynamicFactoryRegistry {
private:
    static std::vector<std::pair<int, std::pair<std::string, ParticipantCreator>>> registry;
    static int typeCounter;

public:
    static void registerType(const std::string& label, ParticipantCreator creator);
    static int getRegisteredCount();
    static void printRegisteredTypes();
    static Participant* createByIndex(int index);
};

class SportFederation {
public:
    virtual ~SportFederation() {}
    virtual std::string getFederationName() const = 0;
    virtual Participant* recruitAthlete() const = 0;
};

class AthleticsFederation : public SportFederation {
public:
    std::string getFederationName() const override { return "Федерация лёгкой атлетики"; }
    Runner* recruitAthlete() const override; 
};

class AquaticsFederation : public SportFederation {
public:
    std::string getFederationName() const override { return "Федерация водных видов спорта"; }
    Swimmer* recruitAthlete() const override; 
};

class TeamSportsFederation : public SportFederation {
public:
    std::string getFederationName() const override { return "Ассоциация игровых видов спорта"; }
    TeamPlayer* recruitAthlete() const override; 
};

class BoxingFederation : public SportFederation {
public:
    std::string getFederationName() const override { return "Федерация бокса"; }
    Boxer* recruitAthlete() const override; 
};

class GymnasticsFederation : public SportFederation {
public:
    std::string getFederationName() const override { return "Федерация спортивной гимнастики"; }
    Gymnast* recruitAthlete() const override; 
};