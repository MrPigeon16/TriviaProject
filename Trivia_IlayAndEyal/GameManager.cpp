#include "GameManager.h"

GameManager::GameManager(IDatabase* database)  : m_database(database)
{
}

Game& GameManager::createGame(Room& room)
{
	list<Question> questionsList = m_database->getQuestions(room.getRoomData().numOfQustionInGame);
	vector<Question> questions(questionsList.begin(), questionsList.end());

    const vector<LoggedUser>& users = room.getUsers();
	map<LoggedUser, GameData> players;
    for (const LoggedUser& user : users)
    {
        GameData gd;
        gd.correctAnswerCount = -1;
        gd.wrongAnswerCount = 0;
        gd.avgAnswerTime = 0;
        players[user] = gd;
        gd.playerFinished = 0;
    }

	int gameId = generateGameID();
    m_games[gameId] = Game(questions, players, gameId);
    return m_games.at(gameId);
}

Game& GameManager::getGame(int gameId)
{
    return m_games.at(gameId);
    throw std::runtime_error("Game ID not found");
}

void GameManager::deleteGame(int gameId)
{
    m_games.erase(gameId);
}

void GameManager::submitGameStatsToDB(Game& game, LoggedUser user)
{
    for (auto pair : game.getGameData())
    {
        if (user.getUsername() == pair.first.getUsername())
        {
            m_database->submitGameStatistics(pair.second, pair.first);
        }
    }
}

unsigned int GameManager::generateGameID()
{
    unsigned int random_number;
    //vector<int> gameIds = m_database->getGameIds();
    vector<int> gameIds;
    for (const auto& pair : m_games)
    {
        gameIds.push_back(pair.first); 
    }

    if (gameIds.size() == maxNumberIdNumber)
    {
        throw std::runtime_error("Cannot generate more games");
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
