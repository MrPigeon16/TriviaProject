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
	if (code == LOGIN_RESPONSE_CODE || code == SIGNUP_RESPOSE_CODE)
	{
		return true;
	}
	return false;
}

RequestResult LoginRequestHandler::handleRequest(RequestInfo info) const
{
	if (info.messageCode == LOGIN_RESPONSE_CODE)
	{
		RequestResult reqRes;
		LoginResponse logRes;

		loginRequest loginReq = JsonRequestPacketDeserializer::deserializerLoginRequest(info.messageContenct);

		bool res = m_handlerFactory.getLoginManager().login(loginReq.username, loginReq.password);
		if (!res)
		{
			logRes.status = 0;
			reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(logRes);
			reqRes.newNextHandler = m_handlerFactory.creatLoginRequestHandler();
			return reqRes;
		}
		
		logRes.status = 1;
		reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(logRes);
		LoggedUser newUser(loginReq.username);
		reqRes.newNextHandler = m_handlerFactory.creatMenuRequestHandler(newUser);
		
		return reqRes;
	}
	else if (info.messageCode == SIGNUP_RESPOSE_CODE)
	{
		RequestResult reqRes;
		SignupResponse signUpRes;

		signUpRequest signUpReq = JsonRequestPacketDeserializer::deserializerSignupRequest(info.messageContenct);

		bool res = m_handlerFactory.getLoginManager().signup(signUpReq.username, signUpReq.password, signUpReq.mail);
		if (!res)
		{
			signUpRes.status = 0;
			reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(signUpRes);
			reqRes.newNextHandler = m_handlerFactory.creatLoginRequestHandler();
			return reqRes;
		}

		signUpRes.status = 1;
		reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(signUpRes);
		LoggedUser newUser(signUpReq.username);
		reqRes.newNextHandler = m_handlerFactory.creatMenuRequestHandler(newUser);

		return reqRes;
	}
	else
	{
		RequestResult reqRes;
		ErrorResponse errRes;

		errRes.errMessage = "Theres an error in handle Request";
		reqRes.buffer = JsonResponsePacketSerializer::serializeResponse(errRes);
		reqRes.newNextHandler = nullptr;
		return reqRes;


	}
	return RequestResult();
}
