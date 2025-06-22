#pragma once
#include "Question.h"
#include "structsNdefines.h"
#include <iostream>
#include <string>
#include <list>

#include "LoggedUser.h"

class IDatabase
{
public:

	virtual ~IDatabase() = default;

	virtual int doesUserExist(std::string name) = 0;
	virtual int doesPasswordMatch(std::string name, std::string password) = 0;
	virtual int addNewUser(std::string name, std::string password, std::string email) = 0;


	virtual list<Question> getQuestions(int numOfQuestions) = 0;
	virtual float getPlayerAverageAnswerTime(string name) = 0;
	virtual int getNumberOfCorrectAnswers(string name) = 0;
	virtual int getNumberOfToatlAnswers(string name) = 0;
	virtual int getNumberOfPlayerGames(string name) = 0;
	virtual int getPlayersScore(string name) = 0;
	virtual vector<string> getHighScores() = 0;
	virtual int submitGameStatistics(GameData metadata, LoggedUser user) = 0;
	virtual bool doesTableExist(string name) = 0;
	virtual int AddQuestion(string question, string ans1, string ans2, string ans3, string correctAns) = 0;
	//virtual vector<int> getGameIds() = 0;
	//virtual void removeGame(int gameId) = 0;



	virtual bool open() = 0 ;
	virtual bool close() = 0;
};
