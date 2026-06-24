#include "Menu.hpp"
#include <iostream>
#include "AttackingTeam.hpp"
#include "BalancedTeam.hpp"
#include "DefensiveTeam.hpp"
#include "Position.hpp"

myString menu::chm(char c, unsigned count)
{
	//check if count is 0
	if (count == 0) return myString("");

	//if the count is more than 255 setting it to 255 leaving 1 space for the terminating 0
	if (count > 255) count = 255;

	char buffer[256];
	for (unsigned i = 0; i < count; ++i)
	{
		buffer[i] = c;
	}
	//terminating 0 should be added manually
	buffer[count] = '\0';

	return myString(buffer);
}

void menu::mainMenu(TournamentRegistry& reg)
{
    while (true)
    {
        drawHeader("FOOTBALL TOURNAMENT MANAGER 2026");
        std::cout << " 1. Club & Team Management\n";
        std::cout << " 2. Player Database & Transfer Market\n";
        std::cout << " 3. Season Simulation & Match Hub\n";
        std::cout << " 4. Database I/O (Save / Load)\n";
        std::cout << " 0. Exit Application\n";
        std::cout << chm('-', 50) << "\n";

        int choice = getInt("Select option: ");

        switch (choice)
        {
        case 1: teamSub(reg); break;
        case 2: playerSub(reg); break;
        case 3: seasonSub(reg); break;
        case 4: databaseSub(reg); break;
        case 0:
        {
            promptSaveAndExit(reg);
            std::cout << "\n- Goodbye xD -\n";
            return;
        }
            
        default:
            std::cout << "Please choose a correct option\n";
        }
    }
}

int menu::getInt(const char* prompt)
{
    int result;
    while (true)
    {
        try
        {
            std::cout << prompt;
            std::cin >> result;

            if (std::cin.fail()) //if the streams fails to fill int with what has been written throwing exception
            {
                throw "Bad input";
            }

            std::cin.ignore(1000, '\n'); // ignoring new line
            return result;
        }
        catch (...)
        {
            std::cout << " Please enter a whole number\n";
            std::cin.clear();
            std::cin.ignore(1000, '\n'); // ignoring trash data in the stream
        }
    }
}

double menu::getDouble(const char* prompt)
{
    double result;
    while (true)
    {
        try
        {
            std::cout << prompt;
            std::cin >> result;

            if (std::cin.fail()) throw "Bad input";

            std::cin.ignore(1000, '\n');
            return result;
        }
        catch (...)
        {
            std::cout << " Please enter decimal number\n";
            std::cin.clear();
            std::cin.ignore(1000, '\n'); //ignoring trash input in the stream
        }
    }
}

myString menu::getString(const char* prompt)
{
    std::cout << prompt;
    char buffer[256];
    std::cin.getline(buffer, 256);
    return myString(buffer);
}

void menu::drawHeader(const char* title)
{
    std::cout << "\n" << chm('=', 50) << "\n";
    std::cout << "   " << title << "\n";
    std::cout << chm('=', 50) << "\n";
}

void menu::pauseConsole()
{
    std::cout << "\nPress [ENTER] to continue...";
    std::cin.getline(new char[2], 2); // reading anything
}

void menu::teamSub(TournamentRegistry& reg)
{
    while (true)
    {
        drawHeader("CLUB & TEAM MANAGEMENT");
        std::cout << " 1. View all Registered Clubs\n";
        std::cout << " 2. Inspect specific Club players\n";
        std::cout << " 3. Create a new Club\n";
        std::cout << " 0. Return to Main\n";
        std::cout << chm('-', 50) << "\n";

        int choice = getInt(" Select option: ");

        if (choice == 0) return;
        else if (choice == 1)
        {
            const myVector<Team*>& teams = reg.getAllTeams();
            drawHeader("REGISTERED CLUBS");
            if (teams.size() == 0) std::cout << "Error: No clubs found.\n";

            for (size_t i = 0; i < teams.size(); ++i)
            {
                std::cout << " " << (i + 1) << ". " << teams[i]->getName()
                    << " [" << teams[i]->getTeamType() << "] - Budget: $" << teams[i]->getBudget() << "\n";
            }
            pauseConsole();
        }
        else if (choice == 2)
        {
            myString search = getString(" Enter exact Club name: ");
            bool found = false;
            const myVector<Team*>& teams = reg.getAllTeams();

            for (size_t i = 0; i < teams.size(); ++i)
            {
                if (teams[i]->getName() == search)
                {
                    std::cout << *(teams[i]);
                    found = true;
                    break;
                }
            }
            if (!found) std::cout << " Error: Club '" << search << "' does not exist.\n";
            pauseConsole();
        }
        else if (choice == 3)
        {
            createTeamPrompt(reg);
        }
    }
}

