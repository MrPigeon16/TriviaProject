#include "JsonRequestPacketDeserializer.h"

loginRequest JsonRequestPacketDeserializer::deserializerLoginRequest(const vector<unsigned char> buffer)
{
	json j;
	loginRequest logReq;
	string vectorData(buffer.begin(), buffer.end()); // geting all the data from the vector to a string
	json parseding = json::parse(vectorData); //create the json format to create the struct

	//generate the struct
	logReq.username = parseding["username"];
	logReq.password = parseding["password"];

	return logReq;
}

signUpRequest JsonRequestPacketDeserializer::deserializerSignupRequest(const vector<unsigned char> buffer)
{
	json j;
	signUpRequest signReq;
	string vectorData(buffer.begin(), buffer.end()); // geting all the data from the vector to a string
	json parseding = json::parse(vectorData); //create the json format to create the struct

	//generate the struct
	signReq.username = parseding["username"];
	signReq.password = parseding["password"];
	signReq.mail = parseding["mail"];

	return signReq;
	
}

GetPlayersInRoomRequest JsonRequestPacketDeserializer::deserializeGetPlayersInRoomRequest(const vector<unsigned char> buffer)
{
	json j;
	GetPlayersInRoomRequest playersInRoom;
	string vectorData(buffer.begin(), buffer.end());
	json parseding = json::parse(vectorData); //create the json format to create the struct


	playersInRoom.roomId = parseding["roomId"];
	
	return playersInRoom;
}

JoinRoomRequest JsonRequestPacketDeserializer::deserializeJoinRoomRequest(const vector<unsigned char> buffer)
{
	json j;
	JoinRoomRequest joinRoomReq;
	string vectorData(buffer.begin(), buffer.end());
	json parseding = json::parse(vectorData); //create the json format to create the struct
	joinRoomReq.roomId = parseding["roomId"];

	return joinRoomReq;


}

CreateRoomRequest JsonRequestPacketDeserializer::deserializeCreateRoomRequest(const vector<unsigned char> buffer)
{
	json j;
	CreateRoomRequest createRoomReq;
	string vectorData(buffer.begin(), buffer.end());
	json parseding = json::parse(vectorData); //create the json format to create the struct
	createRoomReq.answerTimeOut= parseding["answerTimeOut"];
	createRoomReq.maxUsers = parseding["maxUsers"];
	createRoomReq.questionCount = parseding["questionCount"];
	createRoomReq.roomName = parseding["roomName"];

	return createRoomReq;

}

SubmitAnswerRequest JsonRequestPacketDeserializer::deserializeSubmitAnswerRequest(const vector<unsigned char> buffer)
{
	json j;
	SubmitAnswerRequest submitAnswerReq;
	string vectorData(buffer.begin(), buffer.end());
	json parseding = json::parse(vectorData); //create the json format to create the struct
	submitAnswerReq.answerId = parseding["answerId"];

	return submitAnswerReq;
}
