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
            return SerializeMessage((byte)requestCodes.reqCodes.LOGIN_REQUEST_CODE, login);
        }

        public static byte[] SerializeSignupRequest(SignupRequest signup)
        {
            return SerializeMessage((byte)requestCodes.reqCodes.SIGN_UP_REQUEST_CODE, signup);
        }

        public static byte[] SerializeCreateRoomRequest(CreateRoomRequest createRoom)
        {
            return SerializeMessage((byte)requestCodes.reqCodes.CREATE_ROOM_REQUEST_CODE, createRoom);
        }

        public static byte[] SerializeJoinRoomRequest(JoinRoomRequest joinRoom)
        {
            return SerializeMessage((byte)requestCodes.reqCodes.JOIN_ROOM_REQUEST_CODE, joinRoom);
        }

        public static byte[] SerializeGetRoomsRequest(getAvaliableRoomsRequest roomReq)
        {
            return SerializeMessage((byte)requestCodes.reqCodes.GET_ROOMS_REQUEST_CODE, roomReq);
        }

        public static byte[] SerializeGetPlayersInRoomRequest(GetPlayersInRoomRequest playersInRoom)
        {
            return SerializeMessage((byte)requestCodes.reqCodes.GET_USERS_IN_ROOM_REQUEST_CODE, playersInRoom);
        }        
        
        public static byte[] SerializeLogoutRequest(LogoutRequest logout)
        {
            return SerializeMessage((byte)requestCodes.reqCodes.LOGOUT_REQUEST_CODE, logout);
        }

        //public static byte[] SerializeGetHighScoreResponse(GetHighScoreResponse highScore)
        //{
        //    return SerializeMessage((byte)Codes.GET_HIGHSCORE_RESPONSE, highScore);
        //}

        //public static byte[] SerializeGetPersonalStatsResponse(GetPersonalStatsResponse personalStats)
        //{
        //    return SerializeMessage((byte)Codes.GET_PERSONAL_STATS_RESPONSE, personalStats);
        //}

        //public static byte[] SerializeErrorResponse(ErrorResponse error)
        //{
        //    return SerializeMessage((byte)Codes.ERROR_RESPONSE_CODE, error);
        //}
    }
}
