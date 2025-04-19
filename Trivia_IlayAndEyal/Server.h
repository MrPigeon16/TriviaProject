#pragma once
#include "Communicator.h"


class Server
{
public:
	Server();
	~Server();

	void run();

private:

	Communicator m_communicator;
	//m_handlerFactory
	//m_database
};

