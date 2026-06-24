#include "Player.hpp"
#include <iomanip>

Player::Player()
    : name(""), fields{ 0, Position::UNKNOWN, 0.0, 0, 0 }
{
}

Player::Player(const myString& name, unsigned number, Position position, double salary, /*double transferV, */ unsigned matchesPlayed, unsigned goalsScored)
    : name(name), fields{ number, position, salary, matchesPlayed, goalsScored }
{
}

myString Player::getName() const { return name; }
unsigned Player::getNumber() const { return fields.number; }
Position Player::getPosition() const { return fields.position; }

myString Player::getPosition_str() const
{
    switch (fields.position)
    {
    case Position::Goalkeeper: return "Goalkeeper";
    case Position::Defender:   return "Defender";
    case Position::Midfielder: return "Midfielder";
    case Position::Winger:     return "Winger";
    case Position::Forward:    return "Forward";
    case Position::UNKNOWN:
    default:                   return "Unknown";
    }
}

double Player::getSalary() const { return fields.salary; }

double Player::getTransferValue() const
{
    return fields.salary * 5.0;
}

unsigned Player::getMatchesPlayed() const { return fields.matchesPlayed; }
unsigned Player::getGoalsScored() const { return fields.goalsScored; }

PlayerFields Player::getFields() const
{
    return fields;
}

void Player::setName(const myString& newName)
{
    this->name = newName;
}

void Player::setNumber(unsigned newNumber)
{
    this->fields.number = newNumber;
}

void Player::setPosition(Position newPosition)
{
    this->fields.position = newPosition;
}

void Player::setSalary(double newSalary)
{
    if (newSalary >= 0.0)
    {
        this->fields.salary = newSalary;
    }
}

void Player::setMatchesPlayed(unsigned matches)
{
    this->fields.matchesPlayed = matches;
}

void Player::setGoalsScored(unsigned goals)
{
    this->fields.goalsScored = goals;
}

void Player::updateSalary(unsigned teamTotalMatches)
{
    if (fields.matchesPlayed > (teamTotalMatches / 2))
    {
        fields.salary *= 1.20;
    }
    if (fields.matchesPlayed < 7) //The conditions for the salary update are not conclusive so I would acept that it is possible to get both more than 50% of the matches and less then 7 at the same time
    {
        fields.salary *= 0.90;
    }
    if (fields.goalsScored > 10)
    {
        fields.salary *= 1.20;
    }
    else if (fields.goalsScored > 5) // this is an else if because both will be triggered >5 and >10 if a player is played >10 and the salary will be increased twisce which is not right for the same category of conditions
    {
        fields.salary *= 1.10;
    }
    if (fields.goalsScored < 5 && fields.position == Position::Forward) //this is a different condition from the ones above that is why is is not else
    {
        fields.salary *= 0.85;
    }
}

bool Player::operator==(const Player& other)
{
    return this->name == other.name && this->fields.number == other.fields.number && this->fields.position == other.fields.position;
}

std::ostream& operator<<(std::ostream& os, const Player& obj)
{
    os << std::fixed << std::setprecision(2); // this has been taken from https://stackoverflow.com/questions/22515592/how-to-use-setprecision-in-c because numbers were crazy and not rounded
    os << obj.getName() << " " << obj.getNumber() << " " << obj.getPosition_str() << " " << "Goals: " << obj.getGoalsScored() << " " << "Matches: " << obj.getMatchesPlayed() << " " << "Salary: " << obj.getSalary() << " "
        << "Transfer Value: " << obj.getTransferValue();

    return os;
}