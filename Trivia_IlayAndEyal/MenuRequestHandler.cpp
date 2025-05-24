#include "MenuRequestHandler.h"


MenuRequestHandler::MenuRequestHandler(RequestHandlerFactory& requestHandlerFactory, LoggedUser user)
	: m_handlerFactory(requestHandlerFactory), m_user(user)
{
}

MenuRequestHandler::~MenuRequestHandler()
{
}

bool MenuRequestHandler::isRequestRelevant(RequestInfo req) const
{
	int code = req.messageCode;
	//need to add checks waiting for codes
	if (code == LOGOUT_REQUEST_CODE || code == GET_ROOMS_REQUEST_CODE|| code == GET_PLAYERS_RESPONSE_CODE|| code == GET_HIGHSCORE_RESPONSE_CODE|| code == GET_PERSONAL_STATISTICS_REQUEST_CODE|| code == JOIN_ROOM_REQUEST_CODE|| code == CREATE_ROOM_REQUEST_CODE)
	{
		return true;
	}
	return false;
}

RequestResult MenuRequestHandler::handleRequest(RequestInfo info)
{
	int code = info.messageCode;
	if (isRequestRelevant(info))
	{
		switch (code)
		{
		case LOGOUT_REQUEST_CODE:
			return Logout(info);
		case GET_ROOMS_REQUEST_CODE:
			return getRooms(info);
		case GET_PLAYERS_REQUEST_CODE:
			return getPlayersInRoom(info);
		case GET_HIGHSCORE_REQUEST_CODE:
			return getHighScore(info);
		case GET_PERSONAL_STATISTICS_REQUEST_CODE:
			return getPersonalStats(info);
		case JOIN_ROOM_REQUEST_CODE:
			return joinRoom(info);
		case CREATE_ROOM_REQUEST_CODE:
			return createRoom(info);
		default:
			cout << "ERROR: MenuRequestHandler::handleRequest bad code" << endl;
		}
	}
	else
	{
		//ErrorResponse err;
		//err.errMessage = "HanderRequest: Error!, You're Request isn't relevent";
		//return err;
	}

}



RequestResult MenuRequestHandler::Logout(RequestInfo info)
{
	RequestResult reqRes;
	LogoutResponse logoutRes;

	logoutRes.status = 1;
	m_handlerFactory.getLoginManager().logout(m_user.getUsername());

	reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(logoutRes);
	reqRes.newNextHandler = m_handlerFactory.creatLoginRequestHandler();


	return reqRes;
}

RequestResult MenuRequestHandler::getRooms(RequestInfo info)
{
	RequestResult reqRes;
	GetRoomsResponse getRoomsRes;

	getRoomsRes.status = 1;
	getRoomsRes.rooms = m_handlerFactory.getRoomManager().getRooms();


	reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(getRoomsRes);
	//reqRes.newNextHandler; i don know what to put


	return reqRes;
}

RequestResult MenuRequestHandler::getPlayersInRoom(RequestInfo info)
{
	RequestResult reqRes;
	GetPlayersInRoomResponse playersInRoomRes;

	GetPlayersInRoomRequest playersInRoomReq = JsonRequestPacketDeserializer::deserializeGetPlayersInRoomRequest(info.messageContenct);


	playersInRoomRes.players = m_handlerFactory.getRoomManager().getRoom(playersInRoomReq.roomId).getAllUsers();
	reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(playersInRoomRes);



	return reqRes;
}

RequestResult MenuRequestHandler::getPersonalStats(RequestInfo info)
{
	RequestResult reqRes;
	GetPersonalStatsResponse personalStatsRes;

	personalStatsRes.status = 1;
	personalStatsRes.statistics = m_handlerFactory.getStatisticsManager().getUserStatistics(m_user.getUsername());
	reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(personalStatsRes);


	return reqRes;
}

RequestResult MenuRequestHandler::getHighScore(RequestInfo info)
{
	RequestResult reqRes;
	GetHighScoreResponse highScoreRes;

	highScoreRes.status = 1;
	highScoreRes.statistics = m_handlerFactory.getStatisticsManager().getHighScores();
	reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(highScoreRes);


	return reqRes;
}

RequestResult MenuRequestHandler::joinRoom(RequestInfo info)
{
	RequestResult reqRes;
	JoinRoomResponse joinRoomRes;

	JoinRoomRequest joinRoomReq = JsonRequestPacketDeserializer::deserializeJoinRoomRequest(info.messageContenct);

	Room jroom = m_handlerFactory.getRoomManager().getRoom(joinRoomReq.roomId);

	joinRoomRes.status = 1;
	reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(joinRoomRes);
	//reqRes.newNextHandler; i don know what to put here
	//or what to do with the room that is returned from join room

	return reqRes;
}

RequestResult MenuRequestHandler::createRoom(RequestInfo info)
{
	RequestResult reqRes;
	CreateRoomResponse createRoomRes;

	CreateRoomRequest createRoomReq = JsonRequestPacketDeserializer::deserializeCreateRoomRequest(info.messageContenct);

	m_handlerFactory.getRoomManager().createRoom(m_user, createRoomReq);

	createRoomRes.status = 1;
	reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(createRoomRes);
	//reqRes.newNextHandler; i don know what to put


	return reqRes;
}


