using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Text.Json;
using System.Threading.Tasks;
using Newtonsoft.Json;


namespace TriviaGUI
{
    public static class JsonResponseDeserializer
    {
        public static LoginResponse DeserializeLoginResponse(string json)
        {
            return JsonConvert.DeserializeObject<LoginResponse>(json);
        }

        public static SignupResponse DeserializeSignupResponse(string json)
        {
            return JsonConvert.DeserializeObject<SignupResponse>(json);
        }

        public static ErrorResponse DeserializeErrorResponse(string json)
        {
            return JsonConvert.DeserializeObject<ErrorResponse>(json);
        }
    }
}
