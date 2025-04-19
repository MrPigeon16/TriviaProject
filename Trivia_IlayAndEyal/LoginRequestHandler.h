#pragma once
#include "JsonRequestPacketDeserializer.h"
#include "IRequestHandler.h"
#include "JsonResponsePacketSerializer.h"



class LoginRequestHandler  : public IRequestHandler 
{
public:
	LoginRequestHandler();
	~LoginRequestHandler();
	bool isRequestRelevant(RequestInfo req) const override;
	RequestResult handleRequest(RequestInfo info) const override;	

private:

	RequestResult LoginHelper(RequestInfo info);
	RequestInfo signUpHelper(RequestResult info);


};