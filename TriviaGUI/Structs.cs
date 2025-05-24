using System;
using System.Collections.Generic;

namespace TriviaGUI
{
    //public enum Codes
    //{
    //    FAIL_RESPONDS,
    //    SUCCESS_RESPONSE,
    //    LOGIN_RESPONSE_CODE = 100,
    //    SIGNUP_RESPONSE_CODE,
    //    ERROR_RESPONSE_CODE,
    //    LOGOUT_RESPONSE,
    //    GET_ROOMS_RESPONSE,
    //    GET_PLAYERS_RESPONSE,
    //    GET_HIGHSCORE_RESPONSE,
    //    GET_PERSONAL_STATS_RESPONSE,
    //    JOIN_ROOM_RESPONSE,
    //    CREATE_ROOM_RESPONSE,
    //    CLOSE_ROOM_RESPONSE,
    //    START_GAME_RESPONSE,
    //    GET_ROOM_RESPONSE,
    //    LEAVE_ROOM_RESPONSE,
    //    LEAVE_GAME_RESPONSE,
    //    GET_QUESTION_RESPONSE,
    //    SUBMIT_ANSWER_RESPONSE,
    //    GET_GAME_RESULT_RESPONSE,
    //    ADD_QUESTION_RESPONSE
    //}

    public class Message
    {
        public byte Code { get; set; }
        public int Length { get; set; }
        public string Payload { get; set; }
    }

    // Request Models
    public class LoginRequest
    {
        public string Username { get; set; }
        public string Password { get; set; }
    }

    public class SignupRequest
    {
        public string Username { get; set; }
        public string Password { get; set; }
        public string Mail { get; set; }
    }

    
    // in the waiting room, the player can see the rooms that are available
    public class GetPlayersInRoomRequest
    {
        public uint RoomId { get; set; }
    }

    public class JoinRoomRequest
    {
        public int RoomId { get; set; }
    }

    public class CreateRoomRequest
    {
        public string RoomName { get; set; }
        public int MaxUsers { get; set; }
        public int QuestionCount { get; set; }
        public int AnswerTimeOut { get; set; }
    }

    public class getAvaliableRoomsRequest
    { 
        public string GetRooms { get; set;}
    }


    public class LogoutRequest
    {
        public string Logout { get; set; }

    }
    // Response Models
    public class LoginResponse
    {
        public int Status { get; set; }
    }

    public class SignupResponse
    {
        public int Status { get; set; }
    }

    public class ErrorResponse
    {
        public string ErrMessage { get; set; }
    }

    public class LogoutResponse
    {
        public int Status { get; set; }
    }

    public class RoomData
    {
        public int Id { get; set; }
        public string Name { get; set; }
        public int MaxPlayers { get; set; }
        public int NumOfQustionInGame { get; set; }
        public int TimePerQustion { get; set; }
        public int Status { get; set; }
    }

    //when the player wants to see the rooms that are available
    public class eachRoom
    {
        public RoomData Room { get; set; }
    }

    public class GetRoomsResponse
    {
        public int Status { get; set; }
        public eachRoom[] Rooms { get; set; }
    }

    public class GetPlayersInRoomResponse
    {
        public List<string> Players { get; set; }
    }

    public class GetHighScoreResponse
    {
        public uint Status { get; set; }
        public List<string> Statistics { get; set; }
    }

    public class GetPersonalStatsResponse
    {
        public int Status { get; set; }
        public List<string> Statistics { get; set; }
    }

    public class JoinRoomResponse
    {
        public int Status { get; set; }
    }

    public class CreateRoomResponse
    {
        public int Status { get; set; }
    }
}
