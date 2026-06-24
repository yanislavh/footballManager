#pragma once
#include "myVector.hpp"
#include "Player.hpp"
#include "Team.hpp"
#include "Tournament.hpp"
#include "myString.hpp"

//This class is a holder of all the information that the program need to be operating properly. The class holds ownership of the memory for the Players, Teams and Tournaments(which hold ownership of 
//matches and lineups). General idea of the class is to present the info for all the matches and to save/load to/from file the information so that it can be used again after reopening the program

class TournamentRegistry
{
private:
    myVector<Player*> allPlayers; //vector holding ownership of all players that exist thru-out the program. !!!DO NOT REMOVE PLAYERS FROM THIS VECTOR. REMOVING A PLAYER FROM HERE WILL CAUSE A MASSIVE CRASH IN THE PROGRAM.
    myVector<Team*> allTeams; //vector that holds ownership of all Teams in the program !!!DO NOT REMOVE TEAMS FROM THIS VECTOR. REMOVING A TEAM FROM HERE WILL CAUSE A MASSIVE CRASH IN THE PROGRAM.
    myVector<Tournament*> allTournaments; //all past tournaments

    // Helper fxs for clearing data and searches
    void clearAllData();
    Player* findPlayerByName(const myString& name) const;
    Team* findTeamByName(const myString& name) const;
    
    //individual save/load fxs for the 3 vectors for clean code
        //save
    bool savePlayersStream(std::ostream& os) const;
    bool saveTeamsStream(std::ostream& os) const;
    bool saveTournamentsStream(std::ostream& os) const;
        //load
    bool loadPlayersStream(std::istream& is);
    bool loadTeamsStream(std::istream& is);
    bool loadTournamentsStream(std::istream& is);

public:
    TournamentRegistry(); //default ctor empty

    //copy is FORBIDDEN because that will copy the pointer down the hierarchy and it will cause lots of memory related issue
    TournamentRegistry(const TournamentRegistry& other) = delete;
    TournamentRegistry& operator=(const TournamentRegistry& other) = delete;
    ~TournamentRegistry();

    // Fxs when creating players and teams in the master vector
    void addMasterPlayer(Player* player);
    void addMasterTeam(Team* team);

    //Getter fxs
    const myVector<Player*>& getAllPlayers() const; //returning a ref to the vector containg all players
    const myVector<Team*>& getAllTeams() const; //returning a ref to the vector containg all teams
    const myVector<Tournament*>& getAllTournaments() const; //returning a ref to the vector containg all tournaments

    
    void addTournament(Tournament* tournament); //the function creates a new tournament 
    bool startNewSeason(); //resets stats for the teams and starts a new season 
    void displayTournamentsHistory() const; //shows all tournaments with their 1st 2nd and 3rd place learedboard
    bool saveToFile(const myString& filename) const; //saving all info to a BINARY file
    bool loadFromFile(const myString& filename); //loading from a BINARY file
};