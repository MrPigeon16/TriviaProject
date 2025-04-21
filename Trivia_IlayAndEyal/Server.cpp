#include "Server.h"

Server::Server(IDatabase* database) : m_handlerFactory(database), m_communicator(m_handlerFactory), m_database(database)
{
}

Server::~Server()
{
}

void Server::run()
{
	std::thread t(&Communicator::startHandleRequests, m_communicator);
	t.detach();

    std::string exitCommand;
    std::cout << "Server started. Type EXIT to shut down." << std::endl;

	while (true)
	{

        std::getline(std::cin, exitCommand);

        if (exitCommand == "EXIT")
        {
            std::cout << "Shutting down server." << std::endl;
            //end run function
            break;
        }
        else
        {
            std::cout << "Unknown command: " << exitCommand << std::endl;
            std::cout << "Type EXIT to shut down." << std::endl;
        }

	}
}
