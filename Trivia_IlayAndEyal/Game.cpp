#include "Game.h"

Game::Game(vector<Question> questions, map<LoggedUser, GameData> players, int gameId) : m_questions(questions), m_players(players), m_gameId(gameId)
{
	for (auto& pair : m_players)
	{
		pair.second.currentQuestion = questions[0];
	}
}

Question Game::getQuestionForUser(LoggedUser user)
{
	int index = -1;
	for (int i = 0; i < m_players.size(); ++i) {
		if (m_questions[i] == m_players[user].currentQuestion) 
		{
			index = i;
			break;
		}
	}

	Question q;
	if (!m_questions.empty())
	{
		q = m_questions[index + 1];
	}
	else
	{
		return q;
	}

	m_players[user].currentQuestion = q; // i think  this is to know which question we need to return an answer to in the future but im not sure

	return q;
}

void Game::submitAnswer(LoggedUser user, int answer)
{
	if (answer == m_players[user].currentQuestion.getCorrectAnswerId())
	{
		m_players[user].correctAnswerCount++;
	}
	else
	{
		m_players[user].wrongAnswerCount++;
	}
}



void Game::removePlayer(LoggedUser user)
{
	m_players.erase(user);
}

int Game::getGameId()
{
	return m_gameId;
}

map<LoggedUser, GameData> Game::getGameData()
{
	return m_players;
}

GameData Game::getUserGameData(LoggedUser user)
{
	return m_players[user];
}
