#pragma once
#include "myString.hpp"
#include "TournamentRegistry.hpp"

//This will be a class that will manage the inputings and the interactivnes of the program. 

class menu
{
	menu() = delete; //no objects are expected of this class

	//helper fxs for reading int double and mystring
	static int getInt(const char* prompt);
	static double getDouble(const char* prompt);
	static myString getString(const char* prompt);

	static void drawHeader(const char* title);
	static void pauseConsole(); // calling before closing

	// sub menus
	static void teamSub(TournamentRegistry& reg);
	static void playerSub(TournamentRegistry& reg);
	static void seasonSub(TournamentRegistry& reg);
	static void databaseSub(TournamentRegistry& reg);

	// actions
	static void createTeamPrompt(TournamentRegistry& reg);
	static void createPlayerPrompt(TournamentRegistry& reg);
	static void signPlayerPrompt(TournamentRegistry& reg);
	static void promptSaveAndExit(TournamentRegistry& reg);

public:

	static myString chm(char c, unsigned count); //Char multiplication function that returns myString which can be easily printed in the console. Note: Count sould not be more than 256.

	static void mainMenu(TournamentRegistry& reg);
};

