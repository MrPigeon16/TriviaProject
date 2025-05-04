using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Text.Json;
using Newtonsoft.Json;

namespace TriviaGUI
{
    public static class JsonSerializer
    {
        public static byte[] SerializeLoginRequest(LoginRequest login)
        {
            string json = JsonConvert.SerializeObject(login);
            return CreateMessage(1, json); 
        }

        public static byte[] SerializeSignupRequest(SignupRequest signup)
        {
            string json = JsonConvert.SerializeObject(signup);
            return CreateMessage(2, json);
        }

        public static byte[] CreateMessage(int msgCode, string jsonMessage)
        {
            List<byte> fullMessage = new List<byte>();

            // need to add message serialization

            return fullMessage.ToArray();
        }
    }
}
