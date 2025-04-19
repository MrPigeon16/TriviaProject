#pragma comment (lib, "ws2_32.lib")

#include "Server.h"



int main()
{
	WSAInitializer wsaInit;
	Server s;
	s.run();
	return 0;
}