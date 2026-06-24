#include "AttackingTeam.hpp"
#include <iostream>

bool AttackingTeam::canFitPosition(const Player* player) const
{
    //The limit for the number of players in the Team does not need a check here because the collection of players is set as non-resizable and the capacity is set to 20, so if a player over the limit is to be added an exception will be thrown, and resolved.

    if (player == nullptr) return false;

    Position targetPos = player->getPosition();

    // Reqs say: a new forward in a n attacking team should have at least 6 goals in the seazon
    if (targetPos == Position::Forward && player->getGoalsScored() < 6)
    {
        std::cerr << "Transfer Denied: New Forward player should have at least 6 goals during the seazon.\n";
        return false;
    }

    // Getting the curr amount for each possition + if the current player is in that possition
    int tempGK = countPlayersByPosition(Position::Goalkeeper) + (targetPos == Position::Goalkeeper ? 1 : 0);
    int tempFW = countPlayersByPosition(Position::Forward) + (targetPos == Position::Forward ? 1 : 0);
    int tempDEF = countPlayersByPosition(Position::Defender) + (targetPos == Position::Defender ? 1 : 0);
    int tempMID = countPlayersByPosition(Position::Midfielder) + (targetPos == Position::Midfielder ? 1 : 0);
    int tempWING = countPlayersByPosition(Position::Winger) + (targetPos == Position::Winger ? 1 : 0);

    // Req says: there shopuld be 2 goalk, min 8 forward, 2 * rest, which means that after buying that player there should be room to fill in the rest of the reqs
    // logic here is if to extract the count of missing players per position 
    int missingGK = (tempGK < 2) ? (2 - tempGK) : 0;
    int missingFW = (tempFW < 8) ? (8 - tempFW) : 0;
    int missingDEF = (tempDEF < 2) ? (2 - tempDEF) : 0;
    int missingMID = (tempMID < 2) ? (2 - tempMID) : 0;
    int missingWING = (tempWING < 2) ? (2 - tempWING) : 0;

    //then total missing are calculated
    int totalMissing = missingGK + missingFW + missingDEF + missingMID + missingWING;
    int remainingSpots = Team::MAX_PLAYERS - (getPlayers().size() + 1); //remaining spots are calculated 

    //check if the remaining spots are enough to fill the reqs
    if (remainingSpots < totalMissing)
    {
        std::cerr << "Transfer Denied: Buying this player leaves no room to fulfill the team with the players based on the requirements by the team type.\n";
        return false;
    }

    return true;
}

myString AttackingTeam::getTeamType() const
{
    return "Attacking";
}

bool AttackingTeam::isValidTeam() const
{
    // Reuirements for the Attacking team are 2 goalk, min 8 forward, 2 * rest
    if (countPlayersByPosition(Position::Goalkeeper) != 2) return false;
    if (countPlayersByPosition(Position::Forward) < 8) return false;
    if (countPlayersByPosition(Position::Defender) < 2) return false;
    if (countPlayersByPosition(Position::Midfielder) < 2) return false;
    if (countPlayersByPosition(Position::Winger) < 2) return false;

    return true;
}
