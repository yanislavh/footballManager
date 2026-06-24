#include "TournamentRegistry.hpp"
#include "BalancedTeam.hpp"
#include "AttackingTeam.hpp"
#include "DefensiveTeam.hpp"
#include <fstream>
#include <iostream>

//this is a helper function for writing strings to a binary file
void writeStringBinary(std::ostream& os, const myString& str)
{
    size_t len = str.length(); //getting the lenght
    os.write(reinterpret_cast<const char*>(&len), sizeof(len)); //writing the length
    for (size_t i = 0; i < len; ++i) //writing char by char 
    {
        char ch = str[i];
        os.write(&ch, sizeof(char));
    }
}

//helper function that reads myString from file
myString readStringBinary(std::istream& is)
{
    size_t len = 0;
    is.read(reinterpret_cast<char*>(&len), sizeof(len)); //reading the length

    char* buf = new char[len + 1]; //creating a temp buffer for the reading 
    is.read(buf, len);
    buf[len] = '\0'; //putting terminating zero manually

    myString res(buf); //creating a mystring obj with the buffer
    delete[] buf; //releasing the memory for the buffer
    return res;
}

bool TournamentRegistry::saveToFile(const myString& filename) const
{
    std::ofstream ofs(filename.c_str(), std::ios::binary | std::ios::trunc);
    return savePlayersStream(ofs) && saveTeamsStream(ofs) && saveTournamentsStream(ofs);
}

bool TournamentRegistry::loadFromFile(const myString& filename)
{
    std::ifstream ifs(filename.c_str(), std::ios::binary);
    if (!ifs.is_open()) return false;

    clearAllData();

    return loadPlayersStream(ifs) && loadTeamsStream(ifs) && loadTournamentsStream(ifs);
}

void TournamentRegistry::clearAllData()
{
    //deleting the tournaments
    for (size_t i = 0; i < allTournaments.size(); ++i) 
    {
        delete allTournaments[i];
    }
    allTournaments.Clear(); //clearing the vector

    //deleting the teams
    for (size_t i = 0; i < allTeams.size(); ++i) 
    {
        delete allTeams[i];
    }
    allTeams.Clear(); //cleaaring the vector

    //deleting the players
    for (size_t i = 0; i < allPlayers.size(); ++i) 
    {
        delete allPlayers[i];
    }
    allPlayers.Clear(); //clearing the vector
}

Player* TournamentRegistry::findPlayerByName(const myString& name) const
{
    for (size_t i = 0; i < allPlayers.size(); ++i) 
    {
        if (allPlayers[i]->getName() == name) 
        {
            return allPlayers[i];
        }
    }
    return nullptr;
}

Team* TournamentRegistry::findTeamByName(const myString& name) const
{
    for (size_t i = 0; i < allTeams.size(); ++i) 
    {
        if (allTeams[i]->getName() == name) 
        {
            return allTeams[i];
        }
    }
    return nullptr;
}

bool TournamentRegistry::savePlayersStream(std::ostream& os) const
{
    // Saving the allPlayers data
    size_t total = allPlayers.size(); //getting the size
    os.write(reinterpret_cast<const char*>(&total), sizeof(total)); //writing the count of players to the file

    for (size_t i = 0; i < total; ++i)
    {
        Player* p = allPlayers[i];
        //Saving the name of the player using the helper function for strings
        writeStringBinary(os, p->getName());

        // saving the playersFields combined in the structure
        PlayerFields pf = p->getFields();
        os.write(reinterpret_cast<const char*>(&pf), sizeof(PlayerFields));
    }
    return os.good();
}

