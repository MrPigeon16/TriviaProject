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

/*
RequestResult RoomMemberRequestHandler::StartGame(RequestInfo info)
{
	return RequestResult();
}
*/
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

RequestResult RoomMemberRequestHandler::GetRoomState(RequestInfo info)
{
	RequestResult reqRes;
	GetRoomStateResponse GetRoomStateRes;


	GetRoomStateRes.questionCount = m_room.getRoomData().numOfQustionInGame; //  this might need to be questions left count but im not sure
	GetRoomStateRes.players = m_room.getAllUsers();
	//status = 0 - game hasnt started
	//status = -1 - room closing
	//status = anyhting else game started
	if (m_room.getRoomData().status == -1)
	{
		GetRoomStateRes.status = -1;
		GetRoomStateRes.hasGameBegun = 0;
	}
	else
	{
		GetRoomStateRes.hasGameBegun = m_room.getRoomData().status;//i am going to use this as an indication of if game started but im pretty sure we need part 4 for this
		GetRoomStateRes.status = 1;
	}


	reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(GetRoomStateRes);

	if (m_room.getRoomData().status)
	{
		reqRes.newNextHandler = m_handlerFactory.createGameRequestHandler(m_user, m_handlerFactory.getGameManager().getGame(m_room.getRoomData().status));
	}
	else
	{
		reqRes.newNextHandler = m_handlerFactory.createRoomMemberRequestHandler(m_user, m_room);
	}
	

	return reqRes;
}
