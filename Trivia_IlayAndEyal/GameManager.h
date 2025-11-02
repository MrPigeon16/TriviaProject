#pragma once
#include <iostream>
#include "IDatabase.h"
#include <string>
#include <vector>
#include <random>
#include "Game.h"
#include "Room.h"
#include "structsNdefines.h"


using namespace std;

class GameManager
{
public:

	GameManager(IDatabase* database);

	Game& createGame(Room& room);
	Game& getGame(int gameId);
	void deleteGame(int gameId);
	void submitGameStatsToDB(Game& game, LoggedUser user);

private:
	//Wanted to use templtes :), now you can use it for any dataStruct
	template <typename dataContainor, typename T>
	bool contains(const dataContainor& container, const T& value);


	
	unsigned int generateGameID();
	map<int, Game> m_games;
	IDatabase* m_database;
};


/*
	Function will check if an element is inside dataStruct
*/
template<typename dataContainor, typename T>
inline bool GameManager::contains(const dataContainor& container, const T& value)
{
	return std::find(container.begin(), container.end(), value) != container.end();
}