bool TournamentRegistry::saveTeamsStream(std::ostream& os) const
{
    // Saving the allTeams vector to file
    size_t total = allTeams.size(); //getting the count of the teams 
    os.write(reinterpret_cast<const char*>(&total), sizeof(total)); //writing the count

    for (size_t i = 0; i < total; ++i)
    {
        Team* t = allTeams[i];

        // 1. saving the type of the team from the polymorphysm 
        writeStringBinary(os, t->getTeamType());

        // 2. saving all the mysTring fields using the helper function
        writeStringBinary(os, t->getName());
        writeStringBinary(os, t->getCoachName());
        writeStringBinary(os, t->getStadiumName());

        // 3. saving the fields struct to the file
        TeamFields tf = t->getFields();
        os.write(reinterpret_cast<const char*>(&tf), sizeof(TeamFields));

        // Because the team does not own the memory for the players, they will be saved as indexes from the allPlayers vector
        const myVector<Player*>& splayers = t->getPlayers();
        size_t rSize = splayers.size();
        os.write(reinterpret_cast<const char*>(&rSize), sizeof(rSize)); //writting the size of the team to the file

        for (size_t j = 0; j < rSize; ++j) {
            size_t found = allPlayers.FindIndex(splayers[j]);
            if (found == -1) //this is not supposed to happen because the players from allPlayers should never be romved from there because it will cause a massive error everywhere in the program
            {
                std::cerr << "Error has occured while writting the team's players to the file";
            }

            os.write(reinterpret_cast<const char*>(&found), sizeof(found));
        }
    }
    return os.good();
}

bool TournamentRegistry::saveTournamentsStream(std::ostream& os) const
{
    //Saving the tournaments is a bit of a heavy task to do because there are lots of relations inside the the class. 
    size_t total = allTournaments.size(); //getting the count 
    os.write(reinterpret_cast<const char*>(&total), sizeof(total)); //saving the count

    //For each tournament first are saved the primitive fields then teams indexes from the allTeams vector, then matches with the lineups, and goalscorers (all vectors have their own part)
    for (size_t i = 0; i < total; ++i)
    {
        Tournament* t = allTournaments[i];

        //saving primitive fields of tournament
        unsigned year = t->getYear();
        unsigned round = t->getCurrentRound();
        bool finished = t->getIsFinished();

        os.write(reinterpret_cast<const char*>(&year), sizeof(year));
        os.write(reinterpret_cast<const char*>(&round), sizeof(round));
        os.write(reinterpret_cast<const char*>(&finished), sizeof(finished));

        // 1. Saving the indexes of the teams from the allTeams vector
        const myVector<Team*>& tTeams = t->getTeams(); //getting vector of the teams in the current tournament
        size_t partCount = tTeams.size(); // getting the count
        os.write(reinterpret_cast<const char*>(&partCount), sizeof(partCount)); //saving the count of the teams in the tournament
        
        //for loop for savinf indexes from allTeams
        for (size_t j = 0; j < partCount; ++j) {
            size_t teamIdx = allTeams.FindIndex(tTeams[j]); //getting the index
            os.write(reinterpret_cast<const char*>(&teamIdx), sizeof(teamIdx)); //saving the index
        }

        // 2. Saving the matches 
        const myVector<Match>& matches = t->getMatches(); // geting a vector ref of the matches in the tournament
        size_t mCount = matches.size(); //getting the count
        os.write(reinterpret_cast<const char*>(&mCount), sizeof(mCount)); //saving the count

        //for each match the lineups and the goalscorers have to saved because they are vectors that contain player pointers. this will be done with indexes from the allPlayers 
        for (size_t m = 0; m < mCount; ++m)
        {
            const Match& match = matches[m]; //getting reference for the match

            //vars for easier access
            unsigned mRound = match.getRoundNumber();
            unsigned hG = match.getHomeGoals();
            unsigned aG = match.getAwayGoals();

            //getting the indexes from allTems for both the home and away teams
            size_t hTeamIdx = allTeams.FindIndex(match.getHomeTeam()); 
            size_t aTeamIdx = allTeams.FindIndex(match.getAwayTeam());

            //saving the primitive fields and the indexes
            os.write(reinterpret_cast<const char*>(&mRound), sizeof(mRound));
            os.write(reinterpret_cast<const char*>(&hTeamIdx), sizeof(hTeamIdx));
            os.write(reinterpret_cast<const char*>(&aTeamIdx), sizeof(aTeamIdx));
            os.write(reinterpret_cast<const char*>(&hG), sizeof(hG));
            os.write(reinterpret_cast<const char*>(&aG), sizeof(aG));

            // For the home lineup again it will be done with indexes
            const myVector<Player*>& hPlayers = match.getHomeLineup().getSelectedPlayers(); //vector ref for the home players
            size_t hCount = hPlayers.size(); //getting the count
            os.write(reinterpret_cast<const char*>(&hCount), sizeof(hCount)); //writting the count

            //foreach player we find the index and save it
            for (size_t p = 0; p < hCount; ++p) 
            {
                size_t pIdx = allPlayers.FindIndex(hPlayers[p]); //finding
                os.write(reinterpret_cast<const char*>(&pIdx), sizeof(pIdx)); //saving
            }

            // For the away lineup likewise
            const myVector<Player*>& aPlayers = match.getAwayLineup().getSelectedPlayers(); //vector ref for players
            size_t aCount = aPlayers.size(); //count
            os.write(reinterpret_cast<const char*>(&aCount), sizeof(aCount)); //saving count

            //foreach getting and saving the index in the file
            for (size_t p = 0; p < aCount; ++p) 
            {
                size_t pIdx = allPlayers.FindIndex(aPlayers[p]);
                os.write(reinterpret_cast<const char*>(&pIdx), sizeof(pIdx));
            }

            // Finaly the goalscorers from the match
            const myVector<Player*>& scorers = match.getGoalScorers(); //getting vals
            size_t sCount = scorers.size(); //getting count
            os.write(reinterpret_cast<const char*>(&sCount), sizeof(sCount)); //saving count

            //for each saving finding and saving the index
            for (size_t p = 0; p < sCount; ++p)
            {
                size_t pIdx = allPlayers.FindIndex(scorers[p]);
                os.write(reinterpret_cast<const char*>(&pIdx), sizeof(pIdx));
            }
        }
    }
    return os.good();
}

