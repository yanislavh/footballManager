#pragma once
#include "myString.hpp"
#include "Position.hpp"
#include "Stats.hpp"

// Class Player is used to describe a single entity of a player with name, number, position, salary, transfer value, number of matches played and number of goals scored
// The instructions do not expicitly say what should happen with the released from the Teams Players, but for example if a player has played in few matches and then is released, their info should be saved
// somewhere so that when the program is reloaded the past tournaments need to know the player, if the player is deleted and not stored that will be imposible. That is why players will be saved in a global
// vector in the tournament registry. Also the players are saved as pointers everywhere in the program for the sake of data syncronisation through out the entire program. F.e. when a player scores a goal
// everywhere in the program that field will be up to date
// Note: There is a flaw in the instructions. Based on them only the salary is being increased for good results which can leave the transfer value very low, which is not a correct logic. A little change to the instructions, the transfer value will be 5 times their salary swhich I understood is the standard
//Everywhere the field is used it has been commented, because the thought came way later on.

class Player
{
	myString name; 
	PlayerFields fields; //this contains all the required fields: number, possition, salary, matches played and goals scored

	//Note: Logic about the players has been changed when the TournamentRegistry is done to save lines of code for the saving and reading from files. The fileds will now live inside a struct above
	//unsigned number; //The number of the player must be unique
	//Position position;
	//double salary;
	////double transferValue;
	//unsigned matchesPlayed;
	//unsigned goalsScored;

public:
	Player(); //default ctor this will create a "default" or maybe dummy object

	Player(const myString& name, unsigned number, Position position, double salary, /*double transferV, */ unsigned matchesPlayed, unsigned goalsScored); //Full param ctor receiving all fields

	//Getter methods
	myString getName() const;
	unsigned getNumber() const;
	Position getPosition() const;
	myString getPosition_str() const; //returns a strign 
	double getSalary() const;
	double getTransferValue() const;
	unsigned getMatchesPlayed() const;
	unsigned getGoalsScored() const;

	PlayerFields getFields() const;

	//Setter fxs
	void setName(const myString& newName);
	void setNumber(unsigned newNumber); //A team should not contain two players with the same number. So a number setter is needed to chainge the number of the player
	void setPosition(Position newPosition); 
	void setSalary(double newSalary);
	//void setTransferValue(double newValue);
	void setMatchesPlayed(unsigned matches);
	void setGoalsScored(unsigned goals);

	void updateSalary(unsigned teamTotalMatches); //Function to update the salary based on the conditions 

	bool operator==(const Player& other);

	//No need for instream predefinition because the inputed info should be checked whenever a new player is created so this is handeled in the menu 
	friend std::ostream& operator<<(std::ostream& os, const Player& obj); //Predefinition of outstream so that I can print the player to the stream
};
