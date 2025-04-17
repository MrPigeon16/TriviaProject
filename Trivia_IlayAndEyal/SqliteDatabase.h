#pragma once
#include "sqlite3.h"
#include <io.h>
#include "IDatabase.h"
#include "Callbackes.h"


using namespace std;


class SqliteDatabase : public IDatabase
{

public:
	SqliteDatabase() = default;
	virtual ~SqliteDatabase() = default;

	int doesUserExist(std::string name) override;
	int doesPasswordMatch(std::string password, std::string input) override;
	int addNewUser(std::string name, std::string password, std::string email) override;

	bool open() override;
	bool close() override;


private:

	sqlite3* dbPtr = nullptr;

};
