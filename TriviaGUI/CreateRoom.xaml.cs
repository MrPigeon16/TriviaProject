using Newtonsoft.Json;
using System.Windows;
using static TriviaGUI.respondsCodes.resCodes;
using static TriviaGUI.requestCodes.reqCodes;
namespace TriviaGUI
{
    public partial class CreateRoom : Window
    {
        private Communicator communicator;
        private Menu menu;
        private string username;

        public CreateRoom(Communicator comm, Menu menuWindow, string user)
        {
            InitializeComponent();
            this.communicator = comm;
            this.menu = menuWindow;
            this.username = user;
            RoomName.Text = "room1";
            NumOfPlayer.Text = "5";
            Time.Text = "30";
            NumberOfQuestions.Text = "6";
        }

        private void ClickCreateBtn(object sender, RoutedEventArgs e)
        {
            string roomName = RoomName.Text;
            string roomNumberOfPlayers = NumOfPlayer.Text;
            string timePerQustion = Time.Text;
            string numOfQuestions = NumberOfQuestions.Text;

            string json = JsonConvert.SerializeObject(new
            {
                RoomName = roomName,
                AnswerTimeOut = int.Parse(timePerQustion),
                MaxUsers = int.Parse(roomNumberOfPlayers),
                QuestionCount = int.Parse(numOfQuestions),
            });

            byte[] createRoomJson = JsonSerializer.SerializeMessage((byte)CREATE_ROOM_REQUEST_CODE,json);
            communicator.Send(createRoomJson);
            
            byte[] responseBytes = communicator.Receive();
            var deserializer = new JsonDeserializer(responseBytes);
            RoomData roomDataResponse = deserializer.DeserializeContent<RoomData>();
            if (roomDataResponse.Status == (int)SUCCESS)
            {
                CreatorWaitingRoomWindow waitingRoom = new CreatorWaitingRoomWindow(communicator,menu,roomDataResponse.Name,roomDataResponse.MaxPlayers,roomDataResponse.NumOfQustionInGame,roomDataResponse.TimePerQustion);
                waitingRoom.Show();
                this.Close();
            }
            else
            {
                MessageBox.Show("Failed to create room. Please try again.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
            }
            // Logic for creating a room (to be added)
        }

        private void ClickBackBtn(object sender, RoutedEventArgs e)
        {
            menu.Show();
            this.Close();
        }
    }
}
