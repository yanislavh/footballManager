#pragma once
#include "Team.hpp"
#include "myVector.hpp"
#include "Player.hpp"

//The idea behind that class is: The teams will have a lineup that will play in the specific match. The teams can have different lineups for the different seans or tournaments or even if a player gtes injured
//and anuther one needs to step in. How the hierarchy is working is Tournament owns memory for matches. Every match has a distinct lineup chosen for it after the creation of the match obj, which means that Match
// obj are holding the ownership for the lineups.
//No copy ctor, copy=, move ctor or move= are needed in this class, because for the collection it is used the custom class myVector that manages their own lifespan

class Lineup
{
private:
	Team* team; //containing a reference (not with c++code meaning) for the team that this lineup belongs to.
	myVector<Player*> selectedPlayers; // the actual players that will be in the lineup for the matches.

	unsigned countPositionInLineup(Position pos) const; //this is a helper function that will give the number of players per (passed as param) posiition

public:
	Lineup(); ///default ctor that will be used for the global vector in the Registry that will make default placeholder objs
	Lineup(Team* team); // param ctor receives a poiner to a team

	bool selectPlayers(bool lastThreeRounds); //this method is used to chose lineups for the matches. The passed param is used if the tournament is in the last three rounds if there are players that have not played 3 matches to have priority in being added to the lineup for the match
	bool isValidLineup() const; // checking the validity of the lineup if it meets the reqs: 1gk, 2* alt least for rest pos max is 11 players
	void recordMatchPlayed(); //this function updates the stat for played matches for the players

	//Getter fxs
	Team* getTeam() const; //returns the team as a pointer
	const myVector<Player*>& getSelectedPlayers() const; //returns a reference to the vector of plaing players in the lineup

	//No conventional setter fxs are expected in this class. the setter for the selected players is selectPlayers() and it is not expected a lineup to change the team that it represents

	//force fxs for loading from file
	void forceAddPlayer(Player* p);
	void setTeam(Team* t);
};
