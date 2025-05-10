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
            LOGIN = 100, 
            SIGNUP,
            ERROER,
            LOGOUT,
            GET_ROOMS,
            GET_PLAYERS,
            GET_HIGHSCORE,
            GET_PERSONAL_STATS,
            JOIN_ROOM,
            CREATE_ROOM,
            CLOSE_ROOM,
            START_GAME,
            GET_ROOM_STATE,
            LEAVE_ROOM,
            LEAVE_GAME,
            GET_QUESTION,
            SUBMIT_ANSWER,
            GET_GAME_RESULT,
            ADD_QUESTION,

        }
    }
}
