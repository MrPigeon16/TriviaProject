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
	int doesPasswordMatch(std::string name, std::string password) override;
	int addNewUser(std::string name, std::string password, std::string email) override;

	bool open() override;
	bool close() override;

	list<Question> getQuestions(int numOfQuestions) override;
	float getPlayerAverageAnswerTime(string name) override;
	int getNumberOfCorrectAnswers(string name) override;
	int getNumberOfToatlAnswers(string name) override;
	int getNumberOfPlayerGames(string name) override;
	int getPlayersScore(string name) override;
	vector<string> getHighScores() override;
	int submitGameStatistics(GameData metadata, LoggedUser user) override;
	bool doesTableExist(string name) override;
	int AddQuestion(string question, string ans1, string ans2, string ans3, string correctAns);
	//vector<int> getGameIds() override;
	//void removeGame(int gameId) override;

private:

	sqlite3* dbPtr = nullptr;

};
