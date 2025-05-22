using System.Windows;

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
        }

        private void ClickCreateBtn(object sender, RoutedEventArgs e)
        {
            string roomName = RoomName.Text;
            string roomNumberOfPlayers = NumOfPlayer.Text;
            string timePerQustion = Time.Text;
            string numOfQuestions = NumberOfQuestions.Text;
            
            CreateRoomRequest createRoom = new CreateRoomRequest
            {
                RoomName = roomName,
                AnswerTimeOut = int.Parse(timePerQustion),
                MaxUsers = int.Parse(roomNumberOfPlayers),
                QuestionCount = int.Parse(numOfQuestions),
            };
            byte[] createRoomJson = JsonSerializer.SerializeCreateRoomRequest(createRoom);
            communicator.Send(createRoomJson);
            
            byte[] responseBytes = communicator.Receive();
            var deserializer = new JsonDeserializer(responseBytes);
            RoomData roomDataResponse = deserializer.DeserializeContent<RoomData>();
            if (roomDataResponse.Status == (int)respondsCodes.resCodes.SUCCESS)
            {
                MessageBox.Show("Room created successfully!", "Success", MessageBoxButton.OK, MessageBoxImage.Information);
                CreatorWaitingRoomWindow waitingRoom = new CreatorWaitingRoomWindow(communicator,menu,roomDataResponse.Name,roomDataResponse.MaxPlayers,roomDataResponse.NumOfQustionInGame,roomDataResponse.TimePerQustion);
                waitingRoom.Show();
                this.Close();
            }
            else
            {
                MessageBox.Show("Failed to create room. Please try again.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
            }
            // Logic for creating a room (to be added)
            MessageBox.Show("Room Created!");
        }

        private void ClickBackBtn(object sender, RoutedEventArgs e)
        {
            menu.Show();
            this.Close();
        }
    }
}
