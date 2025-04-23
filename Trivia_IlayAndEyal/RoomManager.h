#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <random>
#include "Room.h"
#include <map>

using namespace std;

class RoomManager
{
public:

	RoomManager();
	void createRoom(LoggedUser user, RoomData room);
	void deleteRoom(int id);
	unsigned int getRoomState(int id);
	vector<RoomData> getRooms();
	
	//Room& getRoom(int id); <- optional :)
	

private:
	
	unsigned int generateRoomID();
	template <typename dataContainor, typename T>
	bool contains(const dataContainor& container, const T& value);
	
	map<unsigned int, Room> m_rooms;
	vector<unsigned int> usedRoomID;
};




//Wanted to use templtes :), now you can use it for any dataStruct
/*
	Function will check if an element is inside dataStruct
*/
template<typename dataContainor, typename T>
inline bool RoomManager::contains(const dataContainor& container, const T& value)
{
	return std::find(container.begin(), container.end(), value) != container.end();
}
