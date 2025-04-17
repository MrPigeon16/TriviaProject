#pragma once
#pragma comment(lib, "Ws2_32.lib")
#include "IRequestHandler.h"
#include "WSAInitializer.h"
#include <iostream>
#include <WinSock2.h>
#include <map>
#include <string>
#include <exception>
#include <thread>
#include <chrono>



class Communicator
{
public:
	Communicator();
	~Communicator();

	void startHandleRequests();
	void handleNewClient(SOCKET clientSocket);
	//i dont lnow what this is for
	void bindAndListen();

private:
	std::map<SOCKET, IRequestHandler*> m_clients;
	SOCKET m_serverSocket;
	//i added the port here for now but we could also give it as an input if we want
	int m_port = 1234;
};

