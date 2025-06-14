#pragma once
#include "JsonRequestPacketDeserializer.h"
#include "IRequestHandler.h"
#include "JsonResponsePacketSerializer.h"
#include "RequestHandlerFactory.h"
#include "MenuRequestHandler.h"
#include "structsNdefines.h"

class RequestHandlerFactory;

class LoginRequestHandler  : public IRequestHandler 
{
public:
	LoginRequestHandler(RequestHandlerFactory& requestHandlerFactory, LoginManager& m_loginManager);
	~LoginRequestHandler();
	bool isRequestRelevant(RequestInfo req) const override;
	RequestResult handleRequest(RequestInfo info) override;	

private:

	RequestResult login(RequestInfo info) const;
	RequestResult signup(RequestInfo info) const;
	void exit() const;
	

	RequestHandlerFactory& m_handlerFactory;
	LoginManager& m_loginManager;
};