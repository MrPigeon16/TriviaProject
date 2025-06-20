using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace TriviaGUI
{
    internal class respondsCodes
    {
        public enum resCodes
        {
            FAIL,
            SUCCESS,
            ROOM_IS_CLOSING,
            LOGIN_RESPONSE_CODE = 100,
            SIGNUP_RESPONSE_CODE,
            ERROER_RESPONSE_CODE,
            LOGOUT_RESPONSE_CODE,
            GET_ROOMS_RESPONSE_CODE,
            GET_PLAYERS_RESPONSE_CODE,
            GET_HIGHSCORE_RESPONSE_CODE,
            GET_PERSONAL_STATS_RESPONSE_CODE,
            JOIN_ROOM_RESPONSE_CODE,
            CREATE_ROOM_RESPONSE_CODE,
            CLOSE_ROOM_RESPONSE_CODE,
            START_GAME_RESPONSE_CODE,
            GET_ROOM_STATE_RESPONSE_CODE,
            LEAVE_ROOM_RESPONSE_CODE,
            LEAVE_GAME_RESPONSE_CODE,
            GET_QUESTION_RESPONSE_CODE,
            SUBMIT_ANSWER_RESPONSE_CODE,
            GET_GAME_RESULT_RESPONSE_CODE,
            ADD_QUESTION_RESPONSE_CODE,
            GAME_ENDED,

        }
    }
}
