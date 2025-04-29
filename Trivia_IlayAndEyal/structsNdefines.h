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


//---------



typedef struct LoginResponse
{
	unsigned int status;

} LoginResponse;


typedef struct SignupResponse
{
	unsigned int status;

} SignupResponse;


typedef struct ErrorResponse
{
	string errMessage;

} ErrorResponse;

typedef struct LogoutResponse
{
	unsigned int status;

} LogoutResponse;


typedef struct GetRoomsResponse
{
	unsigned int status;
	vector<RoomData> rooms;


} GetRoomsResponse;


typedef struct GetPlayersInRoomResponse
{
	vector<string> players;


} GetPlayersInRoomResponse;


typedef struct GetHighScoreResponse
{
	unsigned int status;
	vector<string> statistics;

} GetHighScoreResponse;


typedef struct GetPersonalStatsResponse
{
	unsigned int status;
	vector<string> statistics;

} GetPersonalStatsResponse;


typedef struct JoinRoomResponse
{
	unsigned int status;


} JoinRoomResponse;


typedef struct CreateRoomResponse
{
	unsigned int status;

} CreateRoomResponse;