#include "Lineup.hpp"
#include <iostream>
#include "Position.hpp"
#include "Team.hpp"
#include "myVector.hpp"
#include "Player.hpp"



unsigned Lineup::countPositionInLineup(Position pos) const
{
	unsigned count = 0;
	//for loop for getting the count of the players at a possition passsed as param pop
	for (size_t i = 0; i < selectedPlayers.size(); ++i)
	{
		if (selectedPlayers[i] != nullptr && selectedPlayers[i]->getPosition() == pos)
		{
			++count;
		}
	}
	return count;
}

Lineup::Lineup() : team(nullptr), selectedPlayers(11, false)
{
}

Lineup::Lineup(Team* team) : team(team), selectedPlayers(11, false)
{
}

bool Lineup::selectPlayers(bool lastThreeRounds)
{
	if (team == nullptr)
	{
		std::cerr << "Error: No team has been set for this lineup.\n";
		return false;
	}

	selectedPlayers.Clear();

	const myVector<Player*>& teamPlayers = team->getPlayers(); // getting the address for the players in the team

	// Here is the logic if there are players with less than 3 matches they will be automatically added to the linup
	if (lastThreeRounds)
	{
		std::cout << "\nThose are the last 3 rounds. The players that have not played 3 matches will be added if the criteria for possitions is valid ---\n";
		for (size_t i = 0; i < teamPlayers.size(); ++i)
		{
			Player* p = teamPlayers[i]; //getting the player at the current index
			if (p != nullptr && p->getMatchesPlayed() < 3) //check if the player has played less than 3 matches
			{
				Position pos = p->getPosition(); //getting the possition he plays at
				bool canInclude = false;

				//checking if the there is place in the lineup based on the possition of the player. Even tho there can be more that 2 of each except the gk, the requirements have to be filled in first before adding additional players 
				if (pos == Position::Goalkeeper && countPositionInLineup(Position::Goalkeeper) < 1) canInclude = true;
				else if (pos == Position::Defender && countPositionInLineup(Position::Defender) < 2) canInclude = true;
				else if (pos == Position::Midfielder && countPositionInLineup(Position::Midfielder) < 2) canInclude = true;
				else if (pos == Position::Winger && countPositionInLineup(Position::Winger) < 2) canInclude = true;
				else if (pos == Position::Forward && countPositionInLineup(Position::Forward) < 2) canInclude = true;

				if (canInclude && selectedPlayers.size() < 11) //adding the player
				{
					selectedPlayers.Add(p);
					std::cout << "Automatically added " << p->getName() << " (" << p->getPosition_str() << ") - matches played: " << p->getMatchesPlayed() << "\n";
				}
			}
		}
	}

	//Showing a list of the players that can be choosed for the lineup after adding the players that have less than 3 matches
	std::cout << "Players left in the team that can be added:\n";
	for (size_t i = 0; i < teamPlayers.size(); ++i)
	{
		if (teamPlayers[i] != nullptr && !selectedPlayers.Contains(teamPlayers[i])) //showing only the players that are not in the lineup yet
		{
			std::cout << "- " << teamPlayers[i]->getName()
				<< " [" << teamPlayers[i]->getPosition_str() << "]"
				<< " (Matches: " << teamPlayers[i]->getMatchesPlayed() << ")\n";
		}
	}

	std::cout << "\nPlease mind that the requirements for 2 of each possition have to be filled before adding additional players. If u wish to stop at any point please write -q or quit, but note that if the lineup is not valid, the players that you have added will be cleared from the lineup.";

	// Manually choose the remaining playesr
	std::cout << "\n--- Lineup: " << team->getName() << " ---\n";

	//while is working till the size equals 11 per instructions
	while (selectedPlayers.size() < 11)
	{
		std::cout << "Current count of players: " << selectedPlayers.size() << "/11\n";
		std::cout << "Please enter the name of the player: ";

		char buffer[256]; // Unfortunatelyt the custom class myString cannot be used to directly get from the console stream that is why a buffer has to be created, but it is an automatic variable and there is no concern about managing the memory
		std::cin.getline(buffer, 256); // using the getline function because the players' names contain spaces
		myString searchName(buffer); //copying the buffer to myString

		// if the user wishes to exit the loop for any reason for example forgotten player in the team or whatever, they can use the command quit ot -q to stop the loop the validity will be checked at the end of the function
		if (searchName == "-q" || searchName == "quit")
		{
			std::cout << "Selection aborted by user.\n";
			break; // Breaks out of the while loop immediately
		}

		Player* foundPlayer = nullptr; // that is the player that is to be check for meeting reqs and then added or rejected
		for (size_t i = 0; i < teamPlayers.size(); ++i) //checking and getting the player based on the name inputed
		{
			if (teamPlayers[i] != nullptr && teamPlayers[i]->getName() == searchName)
			{
				foundPlayer = teamPlayers[i];
				break;
			}
		}

		//check if the name entered is not found in the team and showing an error message if the pointer is nullptr(meaning no player with that name was found)
		if (foundPlayer == nullptr)
		{
			std::cout << "Error: A pleyer with the name inputed does not exist. Please try agfain\n";
			continue;
		}

		//check if the players is already added to the lineup
		if (selectedPlayers.Contains(foundPlayer))
		{
			std::cout << "Error: That player is already in the lineup. Please choose another one.\n";
			continue;
		}

		//Now a check is conducted to understand if adding the player leaves ebough space for the reqs to be fullfuiled
		Position pos = foundPlayer->getPosition();
		bool reqsExceeded = false;

		//Even if there are enough spaces the reqs have to be filled first before adding additional players 
		if (pos == Position::Goalkeeper && countPositionInLineup(Position::Goalkeeper) >= 1) reqsExceeded = true;
		else if (pos == Position::Defender && countPositionInLineup(Position::Defender) >= 2) reqsExceeded = true;
		else if (pos == Position::Midfielder && countPositionInLineup(Position::Midfielder) >= 2) reqsExceeded = true;
		else if (pos == Position::Winger && countPositionInLineup(Position::Winger) >= 2) reqsExceeded = true;
		else if (pos == Position::Forward && countPositionInLineup(Position::Forward) >= 2) reqsExceeded = true;

		//check if the requirements have been exceeded for certain possition, again the req count per possition needs to be filled first before any qadditional players are added
		if (reqsExceeded)
		{
			std::cout << "Error: The minimum reqs. for position '" << foundPlayer->getPosition_str() << "' is already full. Please chose a player on another possition\n";
			continue;
		}

		//if all checks are ok then the player is added
		selectedPlayers.Add(foundPlayer);
		std::cout << "Successfully added: " << foundPlayer->getName() << " [" << foundPlayer->getPosition_str() << "]\n\n";
	}

	std::cout << "Checking validity... ";
	if (isValidLineup()) {
		std::cout << "The Lineup is valid.\n";
		return true;
	}
	else {
		std::cout << "Error: The lineup does not meet the requirements\n";
		return false;
	}
}

