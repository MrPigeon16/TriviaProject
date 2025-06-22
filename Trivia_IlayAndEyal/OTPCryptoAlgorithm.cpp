#include "OTPCryptoAlgorithm.h"
std::string OTPCryptoAlgorithm::encrypt(std::string message)
{
	int messageLen = message.length();
	const char* charMessage = message.c_str();
	vector<char> key = readBinFile(messageLen);
	vector<char> encryptedMessage(messageLen);
	
	for (int i = 0; i < messageLen; i++)
	{
		encryptedMessage[i] =  charMessage[i] ^ key[i];
	}
	
	return string(encryptedMessage.begin(), encryptedMessage.end());


}

std::string OTPCryptoAlgorithm::decrypt(std::string message)
{
	int messageLen = message.length();
	const char* charMessage = message.c_str();
	vector<char> key = readBinFile(messageLen);
	vector<char> encryptedMessage(messageLen);

	for (int i = 0; i < messageLen; i++)
	{
		encryptedMessage[i] = charMessage[i] ^ key[i];
	}
	
	if (!(createNewBinFile()))
	{
		throw "Cannot create new bin file";
	}
	return string(encryptedMessage.begin(), encryptedMessage.end());
	
}



vector<char> OTPCryptoAlgorithm::readBinFile(int amountOfBytes)
{
	
	vector<char> buffer(amountOfBytes);
	std::ifstream inputFile(PATH, std::ios::in | std::ios::binary);
	inputFile.read(buffer.data(), amountOfBytes);
	inputFile.close();
	return buffer;


}


bool OTPCryptoAlgorithm::createNewBinFile()
{
	std::string path = "D:\\magshimim\\trivia_illay\\holdBinFile\\key.bin";
	std::string powerShellCommand = "$bytes = New-Object byte[] (0.1MB)\n[System.Security.Cryptography.RandomNumberGenerator]::Create().GetBytes($bytes)\n[System.IO.File]::WriteAllBytes('" + path + "', $bytes)";
	int result = system(powerShellCommand.c_str());
	return (bool)result;
}

