#pragma once
#include "JsonRequestPacketDeserializer.h"
//#include "IRequestHandler" add with merge




class LoginRequestHandler  //: public IRequestHandler // <- in MTserver add with merge
{
public:
	virtual bool isRequestRelevant(RequestInfo req);
	virtual RequestResult handleRequest(RequestInfo info);	

private:

};