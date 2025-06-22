#include "JsonRequestPacketDeserializer.h"

ErrorResponse JsonRequestPacketDeserializer::deserializerErrorRequest(const vector<unsigned char> buffer)
{
	json j;
	ErrorResponse error;
	string vectorData(buffer.begin(), buffer.end()); // geting all the data from the vector to a string
	json parseding = json::parse(vectorData); //create the json format to create the struct

	error.errMessage = parseding["Error"];

	return error;
}

loginRequest JsonRequestPacketDeserializer::deserializerLoginRequest(const vector<unsigned char>& buffer)
{

	json j;
	loginRequest logReq;
	string vectorData(buffer.begin(), buffer.end()); // geting all the data from the vector to a string
	json parseding = json::parse(vectorData); //create the json format to create the struct

	//generate the struct
	logReq.username = parseding["Username"];
	logReq.password = parseding["Password"];

	return logReq;

}


signUpRequest JsonRequestPacketDeserializer::deserializerSignupRequest(const vector<unsigned char> buffer)
{
	json j;
	signUpRequest signReq;
	string vectorData(buffer.begin(), buffer.end()); // geting all the data from the vector to a string
	json parseding = json::parse(vectorData); //create the json format to create the struct

	//generate the struct
	signReq.username = parseding["Username"];
	signReq.password = parseding["Password"];
	signReq.mail = parseding["Mail"];

	return signReq;
	
}

GetPlayersInRoomRequest JsonRequestPacketDeserializer::deserializeGetPlayersInRoomRequest(const vector<unsigned char> buffer)
{
	json j;
	GetPlayersInRoomRequest playersInRoom;
	string vectorData(buffer.begin(), buffer.end());

	playersInRoom.roomId = stoul(vectorData);
	
	return playersInRoom;
}

JoinRoomRequest JsonRequestPacketDeserializer::deserializeJoinRoomRequest(const vector<unsigned char> buffer)
{
	json j;
	JoinRoomRequest joinRoomReq;
	string vectorData(buffer.begin(), buffer.end());
	json parseding = json::parse(vectorData); //create the json format to create the struct
	joinRoomReq.roomId = stoul(vectorData);

	return joinRoomReq;


}

CreateRoomRequest JsonRequestPacketDeserializer::deserializeCreateRoomRequest(const vector<unsigned char> buffer)
{
	json j;
	CreateRoomRequest createRoomReq;
	string vectorData(buffer.begin(), buffer.end());
	json parseding = json::parse(vectorData); //create the json format to create the struct


	createRoomReq.answerTimeOut= parseding["AnswerTimeOut"];
	createRoomReq.maxUsers = parseding["MaxUsers"];
	createRoomReq.questionCount = parseding["QuestionCount"];
	createRoomReq.roomName = parseding["RoomName"];

	return createRoomReq;

}

SubmitAnswerRequest JsonRequestPacketDeserializer::deserializeSubmitAnswerRequest(const vector<unsigned char> buffer)
{
	json j;
	SubmitAnswerRequest submitAnswerReq;
	string vectorData(buffer.begin(), buffer.end());
	json parseding = json::parse(vectorData); //create the json format to create the struct
	submitAnswerReq.answerId = parseding["answerId"];
	submitAnswerReq.avgAnsTime = parseding["avgAnsTime"];

	return submitAnswerReq;
}

SubmitQuestionRequest JsonRequestPacketDeserializer::deserializeSubmitQuestionRequest(const vector<unsigned char> buffer)
{
	json j;
	SubmitQuestionRequest submitQuestionReq;
	string vectorData(buffer.begin(), buffer.end());
	json parseding = json::parse(vectorData); //create the json format to create the struct
	submitQuestionReq.question = parseding["question"];
	submitQuestionReq.ans1 = parseding["ans1"];
	submitQuestionReq.ans2 = parseding["ans2"];
	submitQuestionReq.ans3 = parseding["ans3"];
	submitQuestionReq.correctAns = parseding["correctAns"];

	return submitQuestionReq;
}
