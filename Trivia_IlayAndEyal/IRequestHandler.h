#pragma once
#include <iostream>
#include <vector>
using namespace std;

enum triviaCodes
{
	loginCode=1,
	signUpCode,
};

class IRequestHandler;

typedef struct RequestResult
{
	vector<unsigned char> buffer;
	IRequestHandler* newNextHandler;

}RequestResult;

typedef struct RequestInfo
{
	int messageCode;
	time_t currentTime;
	vector<unsigned char> messageContenct;

}RequestInfo;


class IRequestHandler
{
public:
	virtual bool isRequestRelevant(RequestInfo req) const  = 0;
	virtual RequestResult handleRequest(RequestInfo info) const = 0;
private:

};

