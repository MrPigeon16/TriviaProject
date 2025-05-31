#pragma once
#include <iostream>
#include <string>

using namespace std;


class LoggedUser
{

public:
	LoggedUser(string name);
	~LoggedUser();

	string getUsername() const;
	void setUsername(string name);

	friend bool operator<(const LoggedUser& lhs, const LoggedUser& rhs);

private:
	string m_username;

};
