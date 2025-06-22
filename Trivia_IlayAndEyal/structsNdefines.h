#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include "json.hpp"
#include "Question.h"

#include <condition_variable>
#include <mutex>


using namespace std;


class IRequestHandler;
class Question;



//Defines

#define minNumberIdNumber 100
#define maxNumberIdNumber 999
#define ROOM_ACTIVE 1
#define ROOM_INACTIVE 0
#define CODE_LENGTH_LEN 4
#define ROOM_IS_CLOSING 2


enum reqCodes
{
	LOGIN_REQUEST_CODE = 100,
	SIGN_UP_REQUEST_CODE,
	CREATE_ROOM_REQUEST_CODE,
	GET_ROOMS_REQUEST_CODE,
	GET_USERS_IN_ROOM_REQUEST_CODE,
	GET_PLAYERS_REQUEST_CODE,
	GET_HIGHSCORE_REQUEST_CODE,
	JOIN_ROOM_REQUEST_CODE,
	LOGOUT_REQUEST_CODE,
	GET_PERSONAL_STATISTICS_REQUEST_CODE,
	GET_HIGH_SCORE_STATISTICS_REQUEST_CODE,
	CLOSE_ROOM_REQUEST_CODE,
	START_GAME_REQUEST_CODE,
	GET_ROOM_STATE_REQUEST_CODE,
	LEAVE_ROOM_REQUEST_CODE,
	LEAVE_GAME_REQUEST_CODE,
	GET_QUESTION_REQUEST_CODE,
	SUBMIT_ANSWER_REQUEST_CODE,
	EXIT_CLIENT_REQUEST_CODE,
	GET_GAME_RESULT_REQUEST_CODE,
	ADD_QUESTION_REQUEST_CODE,
	PLAYER_FINISHED_CODE,
	
	
};

enum resCodes
{
	FAIL,
	SUCCESS,
	LOGIN_RESPONSE_CODE = 100,
	SIGNUP_RESPONSE_CODE,
	ERROER_RESPONSE_CODE,
	LOGOUT_RESPONSE_CODE,
	GET_ROOMS_RESPONSE_CODE,
	GET_PLAYERS_RESPONSE_CODE,
	GET_HIGHSCORE_RESPONSE_CODE,
	GET_PERSONAL_STATS_RESPONSE_CODE,
	JOIN_ROOM_RESPONSE_CODE,
	CREATE_ROOM_RESPONSE_CODE,
	CLOSE_ROOM_RESPONSE_CODE,
	START_GAME_RESPONSE_CODE,
	GET_ROOM_STATE_RESPONSE_CODE,
	LEAVE_ROOM_RESPONSE_CODE,
	LEAVE_GAME_RESPONSE_CODE,
	GET_QUESTION_RESPONSE_CODE,
	SUBMIT_ANSWER_RESPONSE_CODE,
	GET_GAME_RESULT_RESPONSE_CODE,
	ADD_QUESTION_RESPONSE_CODE,
	GAME_ENDED_CODE,
	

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
	unsigned int status = 0; // im using this as an inicator for has begun i dont know if it has a diffrent use 


}RoomData;



//Game + GameMagager
typedef struct GameData
{
	Question currentQuestion;
	unsigned int correctAnswerCount;
	unsigned int wrongAnswerCount;
	float avgAnswerTime;
	int playerFinished;

}GameData;


typedef struct PlayerResults
{
	string username;
	unsigned int correctAnswerCount;
	unsigned int wrongAnswerCount;
	float avgAnswerTime;
} PlayerResults;


//JsonResponsePacketSerializer structs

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


//Version3 response structs - sort them the way you like
typedef struct CloseRoomResponse
{
	unsigned int status;

} CloseRoomResponse;


typedef struct StartGameResponse
{
	unsigned int status;

} StartGameResponse;


typedef struct LeaveRoomResponse
{
	unsigned int status;

} LeaveRoomResponse;


typedef struct GetRoomStateResponse
{
	unsigned int status;
	unsigned int questionCount;
	bool hasGameBegun;
	vector<string> players;
	//answerTimeout - it doesnt say what var to use, probably time_t or int
} GetRoomStateResponse;


//Version 4
typedef struct LeaveGameResponse
{
	unsigned int status;

} LeaveGameResponse;


typedef struct GetQuestionResponse
{
	unsigned int status;
	string question;
	map<unsigned int, string> answers;

} GetQuestionResponse;


typedef struct SubmitAnswersResponse
{
	unsigned int status;
	unsigned int correctAnswer;

} SubmitAnswersResponse;

typedef struct SubmitQuestionResponse
{
	unsigned int status;

} SubmitQuestionResponse;


typedef struct GetGameResultResponse
{
	unsigned int status;
	vector<PlayerResults> results;

} GetGameResultResponse;

typedef struct PlayerFinishedResponse
{
	unsigned int status;

} PlayerFinishedResponse;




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


typedef struct GetPlayersInRoomRequest
{
	unsigned int roomId;

} GetPlayersInRoomRequest;


typedef struct JoinRoomRequest
{
	unsigned int roomId;

} JoinRoomRequest;


typedef struct  CreateRoomRequest
{
	string roomName;
	unsigned int maxUsers;
	unsigned int questionCount;
	unsigned int answerTimeOut;

} CreateRoomRequest;


typedef struct SubmitAnswerRequest
{
	unsigned int answerId;
	float avgAnsTime;

} SubmitAnswerRequest;

typedef struct SubmitQuestionRequest
{
	string question;
	string ans1;
	string ans2;
	string ans3;
	string correctAns;

} SubmitQuestionRequest;