bool TournamentRegistry::loadPlayersStream(std::istream& is)
{
    size_t total = 0;
    is.read(reinterpret_cast<char*>(&total), sizeof(total)); //getting the count of the players from the file

    //foreach reading the name and playerFields to the struct
    for (size_t i = 0; i < total; ++i)
    {
        myString name = readStringBinary(is); //using the helper fx
        PlayerFields pf;
        is.read(reinterpret_cast<char*>(&pf), sizeof(PlayerFields));

        allPlayers.Add(new Player(name, pf.number, pf.position, pf.salary, pf.matchesPlayed, pf.goalsScored)); //adding to the allPlayers
    }
    return is.good();
}

bool TournamentRegistry::loadTeamsStream(std::istream& is)
{
    size_t total = 0;
    is.read(reinterpret_cast<char*>(&total), sizeof(total)); //getting the count of the teams

    for (size_t i = 0; i < total; ++i)
    {
        //Reading the myString fields with the helper fx
        myString typeStr = readStringBinary(is);
        myString name = readStringBinary(is);
        myString coach = readStringBinary(is);
        myString stadium = readStringBinary(is);

        TeamFields tf;
        is.read(reinterpret_cast<char*>(&tf), sizeof(TeamFields)); //reading the teamFields dirrectly to a temp struct

        //because of the polymorphysm checking the type of the team from the file and creating the correct team type
        Team* t = nullptr;
        if (typeStr == "Attacking") t = new AttackingTeam(name, coach, stadium, tf.budget);
        else if (typeStr == "Balanced") t = new BalancedTeam(name, coach, stadium, tf.budget);
        else if (typeStr == "Defensive") t = new DefensiveTeam(name, coach, stadium, tf.budget);
        else t = new BalancedTeam(name, coach, stadium, tf.budget);

        size_t rSize = 0;
        is.read(reinterpret_cast<char*>(&rSize), sizeof(rSize)); //reading the count of the players from the file

        //foreach we read the index from the allPlayers vector and add it to the team
        for (size_t j = 0; j < rSize; ++j) {
            size_t mIdx = 0;
            is.read(reinterpret_cast<char*>(&mIdx), sizeof(mIdx)); //read id
            if (mIdx < allPlayers.size()) t->addPlayer(allPlayers[mIdx]); //adding the player to the team
        }

        t->setFields(tf); //setting the team fields using the temp struct from above
        allTeams.Add(t); //adding the temp team to the vector allTeams
    }
    return is.good();
}

