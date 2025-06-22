#pragma once
#include "JsonRequestPacketDeserializer.h"
#include "IRequestHandler.h"
#include "JsonResponsePacketSerializer.h"
#include "RequestHandlerFactory.h"
#include "structsNdefines.h"

class IRequestHandler;
class RequestHandlerFactory;

class MenuRequestHandler : public IRequestHandler
{
public:
	MenuRequestHandler(RequestHandlerFactory& requestHandlerFactory, LoggedUser user);
	~MenuRequestHandler();
	bool isRequestRelevant(RequestInfo req) const override;
	RequestResult handleRequest(RequestInfo info) override;

private:

	RequestResult Logout(RequestInfo info);
	RequestResult getRooms(RequestInfo info);
	RequestResult getPlayersInRoom(RequestInfo info);
	RequestResult getPersonalStats(RequestInfo info);
	RequestResult getHighScore(RequestInfo info);
	RequestResult joinRoom(RequestInfo info);
	RequestResult createRoom(RequestInfo info);
	RequestResult addQuestion(RequestInfo info);
	void exit();


	RequestHandlerFactory& m_handlerFactory;
	LoggedUser m_user;
};