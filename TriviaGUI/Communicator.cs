using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Threading;
using System.Net.Sockets;




namespace TriviaGUI
{
    public class Communicator
    {
        private TcpClient client;
        private NetworkStream stream;
        private string serverIp;
        private int serverPort;

        public Communicator(string ip = "127.0.0.1", int port = 1234)
        {
            serverIp = ip;
            serverPort = port;
        }

        public bool Connect()
        {
            try
            {
                client = new TcpClient();
                client.Connect(serverIp, serverPort);
                stream = client.GetStream();
                return true;
            }
            catch (Exception e)
            {
                Console.WriteLine("ERROR: " + e);
                return false;
            }
        }

        public void Send(byte[] message)
        {
            if (stream == null) return;
            stream.Write(message, 0, message.Length);
            stream.Flush();
        }

        public string Receive()
        {
            if (stream == null) return "";

            byte[] buffer = new byte[2048];
            int bytesRead = stream.Read(buffer, 0, buffer.Length);
            return Encoding.ASCII.GetString(buffer, 0, bytesRead);
            
        }

        public void Close()
        {
            stream.Close();
            client.Close();
        }
    }
}
