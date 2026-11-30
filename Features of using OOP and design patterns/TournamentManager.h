#pragma once

#include "Participant.h"
#include "Factories.h"
#include <vector>
#include <string>

class TournamentManager {
private:
    std::string tournamentName;
    std::string dataFilename;
    std::string stateFilename;
    int nextId;
    std::vector<Participant*> participants;
    std::vector<SportFederation*> federations;

    void printTableHeader(const std::string& title, std::ostream& out = std::cout) const;
    void printTableFooter(std::ostream& out = std::cout) const;
    void clearParticipants();
    Participant* loadSingleParticipant(std::ifstream& in);
    void registerNewParticipant(Participant* p, const std::string& patternInfo);
    void saveRawState() const;

public:
    TournamentManager(const std::string& name, const std::string& filename);
    ~TournamentManager();

    void displayAll(std::ostream& out = std::cout) const;

    void addViaFactoryMethod();
    void addViaFactoryWithSpec();
    void addViaDynamicRegistry();
    void addViaPolymorphicFactory();
    void addViaPolymorphicCloning();

    void editParticipantById();
    void deleteParticipantById();

    void initDefaultFile();
    void saveToFile(const std::string& actionDescription = "Ручное сохранение текущего состояния") const;
    void loadFromFile();
    void viewRawFileInConsole() const;
};