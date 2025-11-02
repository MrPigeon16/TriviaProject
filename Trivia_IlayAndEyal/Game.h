#pragma once
#include "structsNdefines.h"
#include "Question.h"
#include "LoggedUser.h"

class Game
{
public:

	Game() = default;
	Game(vector<Question> questions, map<LoggedUser, GameData> players, int gameId);

	Question getQuestionForUser(LoggedUser user);
	void submitAnswer(LoggedUser user, int answer, float avgTime);
	void removePlayer(LoggedUser user);
	void playerFinished(LoggedUser user);
	bool hasEveryPlayerFinished();
	int getGameId();
	map<LoggedUser, GameData> getGameData();
	GameData getUserGameData(LoggedUser user);

private:
	vector<Question> m_questions;
	map<LoggedUser ,GameData> m_players;
	unsigned int m_gameId;

};