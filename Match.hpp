#pragma once
#include "Team.hpp"
#include "Lineup.hpp"
#include "myVector.hpp"
#include "Player.hpp"

//The class match represents the meeting of two teams with 2 lineups and has fields for goals pointers to the teams and the lineups, the number of the round and the players that have scored goals.
//As a obj of the class match cannot live independently, meaning every match will be a part of a tournament, the Tournament obj will hold ownership of the memory for the matches. Which means that
//there will not be a generalised global vector that will hold information for all the matches, responsible for that will be every single tournament. matches cannot be removed from the tournament.

class Match
{
private:
	//fields with info for tehe home team
	Team* homeTeam; //poitner to a obj of class Team, that represents the home team
	Lineup homeLineup; //obj of the Lineup class that represents the lineup. It is a normal value var, and not pointer or ref because the match holds ownership for the lineups
	unsigned homeGoals; // the goals scored for the home team

	//fields that hold the away team's info
	Team* awayTeam; //poitner to a obj of class Team, that represents the away team
	Lineup awayLineup; //obj of the Lineup class that represents the lineup. It is a normal value var, and not pointer or ref because the match holds ownership for the lineups
	unsigned awayGoals; // the goals scored for the away team

	unsigned roundNumber; //This is the number of the round 
	myVector<Player*> goalScorers; //The vector holds pointers to the players that have scored a goal during the match

public:
	Match(); //default ctor
	Match(Team* home, Team* away, unsigned round); // The idea behind the match is that for every match a lineup is chosen for every team in the playMatch fx so the ctor receives pointer to the homeTeam and the way team

	bool playMatch(unsigned totalRounds); //Play match follows the following idea: 1. lineups for home and away teams are chosen. 2. if the round is more than 2/3 of all the rounds the rule for the minimum 3 matches per player applies. 3. The result of the match is entered in the console.(goals) 4. Results are updated in the teams' and players' stats 

	//Getter fxs 
		//home
	Team* getHomeTeam() const; //returns pointer for the home team
	const Lineup& getHomeLineup() const; //returns lineup ref for home team
	unsigned getHomeGoals() const; //returns count of goals for the home team as unsigned int

		//away
	Team* getAwayTeam() const; //returns poinetr for the away team
	const Lineup& getAwayLineup() const; //returns lineup for the away team
	unsigned getAwayGoals() const; //returns count of goals for the away team as unsigned int

		//general
	unsigned getRoundNumber() const; //returns the number of the round
	const myVector<Player*>& getGoalScorers() const; //returns a vector containing pointers to the players who have scored a goal.

	//force fxs for saving/loading from file 
	Lineup& getHomeLineupModifiable(); 
	Lineup& getAwayLineupModifiable();

	void setHistoricalResults(unsigned hG, unsigned aG, const myVector<Player*>& scorers);
};