#pragma once
#include "JsonRequestPacketDeserializer.h"
#include "LoginManager.h"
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

private:

	LoginManager m_loginManager;
	IDatabase* m_database;
};