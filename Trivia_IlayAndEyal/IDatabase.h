#pragma once
#include <iostream>
#include <string>
#include <list>

class IDatabase
{
public:

	virtual ~IDatabase() = default;

	virtual int doesUserExist(std::string name) = 0;
	virtual int doesPasswordMatch(std::string password, std::string input) = 0;
	virtual int addNewUser(std::string name, std::string password, std::string email) = 0;

	virtual bool open() = 0 ;
	virtual bool close() = 0;
};
