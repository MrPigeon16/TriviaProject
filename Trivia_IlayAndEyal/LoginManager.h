#pragma once
#include "LoggedUser.h"
#include "SqliteDatabase.h"
#include <vector>


using namespace std;


class LoginManager
{

public:
	LoginManager(IDatabase* database);
	~LoginManager();

	bool signup(string name, string password, string email);
	bool login(string name, string password);
	void logout(string name);

private:
	IDatabase* m_database;
	vector<LoggedUser> m_loggedUsers;

};
