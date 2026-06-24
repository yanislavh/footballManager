#pragma once
#include "Team.hpp"
#include "Player.hpp"
#include "myString.hpp"

//The defensive team is pretty straight-forward jusr override of the virtual fx in Team

class DefensiveTeam : public Team
{
public:
    using Team::Team;

    virtual bool canFitPosition(const Player* player) const override;
    virtual myString getTeamType() const override;
    virtual bool isValidTeam() const override;
};
