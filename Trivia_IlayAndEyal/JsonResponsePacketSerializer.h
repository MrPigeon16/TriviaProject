#pragma once
#include <fstream>
#include "json.hpp"
#include <iostream>
#include <vector>
#include <algorithm>
#include "structsNdefines.h"

using json = nlohmann::json;
using namespace std;




class JsonResponsePacketSerializer
{
public:

	static vector<unsigned char> serializeResponse(const LoginResponse login);
	static vector<unsigned char> serializeResponse(const SignupResponse signup);
	static vector<unsigned char> serializeResponse(const ErrorResponse errMessage);
	static vector<unsigned char> serializeResponse(const LogoutResponse logoutRes);
	static vector<unsigned char> serializeResponse(const GetRoomsResponse getRoomRes);
	static vector<unsigned char> serializeResponse(const GetPlayersInRoomResponse getPlayersInRoomRes);
	static vector<unsigned char> serializeResponse(const GetHighScoreResponse getHighScoreRes);
	static vector<unsigned char> serializeResponse(const GetPersonalStatsResponse getPersonalStatsRes);
	static vector<unsigned char> serializeResponse(const JoinRoomResponse joinRoomRes);
	static vector<unsigned char> serializeResponse(const CreateRoomResponse  response);



private:
	static vector<unsigned char> messageCreator(const int response_number, const json jsonMsg);
	static void paddingToLen(const std::string& codeLen, std::vector<unsigned char>& x);



};