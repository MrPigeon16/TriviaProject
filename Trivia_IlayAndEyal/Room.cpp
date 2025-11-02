#include "Room.h"

Room::Room(RoomData m_metadata, LoggedUser logUser)
	:m_metadata(m_metadata)
{
	addUser(logUser);
}

//Room::Room(const Room& room)
//	:m_metadata(room.m_metadata), m_users(room.m_users)
//{
//}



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
			return; // Make sure it's stops the loop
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
	cout << "size of user: " << this->m_users.size() << endl;
	if (this->m_users.size() == 0)
	{
		allUsers.push_back("There is no players in this room");
		return allUsers;
	}
	for (auto& user : this->m_users)
	{
		allUsers.push_back(user.getUsername());
	}

	return allUsers;
}

const vector<LoggedUser>& Room::getUsers() const
{
	return m_users;
}

RoomData Room::getRoomData()
{
	return this->m_metadata;
}

/*
void Room::waitForGameStart()
{
	std::unique_lock<std::mutex> lock(m_mutex);
	m_gameStartCV.wait(lock, [this]() { return m_gameStarted; });
}


void Room::notifyGameStarted()
{
	{
		std::lock_guard<std::mutex> lock(m_mutex);
		m_gameStarted = true;
	}
	m_gameStartCV.notify_all();
}
*/