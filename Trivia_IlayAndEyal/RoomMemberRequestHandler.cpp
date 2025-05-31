#include "RoomMemberRequestHandler.h"

RoomMemberRequestHandler::RoomMemberRequestHandler(RequestHandlerFactory& requestHandlerFactory, RoomManager& roomManager, LoggedUser user, Room room)
	: m_handlerFactory(requestHandlerFactory), m_roomManager(roomManager), m_user(user), m_room(room)
{
}

RoomMemberRequestHandler::~RoomMemberRequestHandler()
{
}

bool RoomMemberRequestHandler::isRequestRelevant(RequestInfo req) const
{
	int code = req.messageCode;
	//need to add checks waiting for codes
	if (code == LEAVE_ROOM_REQUEST_CODE || code == GET_ROOM_STATE_REQUEST_CODE)
	{
		return true;
	}
	return false;
}

RequestResult RoomMemberRequestHandler::handleRequest(RequestInfo info)
{
	int code = info.messageCode;
	switch (code)
	{
	case LEAVE_ROOM_REQUEST_CODE:
		return leaveRoom(info);
	case GET_ROOM_STATE_REQUEST_CODE:
		return GetRoomState(info);
	default:
		cout << "ERROR: RoomMemberRequestHandler::handleRequest bad code" << endl;
	}
}

RequestResult RoomMemberRequestHandler::leaveRoom(RequestInfo info)
{
	RequestResult reqRes;
	LeaveRoomResponse leaveRoomsRes;

	m_room.removeUser(m_user);
	leaveRoomsRes.status = 1;

	reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(leaveRoomsRes);
	//reqRes.newNextHandler; i don know what to put

	return reqRes;
}

RequestResult RoomMemberRequestHandler::GetRoomState(RequestInfo info)
{
	RequestResult reqRes;
	GetRoomStateResponse GetRoomStateRes;


	GetRoomStateRes.questionCount = m_room.getRoomData().numOfQustionInGame; //  this might need to be questions left count but im not sure
	GetRoomStateRes.players = m_room.getAllUsers();
	GetRoomStateRes.hasGameBegun = m_room.getRoomData().status;//i am going to use this as an indication of if game started but im pretty sure we need part 4 for this
	GetRoomStateRes.status = 1;

	reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(GetRoomStateRes);
	//reqRes.newNextHandler; i don know what to put

	return reqRes;
}