bool Lineup::isValidLineup() const
{
	if (selectedPlayers.size() != 11) return false; // basick check for the number of players in the lineup

	//checks if all reqs count of players per possition are met
	if (countPositionInLineup(Position::Goalkeeper) != 1) return false;
	if (countPositionInLineup(Position::Defender) < 2) return false;
	if (countPositionInLineup(Position::Midfielder) < 2) return false;
	if (countPositionInLineup(Position::Winger) < 2) return false;
	if (countPositionInLineup(Position::Forward) < 2) return false;

	return true;
}

void Lineup::recordMatchPlayed()
{
	//check for valid lineup
	if (!isValidLineup())
	{
		std::cerr << "Error: This match cannod be recorded because there is an issue with thge lineup\n";
		return;
	}

	// adds to the filed matchesPlayed 1, for each player of the lineup
	for (size_t i = 0; i < selectedPlayers.size(); ++i)
	{
		if (selectedPlayers[i] != nullptr)
		{
			unsigned currentMatches = selectedPlayers[i]->getMatchesPlayed();
			selectedPlayers[i]->setMatchesPlayed(currentMatches + 1);
		}
	}
}

Team* Lineup::getTeam() const { return team; }

const myVector<Player*>& Lineup::getSelectedPlayers() const { return selectedPlayers; }

void Lineup::forceAddPlayer(Player* p) { selectedPlayers.Add(p); }

void Lineup::setTeam(Team* t) { team = t; }

