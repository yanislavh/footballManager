#include "Tournament.hpp"
#include <iostream>
#include "Menu.hpp"

Tournament::Tournament()
	: year(0), currentRound(1), isFinished(false) 
{
}

Tournament::Tournament(unsigned seasonYear)
	: year(seasonYear), currentRound(1), isFinished(false) 
{
}

bool Tournament::addTeam(Team* team)
{
	//checks if the pointer is nullptr, standart check
	if (team == nullptr) 
	{
		std::cerr << "Error: The team you are trying to add is not available.";
		return false;
	}
	//checks if the team is not already added
	if (teams.Contains(team)) 
	{
		std::cerr << "Error: The team you are trying to add is already added to the tournament.";
		return false;
	}

	//adds the team if the checks are good
	teams.Add(team);
	return true;
}

void Tournament::generateSchedule()
{
	matches.Clear();
	size_t n = teams.size();
	myVector<Team*> rotation = teams;

	for (unsigned r = 0; r < n - 1; ++r) //each team has to play against each other which means total matches should be n*(n-1)
	{
		for (size_t i = 0; i < n / 2; ++i) //because the instructions says that a team cannot play twice in a round and all teams should play
		{
			Team* home = rotation[i]; //setting the home team
			Team* away = rotation[n - 1 - i]; //setting the away team 

			matches.Add(Match(home, away, r + 1)); //adds the match to the vector
		}

		//turning logic, the teams have to be rearanged so that we do not generate the same matches again and again the team at index 0 stays at its plays all other are moved one step forward
		Team* secTeam = rotation[1]; //saving the second team
		for (size_t k = 1; k < n - 1; ++k) //loop starts at index 1 and moves the team at k+1 to k. stops at n-2 so that it does not go out of range
		{
			rotation[k] = rotation[k + 1];
		}
		rotation[n-1] = secTeam; //the saved second team goes at the last index
	}


	size_t firstHalfCount = matches.size(); //after the first for loop has created half of the matches(everyone agins everyone) now this loop will add the rest matches(each team as home and away) to the vector

	for (size_t i = 0; i < firstHalfCount; ++i)
	{
		Match leg1 = matches[i]; //gets the match

		//reverses home and away
		Team* newHome = leg1.getAwayTeam();
		Team* newAway = leg1.getHomeTeam();
		unsigned newRound = leg1.getRoundNumber() + (n - 1); //sets new round number

		matches.Add(Match(newHome, newAway, newRound)); //adding the new match to the vector
	}
}

bool Tournament::initializeSeason()
{
	//checks if the teams are even number larger than 4
	if (teams.size() < 4 || teams.size() % 2 != 0)
	{
		std::cerr << "Error: Even number of teams required (min 4).\n";
		return false;
	}

	generateSchedule(); //generates the schedule for the tournament
	currentRound = 1; //sets the round to 1
	isFinished = false; 
	std::cout << "Schedule generated for Season " << year << ".\n"; //shows a message
	return true;
}

bool Tournament::playRound()
{
	//checks if the tournament is finnished
	if (isFinished)
	{
		std::cout << "Season " << year << " is finished.\n";
		return false;
	}

	unsigned totalRounds = (teams.size() - 1) * 2; //calc of the number of rounds total
	//checks if the current round is more than the max number of rounds, stops the function nothing happens and the tournament is set as finnished
	if (currentRound > totalRounds)
	{
		isFinished = true;
		return false;
	}

	std::cout << menu::chm('=', 40) << "\n";
	std::cout << "\nSEASON " << year << " | ROUND " << currentRound << "\n";
	bool playedAny = false;

	//plays all the matches in the current round
	for (size_t i = 0; i < matches.size(); ++i)
	{
		if (matches[i].getRoundNumber() == currentRound)
		{
			playedAny = true;
			matches[i].playMatch(totalRounds);
		}
	}

	//checking if a round was played to increase the current round and check if the tournament is finnished
	if (playedAny)
	{
		++currentRound;
		if (currentRound > totalRounds) isFinished = true;
		return true;
	}

	return false;
}

void Tournament::playAllRounds()
{
	//until the tournament is finnished the rounds are played
	while (!isFinished)
	{
		if (!playRound()) break;
	}
	std::cout << "\nSeason " << year << " concluded.\n";
}

