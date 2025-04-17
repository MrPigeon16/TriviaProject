#include "Server.h"

Server::Server()
{
}

Server::~Server()
{
}

void Server::run()
{
	std::thread t(&Communicator::startHandleRequests, m_communicator);
	t.detach();

	while (true)
	{
		std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	}

}
