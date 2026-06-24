#include "Match.hpp"
#include <iostream>

Match::Match() // follows the idea of default obj creation for vectors containig the obj
	: homeTeam(nullptr), awayTeam(nullptr), homeLineup(), awayLineup(),	homeGoals(0), awayGoals(0), roundNumber(0) 
{
}

Match::Match(Team* home, Team* away, unsigned round) //creating an actual obj 
	: homeTeam(home), awayTeam(away), homeLineup(home), awayLineup(away), homeGoals(0), awayGoals(0), roundNumber(round) 
{
}

bool Match::playMatch(unsigned totalRounds)
{
	//first check is a standart when working with pointers: to check for nullptr
	if (homeTeam == nullptr || awayTeam == nullptr)
	{
		std::cerr << "Error: Teams are not properly set for this match.\n";
		return false;
	}

	//second check is regarding the round number for the player addition to the lineup, the rule for players playing in less than 3 matches
	if (roundNumber > (totalRounds * 2 / 3))
	{
		std::cout << "\nChecking for players with less than 3 matches\n";

		const myVector<Player*>& homePlayers = homeTeam->getPlayers(); //creating a vector for easier use of the players
		std::cout << "Home Team (" << homeTeam->getName() << ") underplayed players:\n";
		//printing the players that have played less than 3 matches
		for (size_t i = 0; i < homePlayers.size(); ++i)
		{
			if (homePlayers[i] != nullptr && homePlayers[i]->getMatchesPlayed() < 3)
			{
				std::cout << "- " << homePlayers[i]->getName() << " (Matches: " << homePlayers[i]->getMatchesPlayed() << ")\n";
			}
		}

		const myVector<Player*>& awayPlayers = awayTeam->getPlayers(); // creating a vector for easier use of away players
		std::cout << "Away Team (" << awayTeam->getName() << ") underplayed players:\n";
		//for loop for printing the players that have played less than 3 matches
		for (size_t i = 0; i < awayPlayers.size(); ++i)
		{
			if (awayPlayers[i] != nullptr && awayPlayers[i]->getMatchesPlayed() < 3)
			{
				std::cout << "- " << awayPlayers[i]->getName() << " (Matches: " << awayPlayers[i]->getMatchesPlayed() << ")\n\n";
			}
		}
	}

	//bool var for last 3 rounds
	bool isLastThreeRounds = (roundNumber >= totalRounds - 2);

	//selectin players for home lineup
	std::cout << "\nSelect lineup for Home Team: " << homeTeam->getName() << "\n";
	bool ht = homeLineup.selectPlayers(isLastThreeRounds);

	//selecting players for the away lineup
	std::cout << "\nSelect lineup for Away Team: " << awayTeam->getName() << "\n";
	bool at = awayLineup.selectPlayers(isLastThreeRounds);

	//even tho the selectPlayers function checks validity at the end this also has to do it so it does not continue further
	if (!ht || !at)
	{
		std::cerr << "Error: Match cannot start because one or both lineups are invalid.\n";
		return false;
	}

	std::cout << "\nENTER MATCH RESULT (" << homeTeam->getName() << " vs " << awayTeam->getName() << ")\n\n";

	std::cout << "Enter goals for " << homeTeam->getName() << ": ";

	//input validation, user can only enter numbers
	while (!(std::cin >> homeGoals)) //if the stream "breaks"
	{
		std::cin.clear(); //clearing the flag
		std::cin.ignore(256, '\n'); //ignoring the last chars
		std::cout << "Invalid input. Enter a number for " << homeTeam->getName() << ": "; //asking again untill the stream is in valid state
	}

	std::cout << "Enter goals for " << awayTeam->getName() << ": ";
	//again input validation for the int same comments apply here
	while (!(std::cin >> awayGoals))
	{
		std::cin.clear();
		std::cin.ignore(256, '\n');
		std::cout << "Invalid input. Enter a number for " << awayTeam->getName() << ": ";
	}
	std::cin.ignore(256, '\n');

	unsigned totalGoals = homeGoals + awayGoals; //calculating the total goals for the goalscoarers vector
	if (totalGoals > 0)
	{
		size_t g = 0; //counter
		while (g < totalGoals)
		{
			std::cout << "Goal No" << (g + 1) << " - Enter team type (1 for Home, 2 for Away): ";
			int teamChoice;
			std::cin >> teamChoice;
			std::cin.ignore(); //ignoring leftover \n in the buffer

			if (teamChoice != 1 && teamChoice != 2)
			{
				std::cout << "Error: Invalid team choice! Enter 1 or 2.\n";
				continue;
			}

			std::cout << "Enter player name(-q if u wish to quit): ";
			char buffer[256];
			std::cin.getline(buffer, 256);
			myString scorerName(buffer);

			//quiting option returns false and the match is not valid
			if (scorerName == "-q" || scorerName == "quit")
			{
				std::cout << "Selection aborted by user.\n";
				return false;
			}

			Player* foundScorer = nullptr;
			const myVector<Player*>& activeLineup = (teamChoice == 1) ? homeLineup.getSelectedPlayers() : awayLineup.getSelectedPlayers(); 

			//for loop for searching the player
			for (size_t i = 0; i < activeLineup.size(); ++i)
			{
				if (activeLineup[i] != nullptr && activeLineup[i]->getName() == scorerName)
				{
					foundScorer = activeLineup[i];
					break;
				}
			}

			//check if the player is not found 
			if (foundScorer == nullptr)
			{
				std::cout << "Error: Player not found in the lineup for the team. Try again.\n";
				continue;
			}

			//if everything is ok with the checks player is added to the vector with the goalscorers
			goalScorers.Add(foundScorer);
			++g;
			std::cout << "Goal successfully recorded for " << foundScorer->getName() << ".\n\n";
		}
	}

	homeLineup.recordMatchPlayed();
	awayLineup.recordMatchPlayed();

	//now updating the players info
	unsigned countGoals = 0;
	for (size_t i = 0; i < goalScorers.size(); ++i)
	{
		if (goalScorers[i] != nullptr)
		{
			goalScorers[i]->setGoalsScored(goalScorers[i]->getGoalsScored() + 1); //for each goalscorer in the vector we add one to the goalsScored field
		}
	}

	//updating the statistics for the teams using the unified fx
	if (homeGoals > awayGoals) //win for home
	{
		homeTeam->updateStats(1, 3, homeGoals, awayGoals);
		awayTeam->updateStats(-1, 0, awayGoals, homeGoals);
	}
	else if (awayGoals > homeGoals) //win for away
	{
		homeTeam->updateStats(-1, 0, homeGoals, awayGoals);
		awayTeam->updateStats(1, 3, awayGoals, homeGoals);
	}
	else //equal (I could not remeber the word draw, that is why everywhere in the program it is equals)
	{
		homeTeam->updateStats(0, 1, homeGoals, awayGoals);
		awayTeam->updateStats(0, 1, awayGoals, homeGoals);
	}

	//printing the result of the match
	std::cout << "\nMATCH FINISHED: " << homeTeam->getName() << " " << homeGoals << " - " << awayGoals << " " << awayTeam->getName() << "\n\n";

	//if everything is ok the function returns true
	return true;
}


//home
Team* Match::getHomeTeam() const { return homeTeam; }

const Lineup& Match::getHomeLineup() const { return homeLineup; }

unsigned Match::getHomeGoals() const { return homeGoals; }

//away
Team* Match::getAwayTeam() const { return awayTeam; }

const Lineup& Match::getAwayLineup() const { return awayLineup; }

unsigned Match::getAwayGoals() const { return awayGoals; }

//general
unsigned Match::getRoundNumber() const { return roundNumber; }

const myVector<Player*>& Match::getGoalScorers() const { return goalScorers; }

Lineup& Match::getHomeLineupModifiable() { return homeLineup; }

Lineup& Match::getAwayLineupModifiable() { return awayLineup; }

void Match::setHistoricalResults(unsigned hG, unsigned aG, const myVector<Player*>& scorers) 
{
	this->homeGoals = hG;
	this->awayGoals = aG;
	this->goalScorers = scorers;
}
