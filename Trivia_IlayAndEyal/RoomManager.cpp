#include "RoomManager.h"

RoomManager::RoomManager()
{
}


Room RoomManager::createRoom(LoggedUser user, CreateRoomRequest createRoomReq)
{
    RoomData metaData;
    metaData.id = generateRoomID();
    metaData.maxPlayers = createRoomReq.maxUsers;
    metaData.name = createRoomReq.roomName;
    metaData.numOfQustionInGame = createRoomReq.questionCount;
    metaData.timePerQustion = createRoomReq.answerTimeOut;
    metaData.status = ROOM_INACTIVE; //im using this to tell if the rooms game has begun yet, this means it hasnt
    Room newRoom(metaData, user);
    unsigned int roomID = generateRoomID();
    this->m_rooms.insert({ roomID,newRoom });

    return newRoom;
}

void RoomManager::deleteRoom(int id)
{
    if (contains(this->usedRoomID, id))
    {
        this->m_rooms.erase(id);
    }
    else
    {
        throw "No such roomID";
    }
}


unsigned int RoomManager::getRoomState(int id)
{
    if (!(contains(this->usedRoomID, id))) throw "No such roomID";

    return this->m_rooms[id].getRoomData().status;

}



/*
    Function return a vector of all active rooms
*/
vector<RoomData> RoomManager::getRooms()
{
    vector<RoomData> active_rooms;
    for (auto& p : this->m_rooms)
    {
        auto currentRoom = p.second.getRoomData();
        if (currentRoom.status == ROOM_ACTIVE)
        {
            active_rooms.push_back(currentRoom);
        }
    }
    return active_rooms;
}

Room& RoomManager::getRoom(int id)
{
    for (auto& room : this->m_rooms)
    {
        if (room.first == id)
        {
            return room.second;
        }
    }

}

/*
    Function will generate a unique room ID, and add it to the usedRoomIdVector
*/
unsigned int RoomManager::generateRoomID()
{
    unsigned int random_number;
    if (this->usedRoomID.size() == maxNumberIdNumber)
    {
        throw "Cannot Generate more rooms";
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(minNumberIdNumber, maxNumberIdNumber);

    do
    {
        random_number = dist(gen); 
    } while (contains(this->usedRoomID,random_number));

    //add it to the vecotr of used rooms ID
    this->usedRoomID.push_back(random_number);

    return random_number;
}