void menu::playerSub(TournamentRegistry& reg)
{
    while (true)
    {
        drawHeader("PLAYER & TRANSFER MENU");
        std::cout << " 1. View all Players\n";
        std::cout << " 2. Create a player\n";
        std::cout << " 3. Transfer player (Sign to Club)\n";
        std::cout << " 0. Return to Main\n";
        std::cout << chm('-', 50) << "\n";

        int choice = getInt(" Select option: ");

        if (choice == 0) return;
        else if (choice == 1)
        {
            const myVector<Player*>& players = reg.getAllPlayers();
            drawHeader("ALL PLAYERS");
            if (players.size() == 0) std::cout << "  No players exist.\n";

            for (size_t i = 0; i < players.size(); ++i)
            {
                std::cout << " #" << players[i]->getNumber() << " " << *(players[i]) << "\n";
            }
            pauseConsole();
        }
        else if (choice == 2) createPlayerPrompt(reg);
        else if (choice == 3) signPlayerPrompt(reg);
    }
}

void menu::seasonSub(TournamentRegistry& reg)
{
    while (true)
    {
        drawHeader("SEASON HUB");
        std::cout << " 1. Start New Season\n";
        std::cout << " 2. Play Next Round\n";
        std::cout << " 3. Simulate Remainder\n";
        std::cout << " 4. View Standings\n";
        std::cout << " 5. View Top Scorers\n";
        std::cout << " 6. View Hall of Fame\n";
        std::cout << " 0. Return\n";;

        int choice = getInt(" Select option: ");
        if (choice == 0) return;

        // check if the last tournament is finished and set it as current if it is not
        const myVector<Tournament*>& history = reg.getAllTournaments();
        Tournament* activeTour = (history.size() > 0 && !history[history.size() - 1]->getIsFinished()) ? history[history.size() - 1] : nullptr;

        if (choice == 1)
        {
            if (activeTour) std::cout << " Error: A season is already playing!\n";
            else if (!reg.startNewSeason()) std::cout << " Error: Team count incorrect.\n";
        }
        else if (choice >= 2 && choice <= 5)
        {
            if (!activeTour)
            {
                std::cout << " Error: No active season.\n";
            }
            else
            {
                if (choice == 2) activeTour->playRound();
                else if (choice == 3) activeTour->playAllRounds();
                else if (choice == 4) activeTour->displayStandings();
                else if (choice == 5) activeTour->displayTopScorers();
            }
        }
        else if (choice == 6)
        {
            reg.displayTournamentsHistory();
        }
    }
}

void menu::databaseSub(TournamentRegistry& reg)
{
    while (true)
    {
        drawHeader("DATABASE MENU");
        std::cout << " 1. Save to file\n";
        std::cout << " 2. Load from file\n";
        std::cout << " 0. Return to Main\n";
        std::cout << chm('-', 50) << "\n";

        int choice = getInt(" Select option: ");

        if (choice == 0) return;
        else if (choice == 1)
        {
            myString file = getString(" Output filename: ");
            if (reg.saveToFile(file)) std::cout << " added: Registry successfully saved.\n";
            else std::cout << " Error: Failed to save.\n";
            pauseConsole();
        }
        else if (choice == 2)
        {
            myString file = getString(" Load filename: ");
            if (reg.loadFromFile(file)) std::cout << " added: Data added from file.\n";
            else std::cout << " Error: File error\n";
            pauseConsole();
        }
    }
}

