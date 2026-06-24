#include "BalancedTeam.hpp"
#include <iostream>

bool BalancedTeam::canFitPosition(const Player* player) const
{
    //The limit for the max number of players in the Team does not need a check here because the collection of players is set as non-resizable and the capacity is set to 20, so if a player over the limit is to be added an exception will be thrown, and resolved.

    if (player == nullptr) return false;

    Position targetPos = player->getPosition();

    // Getting the curr amount for each possition + if the current player is in that possition same as attacking team
    int tempGK = countPlayersByPosition(Position::Goalkeeper) + (targetPos == Position::Goalkeeper ? 1 : 0);
    int tempFW = countPlayersByPosition(Position::Forward) + (targetPos == Position::Forward ? 1 : 0);
    int tempDEF = countPlayersByPosition(Position::Defender) + (targetPos == Position::Defender ? 1 : 0);
    int tempMID = countPlayersByPosition(Position::Midfielder) + (targetPos == Position::Midfielder ? 1 : 0);
    int tempWING = countPlayersByPosition(Position::Winger) + (targetPos == Position::Winger ? 1 : 0);

    // Req says: there shopuld be 2 goalk4* rest, which means that after buying that player there should be room to fill in the rest of the reqs
    // logic here is if to extract the count of missing players per position 
    int missingGK = (tempGK < 2) ? (2 - tempGK) : 0;
    int missingFW = (tempFW < 4) ? (4 - tempFW) : 0;
    int missingDEF = (tempDEF < 4) ? (4 - tempDEF) : 0;
    int missingMID = (tempMID < 4) ? (4 - tempMID) : 0;
    int missingWING = (tempWING < 4) ? (4 - tempWING) : 0;

    //calc the total missing 
    int totalMissing = missingGK + missingDEF + missingMID + missingWING + missingFW;
    //calculating the remaining spots
    int remainingSpots = Team::MAX_PLAYERS - (getPlayers().size() + 1);

    //check if thre are enough remaining spaces to fill the reqs based on the team type
    if (remainingSpots < totalMissing)
    {
        std::cerr << "Transfer Denied: Buying this player leaves no room to fulfill the team with the players based on the requirements by the team type.\n";
        return false;
    }
    return true;
}

myString BalancedTeam::getTeamType() const { return "Balanced"; }

bool BalancedTeam::isValidTeam() const
{
    if (countPlayersByPosition(Position::Goalkeeper) < 2) return false;
    if (countPlayersByPosition(Position::Defender) < 4) return false;
    if (countPlayersByPosition(Position::Midfielder) < 4) return false;
    if (countPlayersByPosition(Position::Winger) < 4) return false;
    if (countPlayersByPosition(Position::Forward) < 4) return false;

    return true;
}
