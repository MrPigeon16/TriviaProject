#include "MenuRequestHandler.h"

MenuRequestHandler::MenuRequestHandler(RequestHandlerFactory& requestHandlerFactory, LoggedUser user) : m_handlerFactory(requestHandlerFactory), m_users(user)
{
}

MenuRequestHandler::~MenuRequestHandler()
{
}

bool MenuRequestHandler::isRequestRelevant(RequestInfo req) const
{
	int code = req.messageCode;
	//need to add checks waiting for codes
	if (false)
	{
		return true;
	}
	return false;
}

RequestResult MenuRequestHandler::handleRequest(RequestInfo info) const
{
	return RequestResult();
}
