#ifndef PLAYER_H
#define PLAYER_H

#include "date.h"
#include "types.h"
#include <iostream>
#include <string>

class Player
{
protected:
    int number;
    std::string surname;
    std::string name;
    Date birthDate;
    Position position;
    int height;
    int weight;
    Hand hand;
    Status status;
    bool active;
    Date contractEnd;
    int games;
    int penaltyMinutes;
    int seasonsCount;

    void addToTotals(int seasonGames, int seasonPenaltyMinutes);
    void subtractFromTotals(int seasonGames, int seasonPenaltyMinutes);

private:
    int askSeasonNumber(const std::string& prompt, int defaultValue) const;
    void saveDynamics(int first, int second) const;

public:
    Player();
    Player(int number, const std::string& surname, const std::string& name,
           const Date& birthDate, Position position, int height, int weight,
           Hand hand, Status status, bool active, const Date& contractEnd);
    Player(const Player& other) = default;
    Player& operator=(const Player& other) = default;
    virtual ~Player();

    int getNumber() const noexcept;
    const std::string& getSurname() const noexcept;
    const std::string& getName() const noexcept;
    const Date& getBirthDate() const noexcept;
    Position getPosition() const noexcept;
    int getHeight() const noexcept;
    int getWeight() const noexcept;
    Hand getHand() const noexcept;
    Status getStatus() const noexcept;
    bool isActive() const noexcept;
    const Date& getContractEnd() const noexcept;
    int getGames() const noexcept;
    int getPenaltyMinutes() const noexcept;
    int getSeasonsCount() const noexcept;

    void setNumber(int value);
    void setSurname(const std::string& value);
    void setName(const std::string& value);
    void setBirthDate(const Date& value);
    void setHeight(int value);
    void setWeight(int value);
    void setHand(Hand value);
    void setStatus(Status value);
    void setActive(bool value);
    void setContractEnd(const Date& value);

    void setField(Field field, const std::string& value);

    int age() const;
    int daysToContractEnd() const;

    virtual double rating() const = 0;
    virtual double seasonRating(int n) const = 0;
    virtual int seasonYear(int n) const = 0;
    virtual std::string seasonToString(int i) const = 0;
    virtual void addSeasonFromString(const std::string& text) = 0;
    virtual void removeSeason(int index) = 0;
    virtual std::string dynamicsText(int first, int second) const = 0;

    virtual bool hasField(Field field) const;
    virtual double fieldNumber(Field field) const;
    virtual std::string fieldText(Field field) const;

    virtual void write(std::ostream& out) const;
    virtual void read(std::istream& in);
    virtual void writeBinary(std::ostream& out) const;
    virtual void readBinary(std::istream& in);

    double ratingChange();
    std::string toString() const;
    void appendToFile(const std::string& playersPath, const std::string& seasonsPath) const;

    static std::string tableHeader();
    std::string tableRow() const;

    bool operator==(const Player& other) const noexcept;
    bool operator!=(const Player& other) const noexcept;
    bool operator<(const Player& other) const noexcept;

    friend std::ostream& operator<<(std::ostream& out, const Player& player);
    friend std::istream& operator>>(std::istream& in, Player& player);
};

#endif