void Tournament::sortTeams(myVector<Team*>& list) const
{
	//sorting the teams by points and goals
	//for each item in the vector list, makes needed swaps with the rest elements with index > i
	for (size_t i = 0; i < list.size(); ++i)
	{
		//after the j for-loop the element at index i is with the least amount of points and goals
		for (size_t j = 0; j < (list.size() - 1) - i; ++j)
		{
			bool swapNeeded = false;
			//checks if element j+1 has more points than the one at index j
			if (list[j]->getCountPoints() < list[j + 1]->getCountPoints())
			{
				swapNeeded = true;
			}
			//if the points are equal checks if j+1 has more goals than j
			else if (list[j]->getCountPoints() == list[j + 1]->getCountPoints())
			{
				int gd1 = (int)list[j]->getTotalGoalsMade() - (int)list[j]->getGoalsReceived();
				int gd2 = (int)list[j + 1]->getTotalGoalsMade() - (int)list[j + 1]->getGoalsReceived();
				if (gd1 < gd2) swapNeeded = true;
			}

			//if a swap is needed a temp var saves the info for the team at index j 
			if (swapNeeded)
			{
				Team* temp = list[j];
				list[j] = list[j + 1];
				list[j + 1] = temp;
			}
		}
	}
}

void Tournament::displayStandings() const
{
	myVector<Team*> sorted = teams;
	sortTeams(sorted);

	std::cout << menu::chm('=', 40) << "\n";
	std::cout << "SEASON " << year << " STANDINGS\n";
	std::cout << "(Position) - (Name) - (Points) - (Wins) - (Losses) - (Equals) - (Goals)\n";

	//for loop printing the already sorted list following order: position in the lb, name, points, wins, losses, equals, tru amount of goals(goals done-goals received)
	for (size_t i = 0; i < sorted.size(); ++i)
	{
		Team* t = sorted[i];
		int gd = (int)t->getTotalGoalsMade() - (int)t->getGoalsReceived();
		std::cout << (i + 1) << ".  " << t->getName() << " - "
			<< t->getCountPoints() << " pts (W:" << t->getCountWins()
			<< " D:" << t->getCountEquals() << " L:" << t->getCountLosses()
			<< " GD:" << gd << ")\n";
	}
	std::cout<< menu::chm('=', 40) << "\n";
}

void Tournament::displayTopThree() const
{
	myVector<Team*> sorted = teams;
	sortTeams(sorted); //sorting the teams in ^ the vector

	std::cout << menu::chm('=', 40) << "\n";
	std::cout << "Top 3 (" << year << ") \n";
	for (size_t i = 0; i < 3 && i < sorted.size(); ++i)
	{
		std::cout << (i + 1) << ". " << sorted[i]->getName() << "\n";
	}
	std::cout << menu::chm('=', 40) << "\n";
}

void Tournament::displayTopScorers() const
{
	myVector<Player*> eligible; //vector for the method

	//foreach team adding getting the players who have played in more than 7 matches
	for (size_t i = 0; i < teams.size(); ++i)
	{
		const myVector<Player*>& p = teams[i]->getPlayers();
		for (size_t j = 0; j < p.size(); ++j)
		{
			if (p[j] != nullptr && p[j]->getMatchesPlayed() >= 7)
			{
				eligible.Add(p[j]);
			}
		}
	}

	//chech if there is at least one player who has playeed in a match
	if (eligible.size() == 0)
	{
		std::cout << "No players have played in 7 matches.\n";
		return;
	}

	//getting the max amount of goals a signle player has made
	unsigned maxGoals = 0;
	for (size_t i = 0; i < eligible.size(); ++i)
	{
		if (eligible[i]->getGoalsScored() > maxGoals) maxGoals = eligible[i]->getGoalsScored();
	}

	//if no player has made at leas one goal the function stops
	if (maxGoals == 0)
	{
		std::cout << "No player has made more than 0 goals.\n";
		return;
	}

	//getting the player with least amount of matches
	unsigned minMatches = UINT_MAX;
	for (size_t i = 0; i < eligible.size(); ++i)
	{
		if (eligible[i]->getGoalsScored() == maxGoals && eligible[i]->getMatchesPlayed() < minMatches)
		{
			minMatches = eligible[i]->getMatchesPlayed();
		}
	}

	std::cout << menu::chm('=', 40) << "\n";
	std::cout << "\nThe top scorer/s for this tournament: \n";
	//printing the 1 or more players(if they hav same results) with the max number of goals and least amount of matches
	for (size_t i = 0; i < eligible.size(); ++i)
	{
		if (eligible[i]->getGoalsScored() == maxGoals && eligible[i]->getMatchesPlayed() == minMatches)
		{
			std::cout << "- " << eligible[i]->getName() << " (" << minMatches << " matches)\n";
		}
	}
	std::cout << menu::chm('=', 40) << "\n";
}

unsigned Tournament::getYear() const { return year; }
unsigned Tournament::getCurrentRound() const { return currentRound; }
unsigned Tournament::getTotalRounds() const { return (teams.size() > 0) ? (teams.size() - 1) * 2 : 0; }
bool Tournament::getIsFinished() const { return isFinished; }

const myVector<Team*>& Tournament::getTeams() const { return teams; }
const myVector<Match>& Tournament::getMatches() const { return matches; }
myVector<Match>& Tournament::getMatches() { return matches; }
void Tournament::setCurrentRound(unsigned round) { currentRound = round; }
void Tournament::setIsFinished(bool finished) { isFinished = finished; }