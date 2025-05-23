#pragma once
#include "JsonRequestPacketDeserializer.h"
#include "IRequestHandler.h"
#include "JsonResponsePacketSerializer.h"
#include "RequestHandlerFactory.h"
#include "structsNdefines.h"

class IRequestHandler;
class RequestHandlerFactory;

class GameRequestHandler : public IRequestHandler
{
public:
	GameRequestHandler(RequestHandlerFactory& requestHandlerFactory, GameManager& gameManager, LoggedUser user, Game& game);
	~GameRequestHandler();
	bool isRequestRelevant(RequestInfo req) const override;
	RequestResult handleRequest(RequestInfo info) override;

private:

	RequestResult getQuestion(RequestInfo info);
	RequestResult submitAnswer(RequestInfo info);
	RequestResult getGameResult(RequestInfo info);
	RequestResult leaveGame(RequestInfo info);


	//fields
	RequestHandlerFactory& m_handlerFactory;
	Game& m_game;
	LoggedUser m_user;
	GameManager m_gameManager;
};