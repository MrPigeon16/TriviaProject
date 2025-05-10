using System;
using System.Collections.Generic;
using System.Text;
using Newtonsoft.Json;

namespace TriviaGUI
{
    public static class JsonSerializer
    {
        public static byte[] SerializeMessage(byte code, object payload)
        {
            string json = JsonConvert.SerializeObject(payload);
            byte[] jsonBytes = Encoding.UTF8.GetBytes(json);
            byte[] lengthBytes = BitConverter.GetBytes(jsonBytes.Length);

            List<byte> fullMessage = new List<byte>
            {
                code
            };

            fullMessage.AddRange(lengthBytes);  
            fullMessage.AddRange(jsonBytes);    

            return fullMessage.ToArray();
        }

        // Serialize specific requests
        public static byte[] SerializeLoginRequest(LoginRequest login)
        {
            return SerializeMessage((byte)Codes.LOGIN_RESPONSE_CODE, login);
        }

        public static byte[] SerializeSignupRequest(SignupRequest signup)
        {
            return SerializeMessage((byte)Codes.SIGNUP_RESPONSE_CODE, signup);
        }

        public static byte[] SerializeCreateRoomRequest(CreateRoomRequest createRoom)
        {
            return SerializeMessage((byte)Codes.CREATE_ROOM_RESPONSE, createRoom);
        }

        public static byte[] SerializeJoinRoomRequest(JoinRoomRequest joinRoom)
        {
            return SerializeMessage((byte)Codes.JOIN_ROOM_RESPONSE, joinRoom);
        }

        public static byte[] SerializeGetRoomsResponse(GetRoomsResponse getRooms)
        {
            return SerializeMessage((byte)Codes.GET_ROOMS_RESPONSE, getRooms);
        }

        public static byte[] SerializeGetPlayersInRoomResponse(GetPlayersInRoomResponse playersInRoom)
        {
            return SerializeMessage((byte)Codes.GET_PLAYERS_RESPONSE, playersInRoom);
        }

        public static byte[] SerializeGetHighScoreResponse(GetHighScoreResponse highScore)
        {
            return SerializeMessage((byte)Codes.GET_HIGHSCORE_RESPONSE, highScore);
        }

        public static byte[] SerializeGetPersonalStatsResponse(GetPersonalStatsResponse personalStats)
        {
            return SerializeMessage((byte)Codes.GET_PERSONAL_STATS_RESPONSE, personalStats);
        }

        public static byte[] SerializeErrorResponse(ErrorResponse error)
        {
            return SerializeMessage((byte)Codes.ERROR_RESPONSE_CODE, error);
        }
    }
}
