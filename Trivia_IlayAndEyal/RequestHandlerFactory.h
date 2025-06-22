#pragma once
#include "JsonRequestPacketDeserializer.h"
#include "JsonResponsePacketSerializer.h"
#include "LoginManager.h"
#include "StatisticsManager.h"
#include "IDatabase.h"
#include "LoginRequestHandler.h"
#include "MenuRequestHandler.h"
#include "GameRequestHandler.h"
#include "RoomManager.h"
#include "IRequestHandler.h"
#include "RoomMemberRequestHandler.h"
#include "RoomAdminRequestHandler.h"
#include "GameManager.h"




class MenuRequestHandler;
class LoginRequestHandler;
class RoomAdminRequestHandler;
class RoomMemberRequestHandler;
class GameRequestHandler;



class RequestHandlerFactory
{
public:
	RequestHandlerFactory(IDatabase* database);
	~RequestHandlerFactory();
	
	LoginRequestHandler* creatLoginRequestHandler();
	MenuRequestHandler* creatMenuRequestHandler(LoggedUser user);
	RoomAdminRequestHandler* createRoomAdminRequestHandler(LoggedUser user, Room& room);
	RoomMemberRequestHandler* createRoomMemberRequestHandler(LoggedUser user, Room& room);
	GameRequestHandler* createGameRequestHandler(LoggedUser user, Game& game);
	LoginManager& getLoginManager();
	RoomManager& getRoomManager();
	GameManager& getGameManager();
	StatisticsManager& getStatisticsManager();
	void addQuestion(string question, string ans1, string ans2, string ans3, string correctAns);

private:

	LoginManager m_loginManager;
	RoomManager m_roomManager;
	IDatabase* m_database;
	StatisticsManager m_statisticsManager;
	GameManager m_gameManager;

};