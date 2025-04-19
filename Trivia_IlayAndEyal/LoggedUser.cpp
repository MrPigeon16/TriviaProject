#include "LoggedUser.h"

LoggedUser::LoggedUser(string name) : m_username(name)
{
}


LoggedUser::~LoggedUser()
{
}

string LoggedUser::getUsername()
{
	return m_username;
}

void LoggedUser::setUsername(string name)
{
	m_username = name;
}
