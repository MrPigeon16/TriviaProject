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
	Room& createRoom(LoggedUser user, CreateRoomRequest createRoomReq);
	void deleteRoom(int id);
	unsigned int getRoomState(int id);
	vector<RoomData> getRooms();
	Room& getRoom(int id); 
	bool roomExits(int id);

	//Wanted to use templtes :), now you can use it for any dataStruct
	template <typename dataContainor, typename T>
	bool contains(const dataContainor& container, const T& value);



private:
	
	unsigned int generateRoomID();
	map<unsigned int, Room> m_rooms;
	vector<unsigned int> usedRoomID;
};




/*
	Function will check if an element is inside dataStruct
*/
template<typename dataContainor, typename T>
inline bool RoomManager::contains(const dataContainor& container, const T& value)
{
	return std::find(container.begin(), container.end(), value) != container.end();
}
