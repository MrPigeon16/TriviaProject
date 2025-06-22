#pragma once
#include <iostream>
#include "CryptoAlgorithm.h"
#include "structsNdefines.h"
#include <vector>
#include <fstream>


using namespace std;
class OTPCryptoAlgorithm : public CryptoAlgorithm
{
public:
	
	std::string encrypt(std::string message) override;
	std::string decrypt(std::string message) override;


private:
	vector<char>readBinFile(int amountOfBytes);

};
