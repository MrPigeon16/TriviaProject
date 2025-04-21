#include "LoginManager.h"

LoginManager::LoginManager(IDatabase* database) : m_database(database)
{
}

LoginManager::~LoginManager()
{
}

bool LoginManager::signup(string name, string password, string email)
{
	return m_database->addNewUser(name, password, email);
}

bool LoginManager::login(string name, string password)
{
	bool rval = m_database->doesPasswordMatch(name, password);
	if (rval)
	{
		LoggedUser newUser(name);
		m_loggedUsers.push_back(newUser);
	}
	return rval;
}

void LoginManager::logout(string name)
{
	for (auto it = m_loggedUsers.begin(); it <= m_loggedUsers.end(); it++)
	{
		if (it->getUsername() == name)
		{
			m_loggedUsers.erase(it);
		}
	}
}
