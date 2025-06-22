#include "OTPCryptoAlgorithm.h"

std::string OTPCryptoAlgorithm::encrypt(std::string message)
{
	return std::string();
}

vector<unsigned char> OTPCryptoAlgorithm::readBinFile(int amountOfBytes)
{
	char* buffer;
	buffer = new char[amountOfBytes];
	std::ifstream inputFile("key.bin", std::ios::in | std::ios::binary);
	inputFile.read(buffer, sizeof(buffer))



	return vector<unsigned char>();

	delete[] buffer;
}
