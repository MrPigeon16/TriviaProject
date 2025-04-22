#include "JsonResponsePacketSerializer.h"

std::vector<unsigned char> JsonResponsePacketSerializer::serializeLoginResponse(LoginResponse login)
{
	json j;
	vector<unsigned char> buffer;
	j["status"] = login.status;
	std::string dumped = j.dump();  // Convert JSON to string
	buffer.insert(buffer.end(), dumped.begin(), dumped.end());
	//buffer.push_back(j);
	return buffer;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeSignUpResponse(SignupResponse signup)
{
	json j;
	vector<unsigned char> buffer;
	j["status"] = signup.status;
	std::string dumped = j.dump();  // Convert JSON to string
	buffer.insert(buffer.end(), dumped.begin(), dumped.end());
	//buffer.push_back(j);
	return buffer;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeErrorResponse(ErrorResponse errMessage)
{
	json j;
	vector<unsigned char> buffer;
	j["message:"] = errMessage.errMessage;
	buffer.push_back(j);
	return buffer;
}
