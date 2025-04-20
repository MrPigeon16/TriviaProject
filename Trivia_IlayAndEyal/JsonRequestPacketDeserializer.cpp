#include "JsonRequestPacketDeserializer.h"

loginRequest JsonRequestPacketDeserializer::deserializerLoginRequest(const vector<unsigned char> buffer)
{
	json j;
	loginRequest logReq;
	string vectorData(buffer.begin(),buffer.end()); // geting all the data from the vector to a string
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
