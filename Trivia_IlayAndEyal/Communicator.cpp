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
	
	bindAndListen(SERVER_PORT);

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

		this->m_clients[cs] = (IRequestHandler*) new LoginRequestHandler(this->m_requestHandler, this->m_requestHandler.getLoginManager());
		
		std::thread t(&Communicator::handleNewClient, this, cs);
		t.detach();
	}
}


void Communicator::handleNewClient(SOCKET clientSocket)
{
	try
	{
		RequestInfo reqInfo;
		RequestResult reqRes;
		
		bool RUNNING = true;
		std::srand(static_cast<unsigned int>(std::time(nullptr)));
		while(RUNNING)
		{ 


			//get all socket info
			
			int encryptedMsgSize = 128;
			std::string encryptedData = getEncryptedMessage(clientSocket, encryptedMsgSize);
			char* data = recvInfoFromSocket(clientSocket, 128);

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



				reqRes = this->m_clients[clientSocket]->handleRequest(reqInfo);
				//string newBuffer = this->m_cryptoAlgorithm->encrypt(string(reqRes.buffer.begin(), reqRes.buffer.end()));
				send(clientSocket, (const char*)reqRes.buffer.data(), reqRes.buffer.size(), 0);

				
				//send(clientSocket, newBuffer.c_str(), newBuffer.length(), 0);

				delete this->m_clients[clientSocket];
				this->m_clients[clientSocket] = reqRes.newNextHandler;
			
		}

		closesocket(clientSocket);
	}
	catch (const std::exception& e)
	{
		closesocket(clientSocket);
		cout << "ERROR, handleNewClient: " << e.what() << endl;
	}
	catch (...)
	{
		closesocket(clientSocket);
	}
}


void Communicator::bindAndListen(int port)
{

	struct sockaddr_in sa = { 0 };
	sa.sin_port = htons(SERVER_PORT);
	sa.sin_family = AF_INET;
	sa.sin_addr.s_addr = 0;

	if (::bind(m_serverSocket, (struct sockaddr*)&sa, sizeof(sa)) == SOCKET_ERROR)
		throw exception(__FUNCTION__ " - bind");
	cout << "[INFO] Binded on port: " << SERVER_PORT << endl;

	if (::listen(m_serverSocket, SOMAXCONN) == SOCKET_ERROR)
		throw exception(__FUNCTION__ " - listen");
	cout << "[INFO] Listening..." << endl;

	
}



std::string Communicator::getMsgContect(SOCKET socket, const int messageLen)
{
	return std::string(recvInfoFromSocket(socket, messageLen));
}

std::string Communicator::getEncryptedMessage(SOCKET socket, int size)
{
	char* buffer = recvInfoFromSocket(socket, size);
	std::string result(buffer, size);
	delete[] buffer;
	return result;
	                                                                                                     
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










