#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include "json.hpp"
#include "IRequestHandler.h"

using namespace std;


//Defines

#define minNumberIdNumber 100
#define maxNumberIdNumber 999
#define ROOM_ACTIVE 1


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
typedef struct RoomData
{
	unsigned int id;
	string name;
	unsigned int maxPlayers;
	unsigned int numOfQustionInGame;
	unsigned int timePerQustion;
	unsigned int status;


}roomData;


//JsonRequestPacketDeserializer



typedef struct loginRequest
{
	string username;
	string password;

}loginRequest;

typedef struct signUpRequest
{
	string username;
	string password;
	string mail;

}signUpRequest;




typedef struct
{
	unsigned int roomId;
} GetPlayersInRoomRequest;


typedef struct
{
	unsigned int roomId;
} JoinRoomRequest;


typedef struct
{
	string roomName;
	unsigned int maxUsers;
	unsigned int questionCount;
	unsigned int answerTimeOut;
} CreateRoomRequest;