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
    // If this is the first call for this user, assign them the first question
    if (m_players[user].correctAnswerCount == -1)
    {
        if (!m_questions.empty())
        {
            m_players[user].currentQuestion = m_questions[0];
            m_players[user].correctAnswerCount = 0;
            return m_questions[0];
        }
    }

    // Find current question index
    int index = -1;
    for (int i = 0; i < m_questions.size(); ++i)
    {
        if (m_questions[i] == m_players[user].currentQuestion)
        {
            index = i;
            break;
        }
    }

    // Get the next question
    if (index != -1 && index + 1 < m_questions.size())
    {
        m_players[user].currentQuestion = m_questions[index + 1];
        return m_questions[index + 1];
    }
    Question empty;
	return empty;
}

void Game::submitAnswer(LoggedUser user, int answer, float avgTime)
{
	if (answer == m_players[user].currentQuestion.getCorrectAnswerId())
	{
		m_players[user].correctAnswerCount++;
	}
	else
	{
		m_players[user].wrongAnswerCount++;
	}

    int numOfPlayedGames = m_players[user].wrongAnswerCount + m_players[user].correctAnswerCount;
    m_players[user].avgAnswerTime = ((m_players[user].avgAnswerTime * (numOfPlayedGames - 1)) + avgTime) / numOfPlayedGames;
}



void Game::removePlayer(LoggedUser user)
{
	m_players.erase(user);
}

void Game::playerFinished(LoggedUser user)
{
    m_players[user].playerFinished = 1;
}

bool Game::hasEveryPlayerFinished()
{
    for (auto& pair : m_players)
    {
        if (pair.second.playerFinished == 0)
        {
            return false;
        }
    }

    return true;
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
