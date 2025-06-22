

#include "SqliteDatabase.h"

int SqliteDatabase::doesUserExist(std::string name)
{
	int rval = 0;
	char* errMessage = nullptr;
	string tempStr = "SELECT COUNT(*) FROM USERS WHERE NAME = '" + name + "';";
	const char* sqlUsers = tempStr.c_str();

	int userExist = -1;
	int* userExistPtr = &userExist;
	int res = sqlite3_exec(dbPtr, sqlUsers, GetSingleNumber, userExistPtr, &errMessage);
	if (res != SQLITE_OK)
	{
		cout << "BAD DoesUserExist: " << errMessage << endl;
		return rval;
	}

	//this is in case there are multiple users with the same name we still want to return one
	if (userExist)
	{
		userExist = 1;
	}
	return userExist;
}

int SqliteDatabase::doesPasswordMatch(std::string name, std::string password)
{
	int rval = 0;
	char* errMessage = nullptr;
	string tempStr = "SELECT PASSWORD FROM USERS WHERE NAME = '" + name + "';";
	const char* sqlUsers = tempStr.c_str();

	string userPassword = "";
	string* passwordPtr = &userPassword;
	int res = sqlite3_exec(dbPtr, sqlUsers, DoesPasswordMatch, passwordPtr, &errMessage);
	if (res != SQLITE_OK)
	{
		cout << "BAD DoesPasswordMatch: " << errMessage << endl;
		return rval;
	}

	if (userPassword == password)
	{
		cout << "Password is a match" << endl;
		rval = 1;
		return rval;
	}

	cout << "Password is not a match" << endl;
	return rval;
}

int SqliteDatabase::addNewUser(std::string name, std::string password, std::string email)
{
	int rval = 0;
	char* errMessage = nullptr;
	string tempStr = "INSERT INTO USERS VALUES('" + name + "', '" + password + "', '" + email + "');";
	const char* sqlUsers = tempStr.c_str();

	int res = sqlite3_exec(dbPtr, sqlUsers, nullptr, nullptr, &errMessage);
	if (res != SQLITE_OK)
	{
		cout << "BAD createUser: " << errMessage << endl;
		return rval;
	}


	errMessage = nullptr;
	tempStr = "INSERT INTO STATISTICS VALUES('"
		+ name
		+ "', '" + to_string(0)
		+ "', '" + to_string(0)
		+ "', '" + to_string(0)
		+ "', '" + to_string(0)
		+ "', '" + to_string(0)
		+ "');";

	sqlUsers = tempStr.c_str();

	res = sqlite3_exec(dbPtr, sqlUsers, nullptr, nullptr, &errMessage);
	if (res != SQLITE_OK)
	{
		cout << "BAD createUser: " << errMessage << endl;
	}

	rval = 1;
	return rval;
}


