#include "LoggedUser.h"

LoggedUser::LoggedUser(string name) : m_username(name)
{
}


LoggedUser::~LoggedUser()
{
}

string LoggedUser::getUsername() const
{
	return m_username;
}

void LoggedUser::setUsername(string name)
{
	m_username = name;
}

bool operator<(const LoggedUser& lhs, const LoggedUser& rhs)
{
	return lhs.m_username < rhs.m_username;
}