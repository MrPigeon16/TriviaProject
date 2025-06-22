#include "RequestHandlerFactory.h"

RequestHandlerFactory::RequestHandlerFactory(IDatabase* database) : m_database(database), m_loginManager(database), m_statisticsManager(database), m_gameManager(database)
{
}

RequestHandlerFactory::~RequestHandlerFactory()
{
}

//im not sure if this is the correct way to do it im just guessing because of the xml
LoginRequestHandler* RequestHandlerFactory::creatLoginRequestHandler()
{
	LoginRequestHandler* newHandler = new LoginRequestHandler(*this, this->m_loginManager);
	return newHandler;
}

MenuRequestHandler* RequestHandlerFactory::creatMenuRequestHandler(LoggedUser user)
{
	MenuRequestHandler* newHandler = new MenuRequestHandler(*this, user);
	return newHandler;
}

RoomAdminRequestHandler* RequestHandlerFactory::createRoomAdminRequestHandler(LoggedUser user, Room& room)
{
	RoomAdminRequestHandler* newHandler = new RoomAdminRequestHandler(*this, m_roomManager, user, room);
	return newHandler;
}

RoomMemberRequestHandler* RequestHandlerFactory::createRoomMemberRequestHandler(LoggedUser user, Room& room)
{
	RoomMemberRequestHandler* newHandler = new RoomMemberRequestHandler(*this, m_roomManager, user, room);
	return newHandler;
}

GameRequestHandler* RequestHandlerFactory::createGameRequestHandler(LoggedUser user, Game& game)
{
	GameRequestHandler* newHandler = new GameRequestHandler(*this, m_gameManager, user, game);
	return newHandler;
}

LoginManager& RequestHandlerFactory::getLoginManager()
{
	return m_loginManager;
}

RoomManager& RequestHandlerFactory::getRoomManager()
{
	return m_roomManager;
}

GameManager& RequestHandlerFactory::getGameManager()
{
	return m_gameManager;
}

StatisticsManager& RequestHandlerFactory::getStatisticsManager()
{
	return  m_statisticsManager;
}

void RequestHandlerFactory::addQuestion(string question, string ans1, string ans2, string ans3, string correctAns)
{
	m_database->AddQuestion(question, ans1, ans2, ans3, correctAns);
}
