#pragma once
#include "structsNdefines.h"
#include "Question.h"
#include "LoggedUser.h"

class Game
{
public:

	Game(vector<Question> questions, map<LoggedUser, GameData> players, int gameId);

	Question getQuestionForUser(LoggedUser user);
	void submitAnswer(LoggedUser user);
	void removePlayer(LoggedUser user);
	int getGameId();

private:

	void submitGameStatsToDB(GameData);

	vector<Question> m_questions;
	map<LoggedUser ,GameData> m_players;
	unsigned int m_gameId;

};