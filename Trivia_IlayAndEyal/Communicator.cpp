	#include "Communicator.h"

Communicator::Communicator(RequestHandlerFactory& handlerFactory) : m_requestHandler(handlerFactory)
{
	WSAInitializer wsaInit;
	try
	{
		// this server use TCP. that why SOCK_STREAM & IPPROTO_TCP
		// if the server use UDP we will use: SOCK_DGRAM & IPPROTO_UDP
		m_serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

		if (m_serverSocket == INVALID_SOCKET)
		{
			throw std::exception(__FUNCTION__ " - socket");
		}
	}
	catch (const std::exception& e) 
	{
		std::cout << "Error occured: " << e.what() << std::endl;
	}

}

Communicator::~Communicator()
{
	try
	{
		// the only use of the destructor should be for freeing 
		// resources that was allocated in the constructor
		closesocket(m_serverSocket);
	}
	catch (...) {}
}

void Communicator::startHandleRequests()
{
	

	struct sockaddr_in sa = { 0 };

	sa.sin_port = htons(m_port); // port that server will listen for
	sa.sin_family = AF_INET;   // must be AF_INET
	sa.sin_addr.s_addr = INADDR_ANY;    // when there are few ip's for the machine. We will use always "INADDR_ANY"

	try
	{
		// Connects between the socket and the configuration (port and etc..)
		if (::bind(m_serverSocket, (struct sockaddr*)&sa, sizeof(sa)) == SOCKET_ERROR)
			throw std::exception(__FUNCTION__ " - bind");

		// Start listening for incoming requests of clients
		if (listen(m_serverSocket, SOMAXCONN) == SOCKET_ERROR)
			throw std::exception(__FUNCTION__ " - listen");
		std::cout << "Listening on port " << m_port << std::endl;
		
	}
	catch (const std::exception& e)
	{
		cout << e.what() << endl;
	}



	while (true)
	{
		// this accepts the client and create a specific socket from server to this client
		// the process will not continue until a client connects to the server
		std::cout << "Waiting for client connection request" << std::endl;
		SOCKET cs = accept(m_serverSocket, NULL, NULL);
		if (cs == INVALID_SOCKET)
		{
			throw std::exception(__FUNCTION__);
		}
		std::cout << "Client accepted. Server and client can speak" << std::endl;

		std::thread t(&Communicator::handleNewClient, this, cs);
		t.detach();
	}
}


//Remember: after recv byte, it does't there anymore <- saying to my self :)
void Communicator::handleNewClient(SOCKET clientSocket)
{
	try
	{
		RequestInfo reqInfo;
		RequestResult reqRes;
		time_t currentTime;

		while(true)
		{ 
			//get all socket info
			int msgCode = getMsgCode(clientSocket);
			int msgLength = getMsgLength(clientSocket);
			std::string msgContent = getMsgContect(clientSocket, msgLength);
		
			vector<unsigned char> buff(msgContent.begin(), msgContent.end());

			// Get current time_point from system clock
			auto now = std::chrono::system_clock::now();
			// Convert to time_t
			time_t now_time = std::chrono::system_clock::to_time_t(now);

			//building the struct
			reqInfo.messageCode = msgCode;
			reqInfo.currentTime = now_time;
			reqInfo.messageContenct = buff;

			//need to remeber to free this
			LoginRequestHandler* logReqHandler = m_requestHandler.creatLoginRequestHandler();
		
			reqRes = logReqHandler->handleRequest(reqInfo);

			send(clientSocket, reinterpret_cast<const char*>(reqRes.buffer.data()), reqRes.buffer.size(), 0);
			delete logReqHandler;
		}

		closesocket(clientSocket);
		//delete logReqHandler;
	}
	catch (const std::exception& e)
	{
		closesocket(clientSocket);
		cout << "ERROR: " << e.what() << endl;
	}
}

std::string Communicator::getMsgContect(SOCKET socket, const int messageLen)
{
	return std::string(recvInfoFromSocket(socket, messageLen));
}


int Communicator::getMsgCode(SOCKET soc)
{
	char* recvInfo = recvInfoFromSocket(soc, 1);
	int codeNumber = static_cast<unsigned int>(*recvInfo);
	return codeNumber;
}


int Communicator::getMsgLength(SOCKET soc)
{
	char* recvInfo = recvInfoFromSocket(soc, 4);
	int codeNumber = static_cast<unsigned int>(*recvInfo);
	return codeNumber;
}


char* Communicator::recvInfoFromSocket(SOCKET soc, int recvAmount)
{
	char* info = new char[recvAmount + 1];
	int totalReceived = 0;
	int chunkCount = 1;

	// how many chunks to split the recv into
	if (recvAmount > 20)
	{
		chunkCount = findLowNumber(recvAmount);
	}

	int chunkSize = recvAmount / chunkCount;

	while (totalReceived < recvAmount)
	{
		int bytesLeft = recvAmount - totalReceived;
		int currentChunk = (bytesLeft < chunkSize) ? bytesLeft : chunkSize;
		int bytesGot = recv(soc, info + totalReceived, currentChunk, 0);

		if (bytesGot <= 0)
		{
			delete[] info;
			throw "There is a problem with the socket!";
		}

		totalReceived += bytesGot;
	}

	info[recvAmount] = '\0';
	return info;
}

// Finds a div of number such that number / div <= 10
int Communicator::findLowNumber(int number)
{
	for (int divisor = 10; divisor >= 1; --divisor)
	{
		if (number % divisor == 0 && (number / divisor) <= 10)
		{
			return divisor;
		}
	}
	return 1;
}










