#pragma once
#include "json.hpp"
#include <iostream>
#include <vector>
#include <ctime>

using json = nlohmann::json;
using namespace std;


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

typedef struct RequestInfo
{
	int messageCode;
	time_t currentTime;
	vector<unsigned char> messageContenct;

}RequestInfo;

typedef struct RequestResult
{
	vector<unsigned char> message;
	//IRequestHandler* newNextHandler; <-- when merge with MTServer

}RequestResult;


class JsonRequestPacketDeserializer
{
public:
	static loginRequest deserializeLoginRequest(const vector<unsigned char> buffer);
	static signUpRequest deserializerSignupRequest(const vector<unsigned char> buffer);

private:

};