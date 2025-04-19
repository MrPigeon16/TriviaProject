#include "LoginRequestHandler.h"


LoginRequestHandler::LoginRequestHandler(RequestHandlerFactory& requestHandlerFactory) : m_handlerFactory(requestHandlerFactory)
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

		//here we need to parse the buffer and get the username and password
		string password;
		string username;

		bool res = m_handlerFactory.getLoginManager().login(username, password);
		if (!res)
		{
			reqRes.buffer = JsonResponsePacketSerializer::serializeLoginResponse(logRes);
			reqRes.newNextHandler = m_handlerFactory.creatLoginRequestHandler();
		}
		
		logRes.status = 1;
		reqRes.buffer = JsonResponsePacketSerializer::serializeLoginResponse(logRes);
		//next handler should be MenuRequstHandler
		
		return reqRes;
	}
	else if (info.messageCode == signUpCode)
	{
		RequestResult reqRes;
		SignupResponse signUpRes;

		//here we need to parse the buffer and get the username and password and email
		string password;
		string username;
		string email;

		bool res = m_handlerFactory.getLoginManager().signup(username, password, email);
		if (!res)
		{
			reqRes.buffer = JsonResponsePacketSerializer::serializeSignUpResponse(signUpRes);
			reqRes.newNextHandler = m_handlerFactory.creatLoginRequestHandler();
		}

		signUpRes.status = 1;
		reqRes.buffer = JsonResponsePacketSerializer::serializeSignUpResponse(signUpRes);
		//next handler should be MenuRequstHandler

		return reqRes;
	}
	else
	{
		RequestResult reqRes;
		ErrorResponse errRes;

		errRes.errMessage = "Theres an error in handle Request";
		reqRes.buffer = JsonResponsePacketSerializer::serializeErrorResponse(errRes);
		reqRes.newNextHandler = nullptr;
		return reqRes;


	}
	return RequestResult();
}
