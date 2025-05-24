using System;
using System.IO;
using System.Linq;
using System.Net.Sockets;
using System.Text;
using System.Windows;


/*
 1 byte for the code

4 bytes for the message length

N bytes for the message itself, determined by the message length

 */

namespace TriviaGUI
{
    public class Communicator
    {
        private TcpClient clientSocket;
        private NetworkStream stream;
        private readonly string serverIp;
        private readonly int serverPort;

        public Communicator(string ip = "127.0.0.1", int port = 1234)
        {
            serverIp = ip;
            serverPort = port;
        }

        public bool Connect()
        {
            try
            {
                clientSocket = new TcpClient();
                clientSocket.Connect(serverIp, serverPort);
                stream = clientSocket.GetStream();
                return true;
            }
            catch (Exception e)
            {
                MessageBox.Show("Connection failed: " + e.Message, "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                return false;
            }
        }

        public void Send(byte[] message)
        {
            try
            {
                if (clientSocket == null || !clientSocket.Connected)
                    throw new InvalidOperationException("Client is not connected.");

                stream.Write(message, 0, message.Length);
                stream.Flush();
            }
            catch (Exception ex)
            {
                MessageBox.Show("Send failed: " + ex.Message, "Connection Error", MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }


        public byte[] Receive()
        {
            try
            {
                if (clientSocket == null || !clientSocket.Connected)
                    throw new InvalidOperationException("Client is not connected.");

                // Read the message code (1 byte)
                byte[] messageCode = new byte[1];
                int bytesRead = stream.Read(messageCode, 0, 1);
                if (bytesRead != 1)
                    throw new IOException("Failed to read the message code.");

                // Read the message length (4 bytes)
                byte[] messageLengthBuffer = new byte[4];
                bytesRead = stream.Read(messageLengthBuffer, 0, 4);
                if (bytesRead != 4)
                    throw new IOException("Failed to read the message length.");

                string str  = Encoding.UTF8.GetString(messageLengthBuffer);
                int messageLength = int.Parse(str);


                // Read the message content
                byte[] messageBuffer = new byte[messageLength];
                int totalRead = 0;

                while (totalRead < messageLength)
                {
                    int read = stream.Read(messageBuffer, totalRead, messageLength - totalRead);
                    if (read <= 0)
                        throw new IOException("Connection closed unexpectedly.");

                    totalRead += read;
                }

                // Combine all code + length + message
                byte[] fullMessage = new byte[1 + 4 + messageLength];
                messageCode.CopyTo(fullMessage, 0);
                messageLengthBuffer.CopyTo(fullMessage, 1);
                messageBuffer.CopyTo(fullMessage, 5);

                return fullMessage;
            }
            catch (Exception ex)
            {
                MessageBox.Show($"Receive failed: {ex.Message}", "Connection Error", MessageBoxButton.OK, MessageBoxImage.Error);
                return null;
            }
        }



    }
}
