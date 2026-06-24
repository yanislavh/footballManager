#define _CRT_SECURE_NO_WARNINGS //ignoring the strcpy warning by the compiler
#include "myString.hpp"
#include <cstring>

void myString::stringCopy(char*& destination, const char* source)
{
	if (source != nullptr)
	{
        delete[] destination;
        destination = nullptr;

        if (source == nullptr) {
            return;
        }

        destination = new char[strlen(source) + 1];

        strcpy(destination, source);
	}
    else { destination = nullptr; }
}

void myString::copyFrom(const myString& other)
{
    stringCopy(this->content, other.content); //Using the defined stringCopy for easy copy of the char*
    this->size = other.size; //static memory 
}

void myString::moveFrom(myString& other) 
{
    delete[] this->content; //deleting before the shallow copying the field to prevent memory leak 

    this->content = other.content;
    this->size = other.size;

    other.size = 0; //Nullifying the static field so that there is consistency in the condition of the object after it has been shallow copied
    other.content = nullptr; //Seting it to nullptr to make it "invalid" or just a empty after the shallow copy
}

void myString::free()
{
    delete[] content;
}

myString::myString()
{
    content = nullptr;
    size = 0;
}

myString::myString(const char* str)
{
    if (str == nullptr) //if the param char* is nullptr setting it a "default" condition
    {
        this->content = nullptr;
        this->size = 0;
    }
    else 
    {
        this->content = nullptr;
        this->size = strlen(str);
        stringCopy(this->content, str);
    }
}

myString::myString(const myString& other)
{
    this->content = nullptr;
    this->size = 0;
    this->copyFrom(other);
}

myString& myString::operator=(const myString& other)
{
    if (this != &other) //Checking if the addresses are not the same 
    {
        this->copyFrom(other);
    }

    return *this;
}

myString::myString(myString&& other) noexcept
{
    this->content = nullptr;
    this->size = 0;
    this->moveFrom(other);
}

myString& myString::operator=(myString&& other) noexcept
{
    if (this != &other) //Checking if the addresses are not the same 
    {
        this->moveFrom(other);
    }

    return *this;
}

myString::~myString()
{
    free();
}

size_t myString::length() const
{
    return size;
}

const char* myString::c_str() const
{
    return (content != nullptr) ? content : "";
}

bool myString::operator==(const myString& other) const
{
    //strcmp is not working if the pointers are nullptr so the checks are neaded
    if (this->content == nullptr && other.content == nullptr) return true; 
    if (this->content == nullptr || other.content == nullptr) return false;

    return (strcmp(this->content, other.content) == 0); //strcmp returns 0 if the strings are exactly the same this is why there is a check for ==0 in the return
}

bool myString::operator!=(const myString& other) const
{
    return !(*this == other);
}

bool myString::operator==(const char* str) const
{
    return (*this == myString(str));
}

bool myString::operator!=(const char* str) const
{
    return !(*this == str);
}

char& myString::operator[](size_t index) 
{
    if (this->content == nullptr || index >= this->size) 
    {
        throw std::out_of_range("Index is out of range or string is empty"); //The function has to return value so if the string is nullptr or the index is higher than the length exc is thrown
    }
    return this->content[index];
}

char myString::operator[](size_t index) const 
{
    if (this->content == nullptr || index >= this->size) 
    {
        throw std::out_of_range("Index is out of range or string is empty"); //The function has to return value so if the string is nullptr or the index is higher than the length exc is thrown
    }
    return this->content[index];
}

std::ostream& operator<<(std::ostream& os, const myString& str)
{
    if (str.content != nullptr) 
    {
        os << str.content; //I think this is pretty straight-forward for the outstream
    }
    return os;
}

std::istream& operator>>(std::istream& is, myString& str)
{
    if (is.peek() == '\n') //This if is removing and \n that could be left from the previous cin so that the "get" below can work properly
    {
        is.get();
    }

    char buffer[4096];
    if (is.get(buffer, sizeof(buffer)))
    {
        delete[] str.content;
        str.size = strlen(buffer);
        str.content = new char[str.size + 1];
        strcpy(str.content, buffer);
    }

    if (is.peek() == '\n') //This is for keeping the buffer clean after the operation so that next operations with the stream are done correctly
    {
        is.get();
    }

    return is;
}

