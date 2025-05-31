#pragma once
#include "structsNdefines.h"
#include "LoggedUser.h"

class Room
{
public:
	Room() = default;
	Room(RoomData m_metadata, LoggedUser logUser);
	Room(const Room& room);

	
	void addUser(LoggedUser user);
	void removeUser(LoggedUser user);
	void changeState(int num);
	vector<string> getAllUsers();
	RoomData getRoomData();


private:	


	RoomData m_metadata;
	vector<LoggedUser> m_users;

};