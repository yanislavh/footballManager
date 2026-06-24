#include "Team.hpp"
#include <iostream>
#include "Menu.hpp"

unsigned Team::countPlayersByPosition(Position pos) const
{
    unsigned count = 0;
    size_t currentPlayersCount = players.size(); // num of plaeyrs currently in the team

    for (size_t i = 0; i < currentPlayersCount; ++i)
    {
        if (players[i] != nullptr && players[i]->getPosition() == pos)
        {
            ++count;
        }
    }

    return count;
}

double Team::calculateTotalSalaries() const
{
    double total = 0.0;
    for (size_t i = 0; i < players.size(); ++i)
    {
        if (players[i] != nullptr)
        {
            total += players[i]->getSalary();
        }
    }
    return total;
}

Team::Team()
    : name(""), coachName(""), stadiumName(""),
    players(MAX_PLAYERS, false), //using the constant for max players instruction, and making it non-resizable because there should not be more than 20 players in a team
    fields{ DEFAULT_BUDGET, 0, 0, 0, 0, 0, 0 }
{
}

Team::Team(const myString& name, const myString& coachName, const myString& stadiumName, double initialBudget)
    : name(name), coachName(coachName), stadiumName(stadiumName),
    players(MAX_PLAYERS, false), //using the constant for max players instruction, and making it non-resizable because there should not be more than 20 players in a team
    fields{ (initialBudget >= 0.0 ? initialBudget : DEFAULT_BUDGET), 0, 0, 0, 0, 0, 0 }
{
}

Team::~Team()
{
    //Does nothing the ownership of the player obj memory is in TournamentRegistry
}

bool Team::canBuyPlayer(const Player* player) const //returns wether a pleyer can be bought reason is not provided
{
    if (player == nullptr) return false;

    // Check if the budget can cover the player
    double availableFunds = this->fields.budget - calculateTotalSalaries();
    if (availableFunds < (player->getTransferValue() + player->getSalary()))
    {
        std::cerr << "Error: Not enough funds to cover transfer and salary.\n";
        return false;
    }

    //check if team capacity is filled
    if (players.size() >= MAX_PLAYERS)
    {
        std::cerr << "Error: The team has maximum amount of players already (" << MAX_PLAYERS << ").\n";
        return false;
    }

    //check for goalkeeper reqs
    if (player->getPosition() == Position::Goalkeeper && countPlayersByPosition(Position::Goalkeeper) >= MAX_GOALKEEPERS)
    {
        std::cerr << "Error: The team already has the maximum number of Goalkeepers.\n";
        return false;
    }

    //Check if the req for the current team type are met
    if (!canFitPosition(player))
    {
        std::cerr << "Error: This player does not meet the requirements for team type\n";
        return false;
    }

    //Check for dup players in the team
    for (size_t i = 0; i < players.size(); ++i)
    {
        if (players[i] != nullptr)
        {
            if (players[i]->getName() == player->getName() || players[i]->getNumber() == player->getNumber())
            {
                std::cerr << "Error: Player name or number already exists on this team.\n";
                return false;
            }
        }
    }

    return true;
}

bool Team::addPlayer(Player* player)
{
    if (!canBuyPlayer(player))
    {
        return false;
    }

    //Removing only the transfer value. The salaries are manipulated with the calculateTotalSalaries()
    this->fields.budget -= player->getTransferValue();
    players.Add(player);
    return true;
}

void Team::releasePlayer(const Player* player)
{
    if (player == nullptr) return;

    Player* p = const_cast<Player*>(player);

    if (!players.Contains(p)) return;

    // temp removal of player to check validity without them
    players.Remove(p);

    // check for validity
    if (!isValidTeam())
    {
        std::cerr << "Release Denied: Releasing this player breaks the requirements. Please add a replacement to the team before removing that player.\n";
        players.Add(p); // revirsing the action
        return;
    }
}