bool TournamentRegistry::loadTournamentsStream(std::istream& is)
{
    //Logic follows: First the count of tournaments, then for each, I get the teams and the matches, and then for every match I get the linups the teams and the goalscorers
    size_t total = 0;
    is.read(reinterpret_cast<char*>(&total), sizeof(total)); //reading the count of tournaments

    //foreach tournament teams and matches
    for (size_t i = 0; i < total; ++i)
    {
        //vars for reading
        unsigned year = 0, round = 0;
        bool finished = false;

        //reading primitive fileds
        is.read(reinterpret_cast<char*>(&year), sizeof(year));
        is.read(reinterpret_cast<char*>(&round), sizeof(round));
        is.read(reinterpret_cast<char*>(&finished), sizeof(finished));

        Tournament* t = new Tournament(year); //temp tournament obj to fill 
        t->setCurrentRound(round);
        t->setIsFinished(finished);

        // 1. Adding the teams from indexes from allTeams
        size_t partCount = 0;
        is.read(reinterpret_cast<char*>(&partCount), sizeof(partCount)); //reding the count of the teams

        //foreach team finding the index and adding it to the tournament
        for (size_t j = 0; j < partCount; ++j) {
            size_t tIdx = 0;
            is.read(reinterpret_cast<char*>(&tIdx), sizeof(tIdx)); //reding index
            if (tIdx < allTeams.size()) t->addTeam(allTeams[tIdx]); //adding in tournament from allTeams
        }

        // 2. Adding the matches
        size_t mCount = 0;
        is.read(reinterpret_cast<char*>(&mCount), sizeof(mCount)); //getting the count of the matches

        //foreach match adding the lineups and goalScorers
        for (size_t m = 0; m < mCount; ++m)
        {
            //vars for reading and creating the obj
            unsigned mRound = 0, hG = 0, aG = 0;
            size_t hTeamIdx = 0, aTeamIdx = 0;

            //reading the primitive fields and the indexes for the teams
            is.read(reinterpret_cast<char*>(&mRound), sizeof(mRound));
            is.read(reinterpret_cast<char*>(&hTeamIdx), sizeof(hTeamIdx));
            is.read(reinterpret_cast<char*>(&aTeamIdx), sizeof(aTeamIdx));
            is.read(reinterpret_cast<char*>(&hG), sizeof(hG));
            is.read(reinterpret_cast<char*>(&aG), sizeof(aG));

            Team* homeT = (hTeamIdx < allTeams.size()) ? allTeams[hTeamIdx] : nullptr; //homeTeam var for reading and filling
            Team* awayT = (aTeamIdx < allTeams.size()) ? allTeams[aTeamIdx] : nullptr; //awayTeam var for reading and filling 

            // Adding the match to the trournament's vector
            t->getMatches().Add(Match(homeT, awayT, mRound));

            Match& liveMatch = t->getMatches()[t->getMatches().size() - 1]; //var for the match that was just added so that it can be rebuild

            // homeLineup rebuilding
            liveMatch.getHomeLineupModifiable().setTeam(homeT); //setting the team for the lineup
            size_t hCount = 0;
            is.read(reinterpret_cast<char*>(&hCount), sizeof(hCount)); //reading the count of the players in the Lineup even tho it is fixed 11 it is good to keep everything dynamic

            //foreach player reading the index from the allPlayers and adding the player to the lienup
            for (size_t p = 0; p < hCount; ++p) {
                size_t pIdx = 0;
                is.read(reinterpret_cast<char*>(&pIdx), sizeof(pIdx)); //reading
                if (pIdx < allPlayers.size()) liveMatch.getHomeLineupModifiable().forceAddPlayer(allPlayers[pIdx]); //adding 
            }

            // awayLineup rebuilding
            liveMatch.getAwayLineupModifiable().setTeam(awayT); //setting the team for the lineup
            size_t aCount = 0;
            is.read(reinterpret_cast<char*>(&aCount), sizeof(aCount)); //reading the count of players even tho it is fixed 11 it is good to keep everything dynamic

            //for each player reading the index from allPlayers and adding the player to the lineup
            for (size_t p = 0; p < aCount; ++p) {
                size_t pIdx = 0;
                is.read(reinterpret_cast<char*>(&pIdx), sizeof(pIdx)); //reading
                if (pIdx < allPlayers.size()) liveMatch.getAwayLineupModifiable().forceAddPlayer(allPlayers[pIdx]); //adding 
            }

            // goalScorers rebuilding
            myVector<Player*> loadedScorers; //var for reading and filling
            size_t sCount = 0;
            is.read(reinterpret_cast<char*>(&sCount), sizeof(sCount)); //reading the count of the goalScorers 

            //foreach goalScorer reading the index from allPlayers and adding the player to the goalScorers 
            for (size_t p = 0; p < sCount; ++p) {
                size_t pIdx = 0;
                is.read(reinterpret_cast<char*>(&pIdx), sizeof(pIdx)); //reading the index
                if (pIdx < allPlayers.size()) loadedScorers.Add(allPlayers[pIdx]); //adding the player
            }

            liveMatch.setHistoricalResults(hG, aG, loadedScorers); // setting the Lineup's vector fields by moving the pointers
        }

        allTournaments.Add(t); //finally after all fields have been revuild and filled with data the tournament is added to the vector
    }
    return is.good();
}