void menu::createTeamPrompt(TournamentRegistry& reg)
{
    drawHeader("CREATE A NEW TEAM");
    myString name = getString(" Enter Team's Name: ");
    myString coach = getString(" Enter Coach's Name: ");
    myString stadium = getString(" Enter Stadium's Name: ");

    std::cout << "\n Select Team Type:\n"
        << " 1. Attacking (Req: 2 GK, min 8 FW)\n"
        << " 2. Balanced  (Req: 2 GK, 4 of rest)\n"
        << " 3. Defensive (Req: 2 GK, min 6 DEF, min 6 MID)\n";

    int type = 0;
    while (type < 1 || type > 3) type = getInt(" Type (1-3): ");

    double budget = getDouble(" Starting Budget ($): ");

    Team* newTeam = nullptr;
    if (type == 1) newTeam = new AttackingTeam(name, coach, stadium, budget);
    else if (type == 2) newTeam = new BalancedTeam(name, coach, stadium, budget);
    else newTeam = new DefensiveTeam(name, coach, stadium, budget);

    reg.addMasterTeam(newTeam);
    std::cout << "\n added: Club '" << name << "' is successfully added.\n";
    pauseConsole();
}

void menu::createPlayerPrompt(TournamentRegistry& reg)
{
    drawHeader("CREATE NEW PLAYER");
    myString name = getString(" Player Full Name: ");
    int kit = getInt(" Number: ");

    std::cout << " Positions: [1]Goalkeeper [2]Defender [3]Midfielder [4]Winger [5]Forward\n";
    int posChoice = 0;
    while (posChoice < 1 || posChoice > 5) posChoice = getInt(" Position (1-5): ");

    Position p = Position::UNKNOWN;
    switch (posChoice) 
    {
    case 1: p = Position::Goalkeeper; break;
    case 2: p = Position::Defender; break;
    case 3: p = Position::Midfielder; break;
    case 4: p = Position::Winger; break;
    case 5: p = Position::Forward; break;
    }

    double salary = getDouble(" Yearly Salary ($): ");
    int matches = getInt(" Prior Career Matches: ");
    int goals = getInt(" Prior Career Goals: ");

    //putting directly in vector in TournamentRegistry
    Player* newGuy = new Player(name, kit, p, salary, matches, goals);
    reg.addMasterPlayer(newGuy);

    std::cout << "\n added: " << name << " was succesfully created.\n";
    pauseConsole();
}

void menu::signPlayerPrompt(TournamentRegistry& reg)
{
    const myVector<Team*>& teams = reg.getAllTeams();
    const myVector<Player*>& players = reg.getAllPlayers();

    if (teams.size() == 0 || players.size() == 0) 
    {
        std::cout << " Error: No players or teams.\n";
        return;
    }

    // pick team from printed list with number
    for (size_t i = 0; i < teams.size(); ++i)
    {
        std::cout << (i + 1) << ". " << teams[i]->getName() << "\n";
    }
    int tIdx = getInt(" Pick Club ID: ") - 1;

    // pick player with number from printed list
    for (size_t i = 0; i < players.size(); ++i)
    {
        std::cout << (i + 1) << ". " << players[i]->getName() << "\n";
    }
    int pIdx = getInt(" Pick Player ID: ") - 1;

    // check if both are ok
    if (tIdx >= 0 && tIdx < (int)teams.size() && pIdx >= 0 && pIdx < (int)players.size())
    {
        if (teams[tIdx]->addPlayer(players[pIdx])) 
        {
            std::cout << " added:  Transfer completeError:\n";
        }
    }
}

void menu::promptSaveAndExit(TournamentRegistry& reg)
{
    std::cout << "\nDo you want to save? (y/n): ";
    char choice;
    std::cin >> choice;

    // Anything other than 'n' or 'N' counts as a Yes (defaulting to save)
    if (choice != 'n' && choice != 'N')
    {
        reg.saveToFile("demo.bin");
        std::cout << "Saved to demo.bin successfully.\n";
    }
    else
    {
        std::cout << "Exiting without saving.\n";
    }
}
