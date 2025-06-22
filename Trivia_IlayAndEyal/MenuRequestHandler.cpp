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
	if (code == LOGOUT_REQUEST_CODE || code == EXIT_CLIENT_REQUEST_CODE || code == GET_ROOMS_REQUEST_CODE || code == GET_USERS_IN_ROOM_REQUEST_CODE || code == GET_HIGHSCORE_REQUEST_CODE || code == GET_PERSONAL_STATISTICS_REQUEST_CODE|| code == JOIN_ROOM_REQUEST_CODE || code == CREATE_ROOM_REQUEST_CODE || code == EXIT_CLIENT_REQUEST_CODE || code == ADD_QUESTION_REQUEST_CODE)
	{
		return true;
	}
	return false;
}

RequestResult MenuRequestHandler::handleRequest(RequestInfo info)
{
	if (isRequestRelevant(info))
	{
		switch (info.messageCode)
		{
		case LOGOUT_REQUEST_CODE:
			return Logout(info);
		case GET_ROOMS_REQUEST_CODE:
			return getRooms(info);
		case GET_USERS_IN_ROOM_REQUEST_CODE:
			return getPlayersInRoom(info);
		case GET_HIGHSCORE_REQUEST_CODE:
			return getHighScore(info);
		case GET_PERSONAL_STATISTICS_REQUEST_CODE:
			return getPersonalStats(info);
		case JOIN_ROOM_REQUEST_CODE:
			return joinRoom(info);
		case CREATE_ROOM_REQUEST_CODE:
			return createRoom(info);
		case ADD_QUESTION_REQUEST_CODE:
			return addQuestion(info);
		case EXIT_CLIENT_REQUEST_CODE:
			exit();
		default:
			cout << "ERROR: MenuRequestHandler::handleRequest bad code" << endl;
			return RequestResult();
		}
	}
	else
	{
		throw "MenuRequestHandler: not relvent code";
	}
}



RequestResult MenuRequestHandler::Logout(RequestInfo info)
{
	RequestResult reqRes;
	LogoutResponse logoutRes;


	m_handlerFactory.getLoginManager().logout(m_user.getUsername());
	logoutRes.status = 1;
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
	
	reqRes.newNextHandler = this->m_handlerFactory.creatMenuRequestHandler(LoggedUser(this->m_user));


	return reqRes;
}

RequestResult MenuRequestHandler::getPlayersInRoom(RequestInfo info)
{
	RequestResult reqRes;
	GetPlayersInRoomResponse playersInRoomRes;

	GetPlayersInRoomRequest playersInRoomReq = JsonRequestPacketDeserializer::deserializeGetPlayersInRoomRequest(info.messageContenct);


	playersInRoomRes.players = m_handlerFactory.getRoomManager().getRoom(playersInRoomReq.roomId).getAllUsers();
	reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(playersInRoomRes);
	reqRes.newNextHandler = this->m_handlerFactory.creatMenuRequestHandler(LoggedUser(this->m_user));


	return reqRes;
}

RequestResult MenuRequestHandler::getPersonalStats(RequestInfo info)
{
	RequestResult reqRes;
	GetPersonalStatsResponse personalStatsRes;

	personalStatsRes.status = 1;
	personalStatsRes.statistics = m_handlerFactory.getStatisticsManager().getUserStatistics(m_user.getUsername());
	reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(personalStatsRes);
	reqRes.newNextHandler = this->m_handlerFactory.creatMenuRequestHandler(LoggedUser(this->m_user));

	return reqRes;
}

RequestResult MenuRequestHandler::getHighScore(RequestInfo info)
{
	RequestResult reqRes;
	GetHighScoreResponse highScoreRes;

	highScoreRes.status = 1;
	highScoreRes.statistics = m_handlerFactory.getStatisticsManager().getHighScores();
	reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(highScoreRes);
	reqRes.newNextHandler = this->m_handlerFactory.creatMenuRequestHandler(LoggedUser(this->m_user));

	return reqRes;
}

RequestResult MenuRequestHandler::joinRoom(RequestInfo info)
{
	RequestResult reqRes;
	JoinRoomResponse joinRoomRes;

	JoinRoomRequest joinRoomReq = JsonRequestPacketDeserializer::deserializeJoinRoomRequest(info.messageContenct);
	
	unsigned int maxPlayers = this->m_handlerFactory.getRoomManager().getRoom(joinRoomReq.roomId).m_metadata.maxPlayers;
	if (maxPlayers != this->m_handlerFactory.getRoomManager().getRoom(joinRoomReq.roomId).getUsers().size())
	{
		Room& jroom = m_handlerFactory.getRoomManager().getRoom(joinRoomReq.roomId);
		jroom.addUser(this->m_user);

		joinRoomRes.status = 1;
		reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(joinRoomRes);
		reqRes.newNextHandler = this->m_handlerFactory.createRoomMemberRequestHandler(LoggedUser(this->m_user), jroom);
	}
	else
	{
		joinRoomRes.status = 0;
		reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(joinRoomRes);
		reqRes.newNextHandler = this->m_handlerFactory.creatMenuRequestHandler(this->m_user);
	}

	return reqRes;
}

RequestResult MenuRequestHandler::createRoom(RequestInfo info)
{
	RequestResult reqRes;
	CreateRoomResponse createRoomRes;

	CreateRoomRequest createRoomReq = JsonRequestPacketDeserializer::deserializeCreateRoomRequest(info.messageContenct);
	
	
	Room& newRoom = this->m_handlerFactory.getRoomManager().createRoom(this->m_user,createRoomReq);

	createRoomRes.status = 1;
	reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(createRoomRes);
	reqRes.newNextHandler = m_handlerFactory.createRoomAdminRequestHandler(m_user, newRoom);

	return reqRes;
}

RequestResult MenuRequestHandler::addQuestion(RequestInfo info)
{
	RequestResult reqRes;
	SubmitQuestionResponse submitQuestionRes;

	SubmitQuestionRequest submitQuestionReq = JsonRequestPacketDeserializer::deserializeSubmitQuestionRequest(info.messageContenct);
	m_handlerFactory.addQuestion(submitQuestionReq.question, submitQuestionReq.ans1, submitQuestionReq.ans2, submitQuestionReq.ans3, submitQuestionReq.correctAns);

	submitQuestionRes.status = 1;
	reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(submitQuestionRes);
	reqRes.newNextHandler = this->m_handlerFactory.creatMenuRequestHandler(this->m_user);

	return reqRes;
}

void MenuRequestHandler::exit()
{
	this->m_handlerFactory.getLoginManager().logout(this->m_user.getUsername());
	throw "User exit";
}
