#pragma once
#include "Communicator.h"


class Server
{
public:
	Server(IDatabase* database);
	~Server();

	void run();

private:

	RequestHandlerFactory m_handlerFactory;
	Communicator m_communicator;
	IDatabase* m_database;
};

