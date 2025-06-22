#include "OTPCryptoAlgorithm.h"
std::string OTPCryptoAlgorithm::encrypt(std::string message)
{
	int messageLen = message.length();
	vector<char> key = readBinFile(messageLen);
	const char* charMessage = message.c_str();
	vector<char> encryptedMessage(messageLen);
	
	for (int i = 0; i < messageLen; i++)
	{
		encryptedMessage[i] = key[i] ^ charMessage[i];
	}
	
	return string(encryptedMessage.begin(), encryptedMessage.end());

	


}

vector<char> OTPCryptoAlgorithm::readBinFile(int amountOfBytes)
{
	
	vector<char> buffer(amountOfBytes);
	std::ifstream inputFile("key.bin", std::ios::in | std::ios::binary);
	inputFile.read(buffer.data(), amountOfBytes);
	inputFile.close();
	return buffer;


}
