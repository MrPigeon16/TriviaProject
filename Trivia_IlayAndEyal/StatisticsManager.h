#pragma once
#include "IDatabase.h"


using namespace std;


class StatisticsManager
{
public:
	StatisticsManager(IDatabase* database);
	~StatisticsManager();

	vector<string> getHighScorse();
	vector<string> getUserStatistics(string username);



private:
	IDatabase* m_database;


};

