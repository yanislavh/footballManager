#pragma once
#include "Position.hpp"

//Player fields: number, position, salary, matchesPlayed, golasScored
struct PlayerFields {
    unsigned number;
    Position position;    
    double salary;
    unsigned matchesPlayed;
    unsigned goalsScored;
};

//Team fields: budget, wins, losses, equals, points, totalGoalsScored, goalsReceived
struct TeamFields{
    double budget;
    unsigned wins;
    unsigned losses;
    unsigned equals;       
    unsigned points;
    unsigned totalGoalsScored;
    unsigned goalsReceived;
};

//Fields for both Player and Team will live in those 2 srtucts in order to be able to save the obj to files easier than to have them independantly