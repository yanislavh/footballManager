#pragma once
#include <istream>
#include <ostream>

//As we are not allowed to use the c++ string library, this class will be an implementation of a string, so that the dynamic memory can be more easily managed in the project.
//Having the Rule of Five for ensuring every situation is covered and functions for zomparison, indexation and stream manupulation

class myString
{
private:
	char* content; //this field will contain the "string"
	size_t size; //length of the string for easier manilpulation so that I do not have to use strlen every time I need the length

	void copyFrom(const myString& other); //help function for the copy and copy= so that I reuse code and not write something twice.
	void moveFrom(myString& other); // help function for move and move= so that I can reuse code and not write something twice.
	void free(); //Clearing the dinamic memory, used in copyFrom and the ~tor

public:
	//Complete list of ctors and operator= for managing the dynamic memory
	myString();
	myString(const char* str);

	myString(const myString& other);
	myString& operator=(const myString& other);

	myString(myString&& other) noexcept;
	myString& operator=(myString&& other) noexcept;

	~myString();

	size_t length() const; //returning the length of the string
	const char* c_str() const; //returning the string as a const char* used in tournament registry for easier file manipulation

	bool operator==(const myString& other) const; //Predefining for comparison
	bool operator!=(const myString& other) const; //Predefining for comparison

	bool operator==(const char* str) const; //in order to make comparisons with a const char* like "example" this predefinition has to be done
	bool operator!=(const char* str) const; //in order to make comparisons with a const char* like "example" this predefinition has to be done

	char& operator[](size_t index); //Predefining for changing a char at index
	char operator[](size_t index) const; //Returning a char a index

	friend std::ostream& operator<<(std::ostream& os, const myString& str); //Predefinition of outstream so that I can write the to the stream
	friend std::istream& operator>>(std::istream& is, myString& str); //Pre definition of instream 

	static void stringCopy(char*& destination, const char* source); //This function is a helper function for copying char*. The source char* remains in the same condition as before.
};

