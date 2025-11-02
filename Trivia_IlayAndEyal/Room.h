#pragma once
#include "structsNdefines.h"
#include "LoggedUser.h"

class Room
{
public:
	Room() = default;
	Room(RoomData m_metadata, LoggedUser logUser);
	Room(const Room& room) = default;

	
	void addUser(LoggedUser user);
	void removeUser(LoggedUser user);
	void changeState(int num);
	vector<string> getAllUsers();
	const vector<LoggedUser>& getUsers() const;
	RoomData getRoomData();

	RoomData m_metadata;
	vector<LoggedUser> m_users;
	//void waitForGameStart();
	//void notifyGameStarted();

private:	

	//condition_variable m_gameStartCV;
	//mutex m_mutex;

	//bool m_gameStarted = false;



};