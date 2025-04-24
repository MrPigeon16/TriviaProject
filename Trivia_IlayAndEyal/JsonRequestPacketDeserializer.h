#pragma once
#include "json.hpp"
#include <iostream>
#include <ctime>
#include "IRequestHandler.h"
#include "structsNdefines.h"

using json = nlohmann::json;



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






class JsonRequestPacketDeserializer
{
public:
	static loginRequest deserializerLoginRequest(const vector<unsigned char> buffer);
	static signUpRequest deserializerSignupRequest(const vector<unsigned char> buffer);

private:



};