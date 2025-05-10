using System;
using System.IO;
using System.Linq;
using System.Net.Sockets;
using System.Text;
using System.Windows;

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

                const int headerSize = 5;
                byte[] header = ReadExact(stream, headerSize);

                byte messageCode = header[0];
                byte[] lengthBytes = header.Skip(1).Take(4).ToArray();
                if (BitConverter.IsLittleEndian)
                    Array.Reverse(lengthBytes);

                int contentLength = BitConverter.ToInt32(lengthBytes, 0);
                byte[] content = ReadExact(stream, contentLength);

                byte[] fullMessage = new byte[headerSize + contentLength];
                Buffer.BlockCopy(header, 0, fullMessage, 0, headerSize);
                Buffer.BlockCopy(content, 0, fullMessage, headerSize, contentLength);

                return fullMessage;
            }
            catch (Exception ex)
            {
                MessageBox.Show($"Receive failed: {ex.Message}", "Connection Error", MessageBoxButton.OK, MessageBoxImage.Error);
                return null;
            }
        }

        private byte[] ReadExact(Stream stream, int count)
        {
            byte[] buffer = new byte[count];
            int offset = 0;

            while (offset < count)
            {
                int read = stream.Read(buffer, offset, count - offset);
                if (read == 0)
                    throw new EndOfStreamException("Stream closed before expected number of bytes were read.");
                offset += read;
            }

            return buffer;
        }
    }
}