TournamentRegistry::TournamentRegistry()
{
}

TournamentRegistry::~TournamentRegistry()
{
    clearAllData();
}

void TournamentRegistry::addMasterPlayer(Player* player)
{
    if (player) 
    {
        allPlayers.Add(player);
    }
}

void TournamentRegistry::addMasterTeam(Team* team)
{
    if (team)
    {
        allTeams.Add(team);
    }
}

const myVector<Player*>& TournamentRegistry::getAllPlayers() const { return allPlayers; }

const myVector<Team*>& TournamentRegistry::getAllTeams() const { return allTeams; }

const myVector<Tournament*>& TournamentRegistry::getAllTournaments() const {  return allTournaments; }

void TournamentRegistry::addTournament(Tournament* tournament)
{
    if (tournament) 
    {
        allTournaments.Add(tournament);
    }
}

bool TournamentRegistry::startNewSeason()
{
    if (allTeams.size() < 4 || allTeams.size() % 2 != 0) return false; //checks count of teams is less than 4 or odd and if it is returns false

    unsigned nextYear = 2026;
    if (allTournaments.size() > 0) 
    {
        nextYear = allTournaments[allTournaments.size() - 1]->getYear() + 1; //adding one to the latest tournamet's year and setting it as the new tournament's year
    }

    //starting new season for every team in the tournament
    for (size_t i = 0; i < allTeams.size(); ++i) 
    {
        allTeams[i]->startNewSeason();
    }

    Tournament* newTour = new Tournament(nextYear); // creating a tournament

    //adding teams to the tournament
    for (size_t i = 0; i < allTeams.size(); ++i) 
    {
        newTour->addTeam(allTeams[i]);
    }

    if (!newTour->initializeSeason()) 
    {
        delete newTour;
        return false;
    }

    //adding the tournament to the vector
    allTournaments.Add(newTour);
    return true;
}

void TournamentRegistry::displayTournamentsHistory() const
{
    for (size_t i = 0; i < allTournaments.size(); ++i) 
    {
        allTournaments[i]->displayTopThree();
    }
}
