#pragma once
//This is a basic enum class that is used to represent the field containing the PLayers' possition in the game. 
//
//Using UNKNOWN = -1 for default objs

enum class Position 
{
	UNKNOWN = -1, // for a dummy or default obj

	Goalkeeper,
	Defender,
	Midfielder,
	Winger,
	Forward
};