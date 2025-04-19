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

	db.doesPasswordMatch("buy", "x");
	db.doesPasswordMatch("buy", "1234");
	db.doesPasswordMatch("guy", "x");
	db.doesPasswordMatch("guy", "1234");


	return 0;
}