#pragma once
#include "myString.hpp"
#include "myVector.hpp"
#include "Player.hpp"
#include "Stats.hpp"

//This is an abstract class that is giving the base fields and logic for the 3 inheriting classes BalancedTeam, DefensiveTeam, AttackingTeam
//Based on the instructions, the matches have the teams inside them, but there can be Teams that do not play matches, so those teams will be deleted, and there is possibility for a memory leak,
//that is why the Tournament Registry will have vector that will hold all the Teams saved, exported to file and then imported when the program reopens. This is also done for the sake of data syncronisation
//so that when a win/lose/equal result is done or goals are made/received everywhere in the program that field will be up to date, and the info is consistant and valid everywhere

class Team
{
	myString name; // Name of the team 
	myString coachName;
	myString stadiumName;
	myVector<Player*> players; // this will hold pointers to the players from the global vector in Registry

    TeamFields fields; //contains budget, wins, losses, equals, points, totalGoalsMade, goalsReceived

    //Note: The logic behind how the fields are saved in the class has changed when the TournamentRegistry was being written. The primitive fields of the class will live inside a struct for more structured and optimised
    // reading and writing to a file
	//double budget; //Because the instructions for the budget field are not clear enough the budget will have the following logic: It will be set during creation of the obj with predefined amount of money in a constant var DEFAULT_BUDGET and then after buying player it will be decreased with the transfer value 

 //   // Statistics
	//unsigned countWins;
	//unsigned countLosses;
	//unsigned countEquals;
	//unsigned countPoints;
	//unsigned totalGoalsMade;
	//unsigned goalsReceived;

protected: //child classes need access to those fxs to operate

    unsigned countPlayersByPosition(Position pos) const; //returns the count of the players that are set to be at a specific position

    double calculateTotalSalaries() const; //In order to be able to calculate the posibility for buying a new player the total amount of salaries should be calcualted and taken out of the budget

public:

    static const unsigned MAX_PLAYERS = 20; //this will be setting the limit/capacity for the vector 
    static const unsigned MAX_GOALKEEPERS = 2; //requirement for 2 goalkeepers as per the  instructions
    static constexpr double DEFAULT_BUDGET = 20000000; //default budget for teams

	Team(); //default ctor for creating a collection of teams, used in the Registry
	Team(const myString& name, const myString& coachName, const myString& stadiumName, double budget = DEFAULT_BUDGET);

    //copy ctor and op= are forbidden because the that wil create 2 pointers looking at the same memory from the global vector in TournamentRegistry and will make double free when deleting
    Team(const Team& other) = delete;
    Team& operator=(const Team& other) = delete;

    virtual ~Team(); //virtual ~tor is requirement for an abstract class. 

    virtual bool canFitPosition(const Player* player) const = 0; //virtual function that is overriden in the inheritance classes, that returns a bool wether a player can be added based on the conditions for each type of team
    virtual myString getTeamType() const = 0; //Returns the type of the team: Attacking, Balances, Defensive
    virtual bool isValidTeam() const = 0; //checks if the containing players are meeting the quota for the team type

    bool canBuyPlayer(const Player* player) const; //Returns t/f weather certain player can be bought/added to the team

    bool addPlayer(Player* player); // Returns true if the op is successful
    void releasePlayer(const Player* player); //Pleayer is leaving for a medical reason or retirement. The memory will not be relesed just the Player removed from the team.
    Player* sellPlayer(const Player* player); //removes the player from the Team but does not delete it. This will not release the memory for the players as well because the players live in the general vector in Registry

    void startNewSeason(); //Nullifies all the count fields

    // Setter fxs
    void setName(const myString& newName);
    void setCoachName(const myString& newCoachName);
    void setStadiumName(const myString& newStadiumName);

    void adjustBudget(double newBudget); // if a new player enters the team the budget should be adjusted to cover the salary of the player 

    void updateStats(int addWLE, unsigned nPoints, unsigned nGoalsMade, unsigned nGoalsReceived); //this function will be used to update all the stats when a match is played. The addWLE var is used as a general determing var, because the outcome of a match can be either win(1), lose(-1), or equal(0) res.
    void updateCountWins(unsigned wins);
    void updateCountLosses(unsigned losses);
    void updateCountEquals(unsigned equals);
    void updateCountPoints(unsigned points);
    void updateTotalGoalsMade(unsigned goalsMade);
    void updateGoalsReceived(unsigned goalsReceived);
    void setFields(const TeamFields& f);

    // Getter fxs
    myString getName() const;
    myString getCoachName() const;
    myString getStadiumName() const;
    const myVector<Player*>& getPlayers() const;
    double getBudget() const;
    unsigned getCountWins() const;
    unsigned getCountLosses() const;
    unsigned getCountEquals() const;
    unsigned getCountPoints() const;
    unsigned getTotalGoalsMade() const;
    unsigned getGoalsReceived() const;

    TeamFields getFields() const;
    

    friend std::ostream& operator<<(std::ostream& os, const Team& team);
};