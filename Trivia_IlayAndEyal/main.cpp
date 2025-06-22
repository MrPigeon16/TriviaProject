#include "SqliteDatabase.h"
#include "Server.h"
#include <cstdlib>
#include <iostream>
#pragma comment(lib, "ws2_32.lib")



int main(void)
{

	std::string path = "D:\\magshimim\\trivia_illay\\holdBinFile\\key.bin";
	std::string powerShellCommand = "$bytes = New-Object byte[] (10MB)\n[System.Security.Cryptography.RandomNumberGenerator]::Create().GetBytes($bytes)\n[System.IO.File]::WriteAllBytes('" + path + "', $bytes)";
	SqliteDatabase db;
	db.open();
	Server s(&db);
	s.run();

	return 0;
}