#pragma once
#include "JsonRequestPacketDeserializer.h"
#include "LoginManager.h"
#include "IDatabase.h"
#include "LoginRequestHandler.h"

class LoginRequestHandler;

class RequestHandlerFactory
{
public:
	RequestHandlerFactory(IDatabase* database);
	~RequestHandlerFactory();
	
	LoginRequestHandler* creatLoginRequestHandler();
	LoginManager& getLoginManager();

private:

	LoginManager m_loginManager;
	IDatabase* m_database;
};