bool SqliteDatabase::open()
{
	string dbFileName = "MyDB.sqlite";
	int file_exist = _access(dbFileName.c_str(), 0);
	int res = sqlite3_open(dbFileName.c_str(), &dbPtr);
	if (res != SQLITE_OK) {
		dbPtr = nullptr;
		cout << "Failed to open DB" << endl;
		return false;
	}

	//here we check if there already exists a sql database file
	char* errMessage = nullptr;
	if (file_exist != 0)
	{
		//if the data base doesnt exist then we create it here 
		const char* sqlUsers = R"(CREATE TABLE IF NOT EXISTS USERS( 
		NAME TEXT PRIMARY KEY,
		PASSWORD TEXT NOT NULL,
		EMAIL TEXT);)";
		res = sqlite3_exec(dbPtr, sqlUsers, nullptr, nullptr, &errMessage);
		if (res != SQLITE_OK)
		{
			cout << "BAD1: " << errMessage << endl;
			return false;
		}

		//if the data base doesnt exist then we create it here 
		const char* sqlQuestions = R"(CREATE TABLE IF NOT EXISTS QUESTIONS( 
		QUESTION TEXT PRIMARY KEY,
		ANS1 TEXT NOT NULL,
		ANS2 TEXT NOT NULL,
		ANS3 TEXT NOT NULL,
		CORRECT_ANS TEXT NOT NULL);)";
		res = sqlite3_exec(dbPtr, sqlQuestions, nullptr, nullptr, &errMessage);
		if (res != SQLITE_OK)
		{
			cout << "BAD2: " << errMessage << endl;
			return false;
		}

		//if the data base doesnt exist then we create it here 
		const char* sqlStatistics = R"(CREATE TABLE IF NOT EXISTS STATISTICS( 
		USER TEXT PRIMARY KEY,
		AVG_TURN_TIME REAL NOT NULL,
		CORRECT_ANS_NUM INTEGER NOT NULL,
		TOTAL_ANS_NUM INTEGER NOT NULL,
		GAMES_PLAYED INTEGER NOT NULL,
		HIGH_SCORE INTEGER NOT NULL,
		FOREIGN KEY (USER) REFERENCES USERS(NAME));)";
		res = sqlite3_exec(dbPtr, sqlStatistics, nullptr, nullptr, &errMessage);
		if (res != SQLITE_OK)
		{
			cout << "BAD3: " << errMessage << endl;
			return false;
		}
	}

	return true;
}

bool SqliteDatabase::close()
{
	sqlite3_close(dbPtr);
	dbPtr = nullptr;
	return true;
}

list<Question> SqliteDatabase::getQuestions(int numOfQuestions)
{
	char* errMessage = nullptr;
	string tempStr = "SELECT * FROM QUESTIONS ORDER BY RANDOM() LIMIT " + to_string(numOfQuestions) + ";";
	const char* sqlQuestions = tempStr.c_str();

	list<Question> questionList;
	int res = sqlite3_exec(dbPtr, sqlQuestions, GetPictureList, &questionList, &errMessage);
	if (res != SQLITE_OK)
	{
		cout << "BAD GetPictureList: " << errMessage << endl;
		throw std::exception("baddddd");
	}

	return questionList;
}

float SqliteDatabase::getPlayerAverageAnswerTime(string name)
{
	char* errMessage = nullptr;
	string tempStr = "SELECT AVG_TURN_TIME FROM STATISTICS WHERE USER LIKE '" + name + "';";
	cout << tempStr << endl;
	const char* sqlStatistic = tempStr.c_str();

	float turnTimeAvg = -1;
	float* turnTimeAvgPtr = &turnTimeAvg;
	int res = sqlite3_exec(dbPtr, sqlStatistic, GetAvgTurnTime, turnTimeAvgPtr, &errMessage);
	if (res != SQLITE_OK)
	{
		cout << "BAD getPlayerAverageAnswerTime: " << errMessage << endl;
		throw std::exception("baddddd");
	}

	return turnTimeAvg;
}

int SqliteDatabase::getNumberOfCorrectAnswers(string name)
{
	char* errMessage = nullptr;
	string tempStr = "SELECT CORRECT_ANS_NUM FROM STATISTICS WHERE USER LIKE '" + name + "';";
	cout << tempStr << endl;
	const char* sqlStatistic = tempStr.c_str();

	int correctAnsNum = -1;
	int* correctAnsNumPtr = &correctAnsNum;
	int res = sqlite3_exec(dbPtr, sqlStatistic, GetSingleNumber, correctAnsNumPtr, &errMessage);
	if (res != SQLITE_OK)
	{
		cout << "BAD getNumberOfCorrectAnswers: " << errMessage << endl;
		throw std::exception("baddddd");
	}

	return correctAnsNum;
}

int SqliteDatabase::getNumberOfToatlAnswers(string name)
{
	char* errMessage = nullptr;
	string tempStr = "SELECT TOTAL_ANS_NUM FROM STATISTICS WHERE USER LIKE '" + name + "';";
	cout << tempStr << endl;
	const char* sqlStatistic = tempStr.c_str();

	int totalAnsNum = -1;
	int* totaltAnsNumPtr = &totalAnsNum;
	int res = sqlite3_exec(dbPtr, sqlStatistic, GetSingleNumber, totaltAnsNumPtr, &errMessage);
	if (res != SQLITE_OK)
	{
		cout << "BAD getNumberOfToatlAnswers: " << errMessage << endl;
		throw std::exception("baddddd");
	}

	return totalAnsNum;
}

