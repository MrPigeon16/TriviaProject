#include "SqliteDatabase.h"



int main(void)
{
	SqliteDatabase db;
	db.open();
	db.addNewUser("guy", "1234", "beans@gmail.com");
	int num;

	num = db.doesUserExist("buy");
	cout << num << endl;

	num = db.doesUserExist("guy");
	cout << num << endl;

	return 0;
}