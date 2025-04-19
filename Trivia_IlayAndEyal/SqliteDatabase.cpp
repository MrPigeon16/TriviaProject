#include "SqliteDatabase.h"

int SqliteDatabase::doesUserExist(std::string name)
{
	int rval = 0;
	char* errMessage = nullptr;
	string tempStr = "SELECT COUNT(*) FROM USERS WHERE NAME = '" + name + "';";
	const char* sqlUsers = tempStr.c_str();

	int userExist = -1;
	int* userExistPtr = &userExist;
	int res = sqlite3_exec(dbPtr, sqlUsers, DoesUserExist, userExistPtr, &errMessage);
	if (res != SQLITE_OK)
	{
		cout << "BAD DoesUserExist: " << errMessage << endl;
		return rval;
	}
	
	//this is in case there are multiple users with the same name we still want to return one
	if (userExist)
	{
		userExist = 1;
	}
	return userExist;
}

int SqliteDatabase::doesPasswordMatch(std::string name, std::string password)
{
	int rval = 0;
	char* errMessage = nullptr;
	string tempStr = "SELECT PASSWORD FROM USERS WHERE NAME = '" + name + "';";
	const char* sqlUsers = tempStr.c_str();

	string userPassword = "";
	string* passwordPtr = &userPassword;
	int res = sqlite3_exec(dbPtr, sqlUsers, DoesPasswordMatch, passwordPtr, &errMessage);
	if (res != SQLITE_OK)
	{
		cout << "BAD DoesPasswordMatch: " << errMessage << endl;
		return rval;
	}

	if (userPassword == password)
	{
		cout << "Password is a match" << endl;
		rval = 1;
		return rval;
	}

	cout << "Password is not a match" << endl;
    return rval;
}

int SqliteDatabase::addNewUser(std::string name, std::string password, std::string email)
{
	int rval = 0;
	char* errMessage = nullptr;
	string tempStr = "INSERT INTO USERS (NAME, PASSWORD, EMAIL) VALUES('" + name + "', '" + password + "', '" + email + "');";
	const char* sqlUsers = tempStr.c_str();

	int res = sqlite3_exec(dbPtr, sqlUsers, nullptr, nullptr, &errMessage);
	if (res != SQLITE_OK)
	{
		cout << "BAD createUser: " << errMessage << endl;
		return rval;
	}

	rval = 1;
	return rval;
}


bool SqliteDatabase::open()
{
	string dbFileName = "MyDB.sqlite";
	int file_exist = _access(dbFileName.c_str(), 0);
	int res = sqlite3_open(dbFileName.c_str(), &dbPtr);
	if (res != SQLITE_OK) {
		dbPtr = nullptr;
		cout << "Failed to open DB" << endl;
		return false;
	}

	//here we check if there already exists a sql database file
	char* errMessage = nullptr;
	if (file_exist != 0)
	{
		//if the data base doesnt exist then we create it here 
		const char* sqlUsers = R"(CREATE TABLE IF NOT EXISTS USERS(
		ID INTEGER PRIMARY KEY AUTOINCREMENT, 
		NAME TEXT NOT NULL,
		PASSWORD TEXT NOT NULL,
		EMAIL TEXT);)";
		res = sqlite3_exec(dbPtr, sqlUsers, nullptr, nullptr, &errMessage);
		if (res != SQLITE_OK)
		{
			cout << "BAD1: " << errMessage << endl;
			return false;
		}
	}

	return true;
}

bool SqliteDatabase::close()
{
	sqlite3_close(dbPtr);
	dbPtr = nullptr;
    return true;
}
