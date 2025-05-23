#include "GameRequestHandler.h"

GameRequestHandler::GameRequestHandler(RequestHandlerFactory& requestHandlerFactory, GameManager& gameManager, LoggedUser user, Game& game) :
	m_handlerFactory(requestHandlerFactory), m_gameManager(gameManager), m_user(user), m_game(game)
{
}

GameRequestHandler::~GameRequestHandler()
{
}

RequestResult GameRequestHandler::getQuestion(RequestInfo info)
{
	return RequestResult();
}

RequestResult GameRequestHandler::leaveGame(RequestInfo info)
{
	
}
