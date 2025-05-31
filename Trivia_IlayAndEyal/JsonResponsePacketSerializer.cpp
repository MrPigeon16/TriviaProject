#include "JsonResponsePacketSerializer.h"
	
std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(LoginResponse login)
{
	json j;
	j["status"] = login.status;
	return messageCreator(LOGIN_RESPONSE_CODE, j);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(SignupResponse signup)
{
	json j;
	j["status"] = signup.status;
	return messageCreator(SIGNUP_RESPONSE_CODE, j);
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(ErrorResponse errMessage)
{
	json j;
	j["message"] = errMessage.errMessage;
	return messageCreator(ERROR_RESPONSE_CODE, j);
}

vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const LogoutResponse logoutRes)
{
	json j;
	j["status"] = logoutRes.status;
	return messageCreator(LOGOUT_RESPONSE_CODE, j);
}

vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetRoomsResponse getRoomRes)
{
	json j;
	j["status"] = getRoomRes.status;
	j["rooms"] = json::array();
	for (RoomData roomData : getRoomRes.rooms)
	{
		json jsonForEachRoom;
		jsonForEachRoom["room"]["id"] = roomData.id;
		jsonForEachRoom["room"]["isActive"] = roomData.status;
		jsonForEachRoom["room"]["maxPlayers"] = roomData.maxPlayers;
		jsonForEachRoom["room"]["name"] = roomData.name;
		jsonForEachRoom["room"]["numOfQuestionsinGame"] = roomData.numOfQustionInGame;
		jsonForEachRoom["room"]["timePerQuestion"] = roomData.timePerQustion;
		j["rooms"].push_back(jsonForEachRoom);;
	}
	return messageCreator(GET_ROOMS_RESPONSE_CODE, j);
}

vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetPlayersInRoomResponse getPlayersInRoomRes)
{
	json j;
	json jsonResponse;

	j = json::array();
	for (string player : getPlayersInRoomRes.players)
	{
		json jsonRoom;
		jsonRoom["player"] = player;
		jsonResponse.push_back(jsonRoom);
	}
	return messageCreator(GET_PLAYERS_RESPONSE_CODE, j);
}

vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetHighScoreResponse getHighScoreRes)
{
	json j;
	j["status"] = getHighScoreRes.status;
	j["userStatistics"] = json::array();
	for (string statistic : getHighScoreRes.statistics)
	{
		json jsonStatistic;
		jsonStatistic["statistic"] = statistic;
		j["userStatistics"].push_back(jsonStatistic);
		
	}
	return messageCreator(GET_HIGHSCORE_RESPONSE_CODE, j);
	
}

vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetPersonalStatsResponse getPersonalStatsRes)
{
	json j;
	j["status"] = getPersonalStatsRes.status;
	j["userStatistics"] = json::array();
	for (string statistic : getPersonalStatsRes.statistics)
	{
		json jsonStatistic;
		jsonStatistic["statistic"] = statistic;
		j["userStatistics"].push_back(jsonStatistic);

	}
	return messageCreator(GET_PERSONAL_STATS_RESPONSE_CODE, j);
	
}

vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const JoinRoomResponse joinRoomRes)
{
	json j;
	j["status"] = joinRoomRes.status;
	return messageCreator(JOIN_ROOM_RESPONSE_CODE, j);
}

vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const CreateRoomResponse createRoomRes)
{
	
	json j;
	j["status"] = createRoomRes.status;
	return messageCreator(CREATE_ROOM_RESPONSE_CODE, j);
}

vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const CloseRoomResponse closeRoomResponse)
{
	json j;
	j["status"] = closeRoomResponse.status;
	return messageCreator(CLOSE_ROOM_RESPONSE_CODE, j);
}

vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const StartGameResponse startGameRespone)
{
	json j;
	j["status"] = startGameRespone.status;
	return messageCreator(START_GAME_RESPONSE_CODE, j);
}

vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const LeaveRoomResponse leaveRoomResponse)
{
	json j;
	j["status"] = leaveRoomResponse.status;
	return messageCreator(LEAVE_ROOM_RESPONSE_CODE, j);
}

vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetRoomStateResponse getRoomStateResponse)
{
	json j;
	j["status"] = getRoomStateResponse.status;
	j["questionCount"] = getRoomStateResponse.questionCount;
	j["hasGameBegun"] = getRoomStateResponse.hasGameBegun;
	//j["answerTimeout"] = getRoomStateResponse.answerTimeout;
	j["players"] = json::array();
	for (string player : getRoomStateResponse.players)
	{
		json jsonPlayer;
		jsonPlayer["player"] = player;
		j["players"].push_back(jsonPlayer);

	}
	return messageCreator(GET_ROOM_STATE_RESPONSE_CODE, j);
}

vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetGameResultResponse getGameResultResponse)
{
	json j;
	j["status"] = getGameResultResponse.status;
	j["results"] = json::array();
	for (PlayerResults result : getGameResultResponse.results)
	{
		json jsonPlayer;
		jsonPlayer["username"] = result.username;
		jsonPlayer["correctAnswerCount"] = result.correctAnswerCount;
		jsonPlayer["wrongAnswerCount"] = result.wrongAnswerCount;
		jsonPlayer["averageAnswerTime"] = result.avgAnswerTime;
		j["results"].push_back(jsonPlayer);
	}
	return messageCreator(GET_GAME_RESULT_RESPONSE_CODE, j);
}

vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const SubmitAnswersResponse submitAnswersResponse)
{
	json j;
	j["status"] = submitAnswersResponse.status;
	j["correctAnswer"] = submitAnswersResponse.correctAnswer;
	return messageCreator(SUBMIT_ANSWER_RESPONSE_CODE, j);
}

vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const GetQuestionResponse getQuestionResponse)
{
	json j;
	j["status"] = getQuestionResponse.status;
	j["question"] = getQuestionResponse.question;
	for (auto& it : getQuestionResponse.answers) {
		j["answers"][std::to_string(it.first)] = it.second;
	}
	return messageCreator(GET_QUESTION_RESPONSE_CODE, j);
}

vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const LeaveGameResponse leaveGameResponse)
{
	json j;
	j["status"] = leaveGameResponse.status;
	return messageCreator(LEAVE_GAME_RESPONSE_CODE, j);
}


/*
Function will create full message with padding and return a vector with it
*/
vector<unsigned char> JsonResponsePacketSerializer::messageCreator(const int response_number, const json jsonMsg)
{
	vector<unsigned char> message;
	//Convert the json to string
	string jsonInString = jsonMsg.dump();
	// Adding code to the vector
	message.push_back(static_cast<unsigned char>(response_number));

	// Adding len with padding to the message
	paddingToLen(to_string(jsonInString.length()), message);
	// Adding the message
	message.insert(message.end(), jsonInString.begin(), jsonInString.end());

	return message;
}


/*
Function adding the len of the message with padding if needed
*/
void JsonResponsePacketSerializer::paddingToLen(const std::string& codeLen, std::vector<unsigned char>& x)
{
	std::string padded = codeLen; 
	int paddingNeeded = CODE_LENGTH_LEN - padded.length();
	if (paddingNeeded > 0)
	{
		padded = std::string(paddingNeeded, '0') + padded;
	}

	// Add characters to the vector
	for (int i = 0; i < CODE_LENGTH_LEN; ++i)
	{
		x.push_back(static_cast<unsigned char>(padded[i]));
	}
}

