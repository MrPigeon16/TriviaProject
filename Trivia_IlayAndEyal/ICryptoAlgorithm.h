#pragma once
#include <iostream>
#include "structsNdefines.h"

class ICryptoAlgorithm
{
public:
	virtual std::string encrypt(std::string message) = 0;
	virtual std::string decrypt(std::string message) = 0;

};