#pragma once
#include "json.hpp"
#include <iostream>
#include <ctime>
#include "IRequestHandler.h"
#include "structsNdefines.h"

using json = nlohmann::json;


class JsonRequestPacketDeserializer
{
public:

	static ErrorResponse deserializerErrorRequest(const vector<unsigned char> buffer);
	static loginRequest deserializerLoginRequest(const vector<unsigned char>& buffer);
	static signUpRequest deserializerSignupRequest(const vector<unsigned char> buffer);
	static GetPlayersInRoomRequest deserializeGetPlayersInRoomRequest(const vector<unsigned char> buffer);
	static JoinRoomRequest deserializeJoinRoomRequest(const vector<unsigned char> buffer);
	static CreateRoomRequest deserializeCreateRoomRequest(const vector<unsigned char> buffer);
	static SubmitAnswerRequest deserializeSubmitAnswerRequest(const vector<unsigned char> buffer);
	static SubmitQuestionRequest deserializeSubmitQuestionRequest(const vector<unsigned char> buffer);


private:
	


};