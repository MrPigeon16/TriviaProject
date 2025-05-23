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

	m_players[user].currentQuestion = q; // im not yet sure what currQuestion is for so this is just a guess

	return q;
}


void Game::removePlayer(LoggedUser user)
{
	m_players.erase(user);
}

int Game::getGameId()
{
	return m_gameId;
}
