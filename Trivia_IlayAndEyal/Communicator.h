#pragma once
#pragma comment(lib, "Ws2_32.lib")
#include "IRequestHandler.h"
#include "WSAInitializer.h"
#include "JsonRequestPacketDeserializer.h"
#include "JsonResponsePacketSerializer.h"
#include <iostream>
#include <WinSock2.h>
#include <map>
#include <string>
#include <exception>
#include <thread>
#include <chrono>
#include <string>



class Communicator
{
public:
	Communicator();
	~Communicator();

	void startHandleRequests();
	void handleNewClient(SOCKET clientSocket);
	//i dont lnow what this is for :)
	void bindAndListen();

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
};

