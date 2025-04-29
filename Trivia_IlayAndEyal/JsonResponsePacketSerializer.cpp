#include "JsonResponsePacketSerializer.h"
	
std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(LoginResponse login)
{
	json j;
	vector<unsigned char> buffer;
	j["status"] = login.status;
	std::string dumped = j.dump();  // Convert JSON to string
	buffer.insert(buffer.end(), dumped.begin(), dumped.end());
	//buffer.push_back(j);
	return buffer;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(SignupResponse signup)
{
	json j;
	vector<unsigned char> buffer;
	j["status"] = signup.status;
	std::string dumped = j.dump();  // Convert JSON to string
	buffer.insert(buffer.end(), dumped.begin(), dumped.end());
	//buffer.push_back(j);
	return buffer;
}

std::vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(ErrorResponse errMessage)
{
	json j;
	vector<unsigned char> buffer;
	j["message:"] = errMessage.errMessage;
	buffer.push_back(j);
	return buffer;
}

vector<unsigned char> JsonResponsePacketSerializer::serializeResponse(const LogoutResponse logoutRes)
{
	return 
}

vector<unsigned char> JsonResponsePacketSerializer::messageCreator(const unsigned int resCode, string jsonMsg)
{
	std::vector<unsigned char> response_packet_bytes;

	response_packet_bytes.emplace_back(static_cast<unsigned char>(resCode))	
	
	vector<unsigned char> bytes_of_data_len = intToByte(jsonMsg.size());

	response_packet_bytes.insert(response_packet_bytes.end(), bytes_of_data_len.begin(), bytes_of_data_len.end())
	response_packet_bytes.insert(response_packet_bytes.end(), serializedData.begin(), serializedData.end());


}


vector<unsigned int> JsonResponsePacketSerializer::intToByte(const int num)
{
	unsigned int unsignedNum = static_cast<unsigned int>(num);
	return vector<unsigned int>{unsignedNum};
}