int SqliteDatabase::getNumberOfPlayerGames(string name)
{
	char* errMessage = nullptr;
	string tempStr = "SELECT GAMES_PLAYED FROM STATISTICS WHERE USER LIKE '" + name + "';";
	cout << tempStr << endl;
	const char* sqlStatistic = tempStr.c_str();

	int gamesPlayed = -1;
	int* gamesPlayedPtr = &gamesPlayed;
	int res = sqlite3_exec(dbPtr, sqlStatistic, GetSingleNumber, gamesPlayedPtr, &errMessage);
	if (res != SQLITE_OK)
	{
		cout << "BAD getNumberOfPlayerGames: " << errMessage << endl;
		throw std::exception("baddddd");
	}

	return gamesPlayed;
}

int SqliteDatabase::getPlayersScore(string name)
{
	char* errMessage = nullptr;
	string tempStr = "SELECT HIGH_SCORE FROM STATISTICS WHERE USER LIKE '" + name + "';";
	cout << tempStr << endl;
	const char* sqlStatistic = tempStr.c_str();

	int playerHighScore = -1;
	int* playerHighScorePtr = &playerHighScore;
	int res = sqlite3_exec(dbPtr, sqlStatistic, GetSingleNumber, playerHighScorePtr, &errMessage);
	if (res != SQLITE_OK)
	{
		cout << "BAD getPlayersScore: " << errMessage << endl;
		throw std::exception("baddddd");
	}

	return playerHighScore;
}

vector<string> SqliteDatabase::getHighScores()
{
	char* errMessage = nullptr;
	string tempStr = "SELECT * FROM STATISTICS ORDER BY HIGH_SCORE DESC LIMIT 5;";
	cout << tempStr << endl;
	const char* sqlStatistic = tempStr.c_str();

	vector<string> highScores;
	int res = sqlite3_exec(dbPtr, sqlStatistic, GetHighScores, &highScores, &errMessage);
	if (res != SQLITE_OK)
	{
		cout << "BAD GetHighScores: " << errMessage << endl;
		throw std::exception("baddddd");
	}

	return highScores;
}

int SqliteDatabase::submitGameStatistics(GameData metadata, LoggedUser user)
{
	int correctAnsCount = getNumberOfCorrectAnswers(user.getUsername());
	float avgAnswerTime = getPlayerAverageAnswerTime(user.getUsername());
	int numOfPlayedGames = getNumberOfPlayerGames(user.getUsername());
	int totalAnsNum = getNumberOfToatlAnswers(user.getUsername());
	int playerHighScore = getPlayersScore(user.getUsername());

	correctAnsCount += metadata.correctAnswerCount;
	numOfPlayedGames++;
	totalAnsNum += metadata.correctAnswerCount + metadata.wrongAnswerCount;
	if (playerHighScore < (15 - metadata.avgAnswerTime / 2) * (((float)metadata.correctAnswerCount / ((float)metadata.correctAnswerCount + (float)metadata.wrongAnswerCount)) * 100))
	{
		playerHighScore = (15 - metadata.avgAnswerTime / 2) * (((float)metadata.correctAnswerCount / ((float)metadata.correctAnswerCount + (float)metadata.wrongAnswerCount)) * 100);
	}

	if (avgAnswerTime == 0)
	{
		avgAnswerTime = metadata.avgAnswerTime;
	}
	else
	{
		avgAnswerTime = ((avgAnswerTime * (numOfPlayedGames - 1)) + metadata.avgAnswerTime) / numOfPlayedGames;
	}


	char* errMessage = nullptr;
	string tempStr = "UPDATE STATISTICS SET AVG_TURN_TIME = " + to_string(avgAnswerTime)
		+ ", CORRECT_ANS_NUM = " + to_string(correctAnsCount)
		+ ", TOTAL_ANS_NUM = " + to_string(totalAnsNum)
		+ ", GAMES_PLAYED = " + to_string(numOfPlayedGames)
		+ ", HIGH_SCORE = " + to_string(playerHighScore) +
		" WHERE USER = '" + user.getUsername() + "';";

	const char* sqlUsers = tempStr.c_str();

	int res = sqlite3_exec(dbPtr, sqlUsers, nullptr, nullptr, &errMessage);
	if (res != SQLITE_OK)
	{
		cout << "BAD updateUserStats: " << errMessage << endl;
		return 0;
	}



	return 1;
}

