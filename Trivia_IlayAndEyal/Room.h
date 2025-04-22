#pragma once
#include "structsNdefines.h"
#include "LoggedUser.h"

class Room
{
public:
	Room(RoomData m_metadata);
	Room(const Room& room);

	
	void addUser(LoggedUser user);
	void removeUser(LoggedUser user);
	vector<string> getAllUsers();


private:	

	RoomData m_metadata;
	vector<LoggedUser> m_users;

};