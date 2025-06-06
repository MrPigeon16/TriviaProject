#include "RoomAdminRequestHandler.h"

RoomAdminRequestHandler::RoomAdminRequestHandler(RequestHandlerFactory& requestHandlerFactory, RoomManager& roomManager, LoggedUser user, Room& room)
	: m_handlerFactory(requestHandlerFactory), m_roomManager(roomManager), m_user(user), m_room(room)
{
}

RoomAdminRequestHandler::~RoomAdminRequestHandler()
{
}

bool RoomAdminRequestHandler::isRequestRelevant(RequestInfo req) const
{
	int code = req.messageCode;
	//need to add checks waiting for codes
	if (code == START_GAME_REQUEST_CODE || code == CLOSE_ROOM_REQUEST_CODE || code == GET_ROOM_STATE_REQUEST_CODE)
	{
		return true;
	}
	return false;
}

RequestResult RoomAdminRequestHandler::handleRequest(RequestInfo info)
{
	int code = info.messageCode;
	switch (code)
	{
	case CLOSE_ROOM_REQUEST_CODE:
		return closeRoom(info);
	case START_GAME_REQUEST_CODE:
		return StartGame(info);
	case GET_ROOM_STATE_REQUEST_CODE:
		return GetRoomState(info);
	default:
		cout << "ERROR: RoomMemberRequestHandler::handleRequest bad code" << endl;
		return RequestResult();
	}
}



RequestResult RoomAdminRequestHandler::closeRoom(RequestInfo info)
{
	RequestResult reqRes;
	CloseRoomResponse closeRoomRes;
	
	this->m_room.removeUser(this->m_user);
	m_roomManager.deleteRoom(m_room.getRoomData().id);
	closeRoomRes.status = 1;

	reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(closeRoomRes);
	reqRes.newNextHandler = m_handlerFactory.creatMenuRequestHandler(m_user);

	return reqRes;
}

RequestResult RoomAdminRequestHandler::StartGame(RequestInfo info)
{
	RequestResult reqRes;
	StartGameResponse startGameRes;

	Game& newGame = m_handlerFactory.getGameManager().createGame(m_room);
	m_room.changeState(newGame.getGameId()); //here im changing the 


	startGameRes.status = 1;

	reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(startGameRes);
	reqRes.newNextHandler = m_handlerFactory.createGameRequestHandler(m_user, newGame);

	return reqRes;
}

RequestResult RoomAdminRequestHandler::GetRoomState(RequestInfo info)
{
	RequestResult reqRes;
	GetRoomStateResponse GetRoomStateRes;


	GetRoomStateRes.questionCount = m_room.getRoomData().numOfQustionInGame; //  this might need to be questions left count but im not sure
	GetRoomStateRes.players = m_room.getAllUsers();
	GetRoomStateRes.hasGameBegun = m_room.getRoomData().status; // i am going to use this as an indication of if game started but im pretty sure we need part 4 for this
	GetRoomStateRes.status = 1;

	reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(GetRoomStateRes);
	reqRes.newNextHandler = m_handlerFactory.createRoomAdminRequestHandler(m_user, m_room);

	return reqRes;
}
