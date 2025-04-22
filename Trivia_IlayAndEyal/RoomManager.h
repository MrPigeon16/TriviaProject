#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "Room.h"
#include <map>

using namespace std;

class RoomManager :public Room
{
public:

	void createRoom(LoggedUser, RoomData);
	void deleteRoom(int id);
	unsigned int getRoomState(int id);
	vector<RoomData> getRooms();
	Room& getRoom(int id);

private:

	map<unsigned int, Room> m_rooms;
};