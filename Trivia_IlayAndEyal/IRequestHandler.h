#pragma once
#include <iostream>
#include <vector>
#include "structsNdefines.h"
using namespace std;



class IRequestHandler;



class IRequestHandler
{
public:
	virtual bool isRequestRelevant(RequestInfo req) const  = 0;
	virtual RequestResult handleRequest(RequestInfo info) const = 0;
private:

};

