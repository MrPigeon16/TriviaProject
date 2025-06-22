using System;
using System.Collections.Generic;
using System.IO;
using System.Security.Cryptography;

public class OTPCryptoAlgorithm
{
    private const string PATH = @"D:\magshimim\trivia_illay\holdBinFile\key.bin";

    public static string Encrypt(string message)
    {
        int messageLen = message.Length;
        byte[] charMessage = System.Text.Encoding.UTF8.GetBytes(message);
        byte[] key = ReadBinFile(messageLen);
        byte[] encryptedMessage = new byte[messageLen];

        for (int i = 0; i < messageLen; i++)
        {
            encryptedMessage[i] = (byte)(charMessage[i] ^ key[i]);
        }

        return System.Text.Encoding.UTF8.GetString(encryptedMessage);
    }

    public static string Decrypt(string message)
    {
        string decryptedMessage = Encrypt(message); 
        if (!CreateNewBinFile())
        {
            throw new Exception("Cannot create new bin file");
        }
        return decryptedMessage;
    }

    private static byte[] ReadBinFile(int amountOfBytes)
    {
        byte[] buffer = new byte[amountOfBytes];
        using (FileStream fs = new FileStream(PATH, FileMode.Open, FileAccess.Read))
        {
            fs.Read(buffer, 0, amountOfBytes);
        }
        return buffer;
    }

    private static bool CreateNewBinFile()
    {
        try
        {
            byte[] bytes = new byte[102400]; // 0.1MB
            using (RandomNumberGenerator rng = RandomNumberGenerator.Create())
            {
                rng.GetBytes(bytes);
            }
            File.WriteAllBytes(PATH, bytes);
            return true;
        }
        catch
        {
            return false;
        }
    }
}
