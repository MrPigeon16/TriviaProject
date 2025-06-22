#pragma once
#include <iostream>
#include "ICryptoAlgorithm.h"
#include "structsNdefines.h"
#include <vector>
#include <fstream>
#define PATH "D:\\magshimim\\trivia_illay\\holdBinFile\\key.bin"

using namespace std;
class OTPCryptoAlgorithm : public ICryptoAlgorithm
{
public:
	
	std::string encrypt(std::string message) override;
	std::string decrypt(std::string message) override;


private:
	vector<char>readBinFile(int amountOfBytes);
	void createNewBinFile();
};
