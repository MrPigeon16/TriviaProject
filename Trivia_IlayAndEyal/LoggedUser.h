#pragma once
#include <iostream>
#include <string>

using namespace std;


class LoggedUser
{

public:
	LoggedUser(string name);
	~LoggedUser();

	string getUsername();
	void setUsername(string name);

private:
	string m_username;

};
