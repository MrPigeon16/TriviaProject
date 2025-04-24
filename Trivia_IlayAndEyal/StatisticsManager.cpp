#include "StatisticsManager.h"

StatisticsManager::StatisticsManager(IDatabase* database) : m_database(database)
{
}

StatisticsManager::~StatisticsManager()
{
}

vector<string> StatisticsManager::getHighScorse()
{
	return m_database->getHighScores();;
}

vector<string> StatisticsManager::getUserStatistics(string username)
{
	vector<string> userStats;
	userStats.push_back(to_string(m_database->getPlayerAverageAnswerTime(username)));
	userStats.push_back(to_string(m_database->getNumberOfCorrectAnswers(username)));
	userStats.push_back(to_string(m_database->getNumberOfToatlAnswers(username)));
	userStats.push_back(to_string(m_database->getNumberOfPlayerGames(username)));
	userStats.push_back(to_string(m_database->getPlayersScore(username)));
	return userStats;
}
