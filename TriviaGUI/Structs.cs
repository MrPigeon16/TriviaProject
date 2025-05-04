using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace TriviaGUI
{
    public class LoginRequest
    {
        public string Username { get; set; }
        public string Password { get; set; }
    }

    public class SignupRequest
    {
        public string Username { get; set; }
        public string Password { get; set; }
        public string Email { get; set; }
    }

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
        public string Message { get; set; }
    }
}