bool SqliteDatabase::doesTableExist(string name)
{
	int rval = 0;
	char* errMessage = nullptr;
	string tempStr = "SELECT COUNT(*) FROM STATISTICS WHERE NAME = '" + name + "';";
	const char* sqlUsers = tempStr.c_str();

	int tableExist = -1;
	int* tableExistPtr = &tableExist;
	int res = sqlite3_exec(dbPtr, sqlUsers, GetSingleNumber, tableExistPtr, &errMessage);
	if (res != SQLITE_OK)
	{
		cout << "BAD DoesUserExist: " << errMessage << endl;
		return rval;
	}

	if (tableExist)
	{
		return true;
	}
	return false;
}


/*
NOT IN USE
*/
//bool SqliteDatabase::keyBeenUsed(string key)
//{
//	int rval = 0;
//	char* errMessage = nullptr;
//	string tempStr = "SELECT 1 FROM used_encryption_keys WHERE key = '" + key + "' LIMIT 1;";
//	const char* sqlKeys = tempStr.c_str();
//
//	int keyExists = 0;
//	int* keyExistsPtr = &keyExists;
//
//	int res = sqlite3_exec(dbPtr, sqlKeys, GetSingleNumber, keyExistsPtr, &errMessage);
//	if (res != SQLITE_OK)
//	{
//		cout << "BAD keyBeenUsed: " << errMessage << endl;
//		sqlite3_free(errMessage);
//		return false;
//	}
//
//	return keyExists != 0;
//}
//
//bool SqliteDatabase::addKeyToDB(string key)
//{
//
//	int rval = false;
//	char* errMessage = nullptr;
//	string tempStr = "INSERT INTO used_encryption_keys (key) VALUES ('" + key + "');";
//	const char* sqlKeys = tempStr.c_str();
//
//	int res = sqlite3_exec(dbPtr, sqlKeys, nullptr, nullptr, &errMessage);
//	if (res != SQLITE_OK)
//	{
//		cout << "BAD adding of key to DB: " << errMessage << endl;
//		return rval;
//	}
//
//	return true;
//}





//dont delete this for now

/*
vector<int> SqliteDatabase::getGameIds()
{
	char* errMessage = nullptr;
	string tempStr = "SELECT GAME_ID FROM GAMES;";
	cout << tempStr << endl;
	const char* sqlGameId = tempStr.c_str();

	vector<int> gameIds;
	int res = sqlite3_exec(dbPtr, sqlGameId, GetGameIds, &gameIds, &errMessage);
	if (res != SQLITE_OK)
	{
		cout << "BAD GetGameIds: " << errMessage << endl;
		throw exception("baddddd");
	}

	return gameIds;
}

void SqliteDatabase::removeGame(int gameId)
{
	char* errMessage = nullptr;
	string tempStr = "DELETE FROM GAMES WHERE GAME_ID = " + to_string(gameId) + ";";
	cout << tempStr << endl;
	const char* sqlGameId = tempStr.c_str();

	int res = sqlite3_exec(dbPtr, sqlGameId, nullptr, nullptr, &errMessage);
	if (res != SQLITE_OK)
	{
		cout << "BAD removeGame: " << errMessage << endl;
		throw exception("baddddd");
	}
}
*/
