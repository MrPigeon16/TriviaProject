#pragma once
#include "JsonRequestPacketDeserializer.h"
#include "IRequestHandler.h"
#include "JsonResponsePacketSerializer.h"
#include "RequestHandlerFactory.h"
#include "structsNdefines.h"

class IRequestHandler;
class RequestHandlerFactory;

class RoomMemberRequestHandler : public IRequestHandler
{
public:
	RoomMemberRequestHandler(RequestHandlerFactory& requestHandlerFactory, RoomManager& roomManager, LoggedUser user, Room& room);
	~RoomMemberRequestHandler();
	bool isRequestRelevant(RequestInfo req) const override;
	RequestResult handleRequest(RequestInfo info) override;

	//RequestResult StartGame(RequestInfo info);
private:

	RequestResult leaveRoom(RequestInfo info);
	RequestResult GetRoomState(RequestInfo info);
	//void startGame();

	//bool m_gameStarted = false;
	//std::thread m_waitThread;

	//fields
	RequestHandlerFactory& m_handlerFactory;
	Room& m_room;
	LoggedUser m_user;
	RoomManager& m_roomManager;
};