#pragma once
#include "Team.hpp"

//The balanced team is pretty straight-forward jusr override of the virtual fx in Team

class BalancedTeam : public Team
{
public:
    using Team::Team;

    virtual bool canFitPosition(const Player* player) const override;
    virtual myString getTeamType() const override;
    virtual bool isValidTeam() const override;
};

