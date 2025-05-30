using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace TriviaGUI
{
    internal class requestCodes
    {

        public enum reqCodes
        {
            LOGIN_REQUEST_CODE = 100,
            SIGN_UP_REQUEST_CODE,
            CREATE_ROOM_REQUEST_CODE,
            GET_ROOMS_REQUEST_CODE,
            GET_USERS_IN_ROOM_REQUEST_CODE,
            GET_PLAYERS_REQUEST_CODE,
            GET_HIGHSCORE_REQUEST_CODE,
            JOIN_ROOM_REQUEST_CODE,
            LOGOUT_REQUEST_CODE,
            GET_PERSONAL_STATISTICS_REQUEST_CODE,
            GET_HIGH_SCORE_STATISTICS_REQUEST_CODE,
            CLOSE_ROOM_REQUEST_CODE,
            START_GAME_REQUEST_CODE,
            GET_ROOM_STATE_REQUEST_CODE,
            LEAVE_ROOM_REQUEST_CODE,
            LEAVE_GAME_REQUEST_CODE,
            GET_QUESTION_REQUEST_CODE,
            SUBMIT_ANSWER_REQUEST_CODE,
            EXIT_CLIENT_REQUEST_CODE,
            GET_GAME_RESULT_REQUEST_CODE,
            ADD_QUESTION_REQUEST_CODE,


        }
    }
}
