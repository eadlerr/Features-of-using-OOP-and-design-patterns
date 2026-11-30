#pragma once

#include <iostream>
#include <fstream>
#include <string>

enum SportType {
    TYPE_RUNNER = 1,
    TYPE_SWIMMER = 2,
    TYPE_TEAM_PLAYER = 3,
    TYPE_BOXER = 4,
    TYPE_GYMNAST = 5
};

class ParticipantSpec {
public:
    std::string fullName;
    int age;
    double rating;

    ParticipantSpec(const std::string& name, int age, double rating)
        : fullName(name), age(age), rating(rating) {
    }
    virtual ~ParticipantSpec() {}
    virtual SportType getSpecType() const = 0;
};

class Participant {
protected:
    int id;
    std::string fullName;
    int age;
    double rating;

public:
    Participant();
    Participant(int id, const std::string& fullName, int age, double rating);
    Participant(const Participant& other);
    virtual ~Participant();

    int getId() const;
    void setId(int newId);
    std::string getFullName() const;
    int getAge() const;
    double getRating() const;

    void setFullName(const std::string& fullName);
    void setAge(int age);
    void setRating(double rating);

    virtual void inputData();
    virtual void editData();
    virtual void displayRow(std::ostream& out = std::cout) const = 0;
    virtual std::string getTypeName() const = 0;
    virtual void saveToStream(std::ofstream& out) const;

    virtual Participant* clone() const = 0;
};
