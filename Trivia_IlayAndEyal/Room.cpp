#include "Room.h"

Room::Room(RoomData m_metadata, LoggedUser logUser)
	:m_metadata(m_metadata)
{
	addUser(logUser);
}

Room::Room(const Room& room)
	:m_metadata(room.m_metadata), m_users(room.m_users)
{
}



void Room::addUser(LoggedUser user)
{
	this->m_users.push_back(user);
}

void Room::removeUser(LoggedUser user)
{
	for (auto it_user = this->m_users.begin(); it_user != this->m_users.end(); ++it_user) 
	{
		if (it_user->getUsername() == user.getUsername())
		{
			this->m_users.erase(it_user);
		}
	}
	throw "No such user exits :(\n";

}

void Room::changeState(int num)
{
	m_metadata.status = num;
}

vector<string> Room::getAllUsers()
{
	vector<string> allUsers;
	for (auto it_user = this->m_users.begin(); it_user != this->m_users.end(); ++it_user)
	{
		allUsers.push_back(it_user->getUsername());
	}
	return allUsers;
}

RoomData Room::getRoomData()
{
	return this->m_metadata;
}


