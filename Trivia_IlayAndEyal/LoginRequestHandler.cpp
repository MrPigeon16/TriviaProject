#include "LoginRequestHandler.h"

LoginRequestHandler::LoginRequestHandler()
{
}

LoginRequestHandler::~LoginRequestHandler()
{
}

bool LoginRequestHandler::isRequestRelevant(RequestInfo req) const
{
	int code = req.messageCode;
	if (code == loginCode || code == signUpCode)
	{
		return true;
	}
	return false;
}

RequestResult LoginRequestHandler::handleRequest(RequestInfo info) const
{
	if (info.messageCode == loginCode)
	{
		RequestResult reqRes;
		LoginResponse logRes;
		
		logRes.status = 1;
		reqRes.buffer = JsonResponsePacketSerializer::serializeLoginResponse(logRes);
		//implement nextHanlder later
		
		return reqRes;
	}
	else if (info.messageCode == signUpCode)
	{
		RequestResult reqRes;
		SignupResponse signUpRes;

		signUpRes.status = 1;
		reqRes.buffer = JsonResponsePacketSerializer::serializeSignUpResponse(signUpRes);
		//implement nextHanlder later

		return reqRes;
	}
	else
	{
		RequestResult reqRes;
		ErrorResponse errRes;

		errRes.errMessage = "Theres an error in handle Request";
		reqRes.buffer = JsonResponsePacketSerializer::serializeErrorResponse(errRes);
		//implement nextHanlder later
		return reqRes;


	}
	return RequestResult();
}
