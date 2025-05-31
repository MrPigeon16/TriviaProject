#include "Game.h"

Game::Game(vector<Question> questions, map<LoggedUser, GameData> players, int gameId) : m_questions(questions), m_players(players), m_gameId(gameId)
{
}

Question Game::getQuestionForUser(LoggedUser user)
{
	Question q;
	if (!m_questions.empty())
	{
		q = m_questions.back();
		m_questions.pop_back();              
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
