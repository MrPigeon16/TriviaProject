#pragma once
#include "JsonRequestPacketDeserializer.h"
#include "IRequestHandler.h"
#include "JsonResponsePacketSerializer.h"
#include "RequestHandlerFactory.h"
#include "structsNdefines.h"

class IRequestHandler;
class RequestHandlerFactory;

class RoomAdminRequestHandler : public IRequestHandler
{
public:
	RoomAdminRequestHandler(RequestHandlerFactory& requestHandlerFactory, RoomManager& m_roomManager, LoggedUser user, Room& room);
	~RoomAdminRequestHandler();
	bool isRequestRelevant(RequestInfo req) const override;
	RequestResult handleRequest(RequestInfo info) override;

private:

	RequestResult closeRoom(RequestInfo info);
	RequestResult StartGame(RequestInfo info);
	RequestResult GetRoomState(RequestInfo info);

	//fields
	RequestHandlerFactory& m_handlerFactory;
	Room& m_room;
	LoggedUser m_user;
	RoomManager& m_roomManager;
};