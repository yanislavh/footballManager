#pragma once
#include "Team.hpp"

//The attacking team is pretty straight-forward jusr override of the virtual fx in Team

class AttackingTeam : public Team
{
public:
    using Team::Team; 

    virtual bool canFitPosition(const Player* player) const override;
    virtual myString getTeamType() const override;
    virtual bool isValidTeam() const override;
};
