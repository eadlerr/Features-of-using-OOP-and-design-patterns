#pragma once

#include "Participant.h"


class RunnerSpec : public ParticipantSpec {
public:
    std::string distance;
    RunnerSpec(const std::string& name, int age, double rating, const std::string& dist)
        : ParticipantSpec(name, age, rating), distance(dist) {
    }
    SportType getSpecType() const override { return TYPE_RUNNER; }
};

class SwimmerSpec : public ParticipantSpec {
public:
    std::string swimStyle;
    SwimmerSpec(const std::string& name, int age, double rating, const std::string& style)
        : ParticipantSpec(name, age, rating), swimStyle(style) {
    }
    SportType getSpecType() const override { return TYPE_SWIMMER; }
};

class TeamPlayerSpec : public ParticipantSpec {
public:
    std::string teamName;
    std::string position;
    TeamPlayerSpec(const std::string& name, int age, double rating, const std::string& team, const std::string& pos)
        : ParticipantSpec(name, age, rating), teamName(team), position(pos) {
    }
    SportType getSpecType() const override { return TYPE_TEAM_PLAYER; }
};

class BoxerSpec : public ParticipantSpec {
public:
    std::string weightCategory;
    BoxerSpec(const std::string& name, int age, double rating, const std::string& weightCat)
        : ParticipantSpec(name, age, rating), weightCategory(weightCat) {
    }
    SportType getSpecType() const override { return TYPE_BOXER; }
};

class GymnastSpec : public ParticipantSpec {
public:
    std::string apparatus;
    GymnastSpec(const std::string& name, int age, double rating, const std::string& app)
        : ParticipantSpec(name, age, rating), apparatus(app) {
    }
    SportType getSpecType() const override { return TYPE_GYMNAST; }
};


class Runner : public Participant {
private:
    std::string distance;
public:
    Runner();
    Runner(int id, const std::string& name, int age, double rating, const std::string& distance);
    Runner(const RunnerSpec* spec);

    void inputData() override;
    void editData() override;
    void displayRow(std::ostream& out = std::cout) const override;
    std::string getTypeName() const override;
    void saveToStream(std::ofstream& out) const override;
    Runner* clone() const override;

    static Participant* makeDefault();
    static void Register();
};

class Swimmer : public Participant {
private:
    std::string swimStyle;
public:
    Swimmer();
    Swimmer(int id, const std::string& name, int age, double rating, const std::string& swimStyle);
    Swimmer(const SwimmerSpec* spec);

    void inputData() override;
    void editData() override;
    void displayRow(std::ostream& out = std::cout) const override;
    std::string getTypeName() const override;
    void saveToStream(std::ofstream& out) const override;
    Swimmer* clone() const override;

    static Participant* makeDefault();
    static void Register();
};

class TeamPlayer : public Participant {
private:
    std::string teamName;
    std::string position;
public:
    TeamPlayer();
    TeamPlayer(int id, const std::string& name, int age, double rating, const std::string& team, const std::string& pos);
    TeamPlayer(const TeamPlayerSpec* spec);

    void inputData() override;
    void editData() override;
    void displayRow(std::ostream& out = std::cout) const override;
    std::string getTypeName() const override;
    void saveToStream(std::ofstream& out) const override;
    TeamPlayer* clone() const override;

    static Participant* makeDefault();
    static void Register();
};

class Boxer : public Participant {
private:
    std::string weightCategory;
public:
    Boxer();
    Boxer(int id, const std::string& name, int age, double rating, const std::string& weightCategory);
    Boxer(const BoxerSpec* spec);

    void inputData() override;
    void editData() override;
    void displayRow(std::ostream& out = std::cout) const override;
    std::string getTypeName() const override;
    void saveToStream(std::ofstream& out) const override;
    Boxer* clone() const override;

    static Participant* makeDefault();
    static void Register();
};

class Gymnast : public Participant {
private:
    std::string apparatus;
public:
    Gymnast();
    Gymnast(int id, const std::string& name, int age, double rating, const std::string& apparatus);
    Gymnast(const GymnastSpec* spec);

    void inputData() override;
    void editData() override;
    void displayRow(std::ostream& out = std::cout) const override;
    std::string getTypeName() const override;
    void saveToStream(std::ofstream& out) const override;
    Gymnast* clone() const override;

    static Participant* makeDefault();
    static void Register();
};
