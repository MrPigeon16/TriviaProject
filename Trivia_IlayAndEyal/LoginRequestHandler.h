#pragma once
#include "JsonRequestPacketDeserializer.h"
#include "IRequestHandler.h"
#include "JsonResponsePacketSerializer.h"
#include "RequestHandlerFactory.h"
#include "MenuRequestHandler.h"

class RequestHandlerFactory;

class LoginRequestHandler  : public IRequestHandler 
{
public:
	LoginRequestHandler(RequestHandlerFactory& requestHandlerFactory);
	~LoginRequestHandler();
	bool isRequestRelevant(RequestInfo req) const override;
	RequestResult handleRequest(RequestInfo info) const override;	

private:

	RequestResult LoginHelper(RequestInfo info);
	RequestInfo signUpHelper(RequestResult info);

	RequestHandlerFactory& m_handlerFactory;
};