Player* Team::sellPlayer(const Player* player)
{
    if (player == nullptr) return nullptr;

    // remove method in myvector accepts const reference and the ver shoulb be casted so that is does not interfere with memory management
    Player* transferPlayer = const_cast<Player*>(player);

    // check if the player is in the team 
    if (!players.Contains(transferPlayer))
    {
        std::cerr << "Transaction Denied: That player is not part of the team.\n";
        return nullptr;
    }

    // temp removing
    players.Remove(transferPlayer);

    if (!isValidTeam())
    {
        std::cerr << "Transaction Denied: Selling this player breaks the team's requirements.\n";
        players.Add(transferPlayer); //reversing the remove if the team losses validity
        return nullptr;
    }

    this->fields.budget += transferPlayer->getTransferValue();
    return transferPlayer;
}

void Team::startNewSeason() //resetting the stats
{
    fields.wins = 0;
    fields.losses = 0;
    fields.equals = 0;
    fields.points = 0;
    fields.totalGoalsScored = 0;
    fields.goalsReceived = 0;
}

void Team::updateStats(int addWLE, unsigned nPoints, unsigned nGoalsMade, unsigned nGoalsReceived)
{
    if (addWLE == 1) {
        ++fields.wins;
    }
    else if (addWLE == -1) {
        ++fields.losses;
    }
    else {
        ++fields.equals;
    }

    this->fields.points += nPoints;
    this->fields.totalGoalsScored += nGoalsMade;
    this->fields.goalsReceived += nGoalsReceived;
}

//Update fxs
void Team::updateCountWins(unsigned wins) { fields.wins += wins; }
void Team::updateCountLosses(unsigned losses) { fields.losses += losses; }
void Team::updateCountEquals(unsigned equals) { fields.equals += equals; }
void Team::updateCountPoints(unsigned points) { fields.points += points; }
void Team::updateTotalGoalsMade(unsigned goalsMade) { fields.totalGoalsScored += goalsMade; }
void Team::updateGoalsReceived(unsigned goalsRecv) { fields.goalsReceived += goalsRecv; }

void Team::setFields(const TeamFields& f)
{
    fields = f;
}

//Setter fxs
void Team::setName(const myString& newName) { name = newName; }
void Team::setCoachName(const myString& newCoachName) { coachName = newCoachName; }
void Team::setStadiumName(const myString& newStadiumName) { stadiumName = newStadiumName; }

//Budget adjustment
void Team::adjustBudget(double newBudget) { fields.budget = (newBudget >= 0.0) ? newBudget : 0.0; }

//Getter fxs
myString Team::getName() const { return name; }
myString Team::getCoachName() const { return coachName; }
myString Team::getStadiumName() const { return stadiumName; }
const myVector<Player*>& Team::getPlayers() const { return players; }

double Team::getBudget() const { return fields.budget; }
unsigned Team::getCountWins() const { return fields.wins; }
unsigned Team::getCountLosses() const { return fields.losses; }
unsigned Team::getCountEquals() const { return fields.equals; }
unsigned Team::getCountPoints() const { return fields.points; }
unsigned Team::getTotalGoalsMade() const { return fields.totalGoalsScored; }
unsigned Team::getGoalsReceived() const { return fields.goalsReceived; }

TeamFields Team::getFields() const { return fields; }

std::ostream& operator<<(std::ostream& os, const Team& team)
{
    os <<  menu::chm('=', 40) << "\n"
        << "TEAM: " << team.getName() << " (" << team.getTeamType() << ")\n"
        << " Coach:   " << team.getCoachName() << "\n"
        << " Stadium: " << team.getStadiumName() << "\n"
        << " Budget:  $" << team.getBudget() << "\n"
        << " Stats:   " << team.getCountWins() << "W - "
        << team.getCountEquals() << "D - "
        << team.getCountLosses() << "L | "
        << team.getCountPoints() << " Pts\n"
        << " Goals:   " << team.getTotalGoalsMade() << " For / "
        << team.getGoalsReceived() << " Against\n"
        << menu::chm('-', 40) << "\n"
        << " Number of Players (" << team.getPlayers().size() << "/" << Team::MAX_PLAYERS << "):\n";

    const myVector<Player*>& players = team.getPlayers();

    for (size_t i = 0; i < players.size(); ++i)
    {
        if (players[i] != nullptr)
        {
            os << "  " << (i + 1) << ". " << *(players[i]) << "\n\n";
        }
    }
    return os;
}