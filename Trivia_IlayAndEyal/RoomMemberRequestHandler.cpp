#include "RoomMemberRequestHandler.h"

RoomMemberRequestHandler::RoomMemberRequestHandler(RequestHandlerFactory& requestHandlerFactory, RoomManager& roomManager, LoggedUser user, Room& room)
	: m_handlerFactory(requestHandlerFactory), m_roomManager(roomManager), m_user(user), m_room(room)
{
	/*
	m_waitThread = std::thread([this]() {
		m_room.waitForGameStart();
		std::cout << "[INFO] Game started for " << m_user.getUsername() << std::endl;
		m_gameStarted = true;
		});
	*/
}

RoomMemberRequestHandler::~RoomMemberRequestHandler()
{
	/*
	if (m_waitThread.joinable())
	{
		m_waitThread.join();
	}
	*/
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
		return RequestResult();
	}


}


RequestResult RoomMemberRequestHandler::leaveRoom(RequestInfo info)
{
	RequestResult reqRes;
	LeaveRoomResponse leaveRoomsRes;

	m_room.removeUser(m_user);
	if (this->m_room.getUsers().size() == 0)
	{
		m_roomManager.deleteRoom(m_room.getRoomData().id);
	}
	leaveRoomsRes.status = 1;


	reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(leaveRoomsRes);
	reqRes.newNextHandler = m_handlerFactory.creatMenuRequestHandler(m_user);


	return reqRes;
}

	


/*
RequestResult RoomMemberRequestHandler::StartGame(RequestInfo info)
{
	return RequestResult();
}
*/
RequestResult RoomMemberRequestHandler::GetRoomState(RequestInfo info)
{
	RequestResult reqRes;
	GetRoomStateResponse GetRoomStateRes;

	if (this->m_roomManager.roomExits(this->m_room.m_metadata.id))
	{
		GetRoomStateRes.questionCount = m_room.getRoomData().numOfQustionInGame;
		GetRoomStateRes.players = m_room.getAllUsers();
		GetRoomStateRes.hasGameBegun = this->m_roomManager.getRoomState(this->m_room.getRoomData().id);
		GetRoomStateRes.status = 1;

		reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(GetRoomStateRes);

		if (GetRoomStateRes.hasGameBegun)
		{
			reqRes.newNextHandler = m_handlerFactory.createGameRequestHandler(m_user, m_handlerFactory.getGameManager().getGame(m_room.getRoomData().status));


		}
		else
		{
			reqRes.newNextHandler = this->m_handlerFactory.createRoomMemberRequestHandler(m_user, m_room);
		}
	}
	else
	{
		GetRoomStateRes.status = ROOM_IS_CLOSING;
		GetRoomStateRes.questionCount = 0;
		GetRoomStateRes.players = {};
		GetRoomStateRes.hasGameBegun = false;

		reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(GetRoomStateRes);
		reqRes.newNextHandler = m_handlerFactory.creatMenuRequestHandler(m_user);
	}

	return reqRes;
}