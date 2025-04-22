#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include "json.hpp"
#include "IRequestHandler.h"

using namespace std;

enum triviaCodes
{
	loginCode = 1,
	signUpCode,
};


//IRequestHandler structs

typedef struct RequestResult
{
	vector<unsigned char> buffer;
	IRequestHandler* newNextHandler;

}RequestResult;

typedef struct RequestInfo
{
	int messageCode;
	time_t currentTime;
	vector<unsigned char> messageContenct;

}RequestInfo;



//Room + RoomMagager
typedef struct roomData
{
	unsigned int id;
	string name;
	unsigned int maxPlayers;
	unsigned int numOfQustionInGame;
	unsigned int timePerQustion;
	unsigned int status;


}roomData;