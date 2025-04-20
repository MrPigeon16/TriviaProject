#pragma once
#include <fstream>
#include "json.hpp"
#include <iostream>
#include <vector>

using json = nlohmann::json;
using namespace std;

struct LoginResponse
{
	 unsigned int status;

}typedef LoginResponse;

struct SignupResponse
{
	unsigned int status;

}typedef SignupResponse;

struct ErrorResponse
{
	string errMessage;

}typedef ErrorResponse;


class JsonResponsePacketSerializer
{
public:



	static std::vector<unsigned char> serializeLoginResponse(LoginResponse login);
	static std::vector<unsigned char> serializeSignUpResponse(SignupResponse signup);
	static std::vector<unsigned char> serializeErrorResponse(ErrorResponse errMessage);
		

private:
	//add something if needed

};