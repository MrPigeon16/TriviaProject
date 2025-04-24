#pragma once
#include "JsonRequestPacketDeserializer.h"
#include "LoginManager.h"
#include "StatisticsManager.h"
#include "IDatabase.h"
#include "LoginRequestHandler.h"
#include "MenuRequestHandler.h"

class MenuRequestHandler;
class LoginRequestHandler;

class RequestHandlerFactory
{
public:
	RequestHandlerFactory(IDatabase* database);
	~RequestHandlerFactory();
	
	LoginRequestHandler* creatLoginRequestHandler();
	MenuRequestHandler* creatMenuRequestHandler(LoggedUser user);
	LoginManager& getLoginManager();
	StatisticsManager& getStatisticsManager();

private:

	LoginManager m_loginManager;
	IDatabase* m_database;
	StatisticsManager m_statisticsManager;
};