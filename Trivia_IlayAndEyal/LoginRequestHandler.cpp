#include "LoginRequestHandler.h"
#include "RequestHandlerFactory.h"


LoginRequestHandler::LoginRequestHandler(RequestHandlerFactory& requestHandlerFactory, LoginManager& m_loginManager) : m_handlerFactory(requestHandlerFactory), m_loginManager(m_loginManager)
{
}

LoginRequestHandler::~LoginRequestHandler()
{
}

bool LoginRequestHandler::isRequestRelevant(RequestInfo req) const
{
	int code = req.messageCode;
	if (code == LOGIN_REQUEST_CODE || code == SIGN_UP_REQUEST_CODE || code == EXIT_CLIENT_REQUEST_CODE)
	{
		return true;
	}
	return false;
}

RequestResult LoginRequestHandler::handleRequest(RequestInfo info)
{
	if (info.messageCode == LOGIN_REQUEST_CODE)
	{
		return login(info);
	}
	else if (info.messageCode == SIGN_UP_REQUEST_CODE)
	{
		return signup(info);
	}
	else if (info.messageCode == EXIT_CLIENT_REQUEST_CODE)
	{
		exit();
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

RequestResult LoginRequestHandler::login(RequestInfo info) const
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

RequestResult LoginRequestHandler::signup(RequestInfo info) const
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

void LoginRequestHandler::exit() const
{
	throw "Player exiting";
}

