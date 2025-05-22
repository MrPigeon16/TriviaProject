#pragma once
#include "IRequestHandler.h"
//#include "LoginRequestHandler.h"
#include "RequestHandlerFactory.h"
#include "JsonRequestPacketDeserializer.h"
#include "JsonResponsePacketSerializer.h"
#include <iostream>
#include <WinSock2.h>
#include <ws2tcpip.h>
#include "WSAInitializer.h"
#include <map>
#include <string>
#include <exception>
#include <thread>
#include <chrono>
#include <string>

#pragma comment(lib, "ws2_32.lib")
#define SERVER_PORT 1234



class Communicator
{
public:
	Communicator(RequestHandlerFactory& handlerFactory);
	~Communicator();

	void startHandleRequests();
	void handleNewClient(SOCKET clientSocket);
	//i dont lnow what this is for :)
	void bindAndListen(int port);

private:
	std::map<SOCKET, IRequestHandler*> m_clients;
	SOCKET m_serverSocket;
	//i added the port here for now but we could also give it as an input if we want
	int m_port = 1234;
	char* recvInfoFromSocket(SOCKET soc, int recvAmout);
	int getMsgCode(SOCKET soc);
	int getMsgLength(SOCKET soc);
	int findLowNumber(int number);
	std::string getMsgContect(SOCKET socket,const int messageLen);
	WSAInitializer wsaInit;
	RequestHandlerFactory& m_requestHandler;
};

