using System;
using System.Collections.Generic;


namespace TriviaGUI
{

    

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

    public class SubmitAnswerRequest
    {
        public int answerId { get; set; }
        public float avgAnsTime { get; set; }
    }

    public class SubmitQuestionRequest
    {
        public string question { get; set; }
        public string ans1 { get; set; }
        public string ans2 { get; set; }
        public string ans3 { get; set; }
        public string correctAns { get; set; }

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
        public int ID { get; set; }
        public string Name { get; set; }
        public int MaxPlayers { get; set; }
        public int NumOfQustionInGame { get; set; }
        public int TimePerQustion { get; set; }
        public int Status { get; set; }
    }

    public class LeaveRoomResponse
    {
        public int Status { get; set; }
    }


    public class GetRoomsResponse
    {
        public int Status { get; set; }
        public List<RoomData> Rooms { get; set; }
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
    public class  CloseRoomResponse
    {
        public int Status { get; set; }
    }

    public class PlayerFinishedResponse
    {
        public int Status { get; set; }
    }


    public class GetStateRoomResponse
    {
        public int status { get; set; } // 0 - open, 1 - in progress, 2 - closed
        public int questionCount { get; set; }
        public List<string> players { get; set; }
        public bool hasGameBegun { get; set; }

    }

}

public class StartGameResponse
{
    public int Status { get; set; }
}

public class LeaveGameResponse
{
    public int Status { get; set; }
}

public class GetQuestionResponse
{
    public int Status { get; set; }
    public string Question { get; set; }
    public Dictionary<int, string> Answers { get; set; }
}

public class PlayerResult
{
    public string userName { get; set; }
    public int correctAnsCount { get; set; }
    public int wrongAnsCount { get; set; }
    public float averageAnswerTime { get; set; }
}

public class GetGameResultRespone
{
    public int Status { get; set; }
    public List<PlayerResult> results { get; set; }
}
public class SubmitAnswerResponse
{
    public int Status { get; set; }
    public int correctAnswer { get; set; }
}

public class SubmitQuestionResponse
{
    public int Status { get; set; }
}