#pragma once
#include "Team.hpp"
#include "Match.hpp"
#include "myVector.hpp"

//This is the tournament class. It manages all matches, sreates a program, deals with seasons and prints statistics. This class has the ownership for the memory of the matches. The whole structure to here is
//the following Lineup -> Match -> Tournament. Teams and players are whole different entities, that will be held independantly. The ownership for the memory of this class will be in the TournamentRegistry.
//Note: Per the instructions for the project this class needs to have methods that load/write from/to file. I am making a little tweak in the instructions. In order to be able to save the info more efficiently
//that logic will be moved entirely to the TournamentRegistry following Single-Responsibility idea of the object-oriented programming.

class Tournament
{
private:
	unsigned year; //represents the year of the tournament
	myVector<Team*> teams; //vector of pointers to the teams that will be playing in the tournament (not owning the memory)
	myVector<Match> matches; //vector holding matches that will be played in the tournament as objects (owning the memory)
	unsigned currentRound; //represents the number of the current round
	bool isFinished; //represents wether the tournament is finnished or not

	void generateSchedule(); //this function is generating the schedule for the tournament 
	void sortTeams(myVector<Team*>& list) const; //sorting function by number of points and goals

public:
	Tournament(); //default ctor for placeholder objs
	Tournament(unsigned seasonYear); //ctor for the creation of an actual tournament

	bool addTeam(Team* team); //adding a team to the tournament
	bool initializeSeason(); //the function checks for the reqs for number of teams and then generates the schedule

	bool playRound(); //simulates the playing of one round
	void playAllRounds(); //uses the function playRound() to play all rounds

	void displayStandings() const; //shows leaderboard of the all teams after sorting them and shows info about wins/equals/losses and scored goals
	void displayTopThree() const; //shows first second and third place
	void displayTopScorers() const; //shows info about the top scorers

	//getter fxs
	unsigned getYear() const;
	unsigned getCurrentRound() const;
	unsigned getTotalRounds() const;
	bool getIsFinished() const;

	const myVector<Team*>& getTeams() const; //returns a reference to the vector containig pointers to the teams
	const myVector<Match>& getMatches() const; //returns ref to the vector containg the matches, changes are not possible
	myVector<Match>& getMatches(); //returns ref to the vector containing matches, changes are possible

	//Setter fxs
	void setCurrentRound(unsigned round);
	void setIsFinished(bool finished);
};