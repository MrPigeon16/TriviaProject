using System;
using System.Collections.Generic;
using System.Text;
using Newtonsoft.Json;

namespace TriviaGUI
{
    public class JsonDeserializer
    {
        public byte Code { get; set; }
        public string JsonContent { get; set; }
        public int Length => Encoding.UTF8.GetByteCount(JsonContent);

        public JsonDeserializer() { }

        public JsonDeserializer(byte code, string jsonContent)
        {
            Code = code;
            JsonContent = jsonContent;
        }

        public JsonDeserializer(byte[] data)
        {
            if (data.Length < 5)
                throw new ArgumentException("Data too short to be a valid message.");

            Code = data[0];

            byte[] lengthBytes = new byte[4];
            Array.Copy(data, 1, lengthBytes, 0, 4);
            if (BitConverter.IsLittleEndian)
                Array.Reverse(lengthBytes);

            int contentLength = BitConverter.ToInt32(lengthBytes, 0);

            if (data.Length < 5 + contentLength)
                throw new ArgumentException("Content length mismatch.");

            JsonContent = Encoding.UTF8.GetString(data, 5, contentLength);
        }

        public byte[] ToByteArray()
        {
            byte[] jsonBytes = Encoding.UTF8.GetBytes(JsonContent);
            byte[] lengthBytes = BitConverter.GetBytes(jsonBytes.Length);
            if (BitConverter.IsLittleEndian)
                Array.Reverse(lengthBytes);

            byte[] result = new byte[1 + 4 + jsonBytes.Length];
            result[0] = Code;
            Array.Copy(lengthBytes, 0, result, 1, 4);
            Array.Copy(jsonBytes, 0, result, 5, jsonBytes.Length);

            return result;
        }

        public Dictionary<string, string> ToDict()
        {
            return JsonConvert.DeserializeObject<Dictionary<string, string>>(JsonContent);
        }

        public Dictionary<string, object> ToMultiDict()
        {
            return JsonConvert.DeserializeObject<Dictionary<string, object>>(JsonContent);
        }

        public T DeserializeContent<T>()
        {
            return JsonConvert.DeserializeObject<T>(JsonContent);
        }
    }
}
