#include "sqlite3.h"
#include "Question.h"
#include <iostream>
#include <list>
#include <io.h>

using namespace std;


int DoesPasswordMatch(void* data, int argc, char** argv, char** azColName);
int GetPictureList(void* data, int argc, char** argv, char** azColName);
int GetAvgTurnTime(void* data, int argc, char** argv, char** azColName);
int GetSingleNumber(void* data, int argc, char** argv, char** azColName);
int GetHighScores(void* data, int argc, char** argv, char** azColName);
int GetGameIds(void* data, int argc, char** argv, char** azColName);









