#include "LoginManager.h"

LoginManager::LoginManager(IDatabase* database) : m_database(database)
{
}

LoginManager::~LoginManager()
{
}

bool LoginManager::signup(string name, string password, string email)
{
	bool val = true;
	//here we make sure hes not logged in aready
	for (auto it = m_loggedUsers.begin(); it < m_loggedUsers.end(); it++)
	{
		if (it->getUsername() == name)
		{
			val = false;
		}
	}

	if (val)
	{
		LoggedUser newUser(name);
		m_loggedUsers.push_back(newUser);
	}
	return m_database->addNewUser(name, password, email);
}

bool LoginManager::login(string name, string password)
{
	//here we check if user exist
	bool rval = m_database->doesPasswordMatch(name, password);
	if (rval)
	{
		//here we make sure hes not logged in aready
		for (auto it = m_loggedUsers.begin(); it < m_loggedUsers.end(); it++)
		{
			if (it->getUsername() == name)
			{
				rval = false;
			}
		}

		if (rval)
		{
			LoggedUser newUser(name);
			m_loggedUsers.push_back(newUser);
		}
	}
	return rval;
}

void LoginManager::logout(string name)
{
	for(int i = 0; i < this->m_loggedUsers.size(); i++)
	{
		if (this->m_loggedUsers[i].getUsername() == name)
		{
			this->m_loggedUsers.erase(this->m_loggedUsers.begin() + i);
			i = this->m_loggedUsers.size();
		}
	}
}


