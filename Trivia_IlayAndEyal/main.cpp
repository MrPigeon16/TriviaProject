#include "SqliteDatabase.h"
#include "Server.h"
#pragma comment(lib, "ws2_32.lib")



int main(void)
{

	SqliteDatabase db;
	db.open();
	Server s(&db);
	db.open();
	s.run();

	return 0;
}