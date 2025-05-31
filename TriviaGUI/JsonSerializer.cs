using System;
using System.Collections.Generic;
using System.Text;
using Newtonsoft.Json;
using static TriviaGUI.respondsCodes;

namespace TriviaGUI
{
    public static class JsonSerializer
    {
        public static byte[] SerializeMessage(byte code, string payload)
        {

            byte[] jsonBytes = Encoding.UTF8.GetBytes(payload);
            byte[] lengthBytes = BitConverter.GetBytes(jsonBytes.Length);

            List<byte> fullMessage = new List<byte>
            {
                code
            };

            fullMessage.AddRange(lengthBytes);  
            fullMessage.AddRange(jsonBytes);    

            return fullMessage.ToArray();
        }


    }
}
