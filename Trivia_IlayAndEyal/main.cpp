#include "SqliteDatabase.h"
#include "Server.h"
#pragma comment(lib, "ws2_32.lib")



int main(void)
{

	SqliteDatabase db;
	Server s;
	db.open();
	s.run();

	return 0;
}