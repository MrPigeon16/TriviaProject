#include "GameManager.h"

GameManager::GameManager(IDatabase* database)  : m_database(database)
{
}

Game GameManager::createGame(Room room)
{
	list<Question> questionsList = m_database->getQuestions(room.getRoomData().numOfQustionInGame);
	vector<Question> questions(questionsList.begin(), questionsList.end());

	map<LoggedUser, GameData> players;
	for (auto it = room.getAllUsers().begin(); it != room.getAllUsers().end(); it++)
	{
		GameData data;
		players[*it] = data;
	}
	int gameId = generateGameID();
	Game game(questions, players, gameId);
	return game;
}

Game GameManager::getGame(int gameId)
{
    for (auto it = m_games.begin(); it != m_games.end(); it++)
    {
        if (it->getGameId() == gameId)
        {
            return *it;
        }
    }
}

void GameManager::deleteGame(int gameId)
{
    for (auto it = m_games.begin(); it != m_games.end(); it++)
    {
        if (it->getGameId() == gameId)
        {
            submitGameStatsToDB(*it);
            m_games.erase(it);
            break;
        }
    }
}

void GameManager::submitGameStatsToDB(Game game)
{
    for (auto pair : game.getGameData())
    {
        m_database->submitGameStatistics(pair.second, pair.first);
    }
}

unsigned int GameManager::generateGameID()
{
    unsigned int random_number;
    //vector<int> gameIds = m_database->getGameIds();
    vector<int> gameIds;
    for (auto it = m_games.begin(); it != m_games.end(); it++)
    {
        gameIds.push_back(it->getGameId());
    }
    if (gameIds.size() == maxNumberIdNumber)
    {
        throw "Cannot Generate more games";
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(minNumberIdNumber, maxNumberIdNumber);

    do
    {
        random_number = dist(gen);
    } while (contains(gameIds, random_number));

    //add it to the vecotr of used rooms ID
    gameIds.push_back(random_number);

    return random_number;
}
