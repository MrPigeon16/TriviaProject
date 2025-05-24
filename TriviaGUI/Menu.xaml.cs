using System;
using System.Windows;
using static TriviaGUI.LogoutRequest;

namespace TriviaGUI
{
    public partial class Menu : Window
    {
        private Communicator communicator;
        private StartScreen startScreen;
        private string username;

        public Menu(Communicator comm, StartScreen screen, string username)
        {
            InitializeComponent();
            this.communicator = comm;
            this.startScreen = screen;
            this.username = username;
            UsernameDisplay.Text = $"Welcome, {username}";
        }

        private void ClickCreateRoomBtn(object sender, RoutedEventArgs e)
        {
            // Navigate to CreateRoom window
            CreateRoom createRoom = new CreateRoom(communicator, this, username);
            createRoom.Show();
            this.Hide();
        }

        private void ClickJoinRoomBtn(object sender, RoutedEventArgs e)
        {
            getAvaliableRoomsRequest avaliableRoomsRequest = new getAvaliableRoomsRequest
            {
                GetRooms = "true"
            };

            byte[] getRooms = JsonSerializer.SerializeGetRoomsRequest(avaliableRoomsRequest);
            communicator.Send(getRooms);

            byte[] responseBytes = communicator.Receive();

            // Use the correct constructor to parse the response
            var deserializer = new JsonDeserializer(responseBytes);
            var response = deserializer.DeserializeContent<GetRoomsResponse>();

            if (response.Status == 1)
            {
                eachRoom[] roomWrappers = response.Rooms;

                RoomData[] roomDataArray = new RoomData[roomWrappers.Length];
                for (int i = 0; i < roomWrappers.Length; i++)
                {
                    roomDataArray[i] = roomWrappers[i].Room;
                }

                WaitingRoomWindow waitingRoom = new WaitingRoomWindow(communicator, this, roomDataArray);
                waitingRoom.Show();
                this.Hide();
            }
            else
            {
                MessageBox.Show("Failed to retrieve available rooms.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }



        private void ClickMyStatusBtn(object sender, RoutedEventArgs e)
        {
            myStatusWindow myStatusWindow = new myStatusWindow(communicator, this);
            myStatusWindow.Show();
            this.Hide();
        }

        private void ClickBestScoresBtn(object sender, RoutedEventArgs e)
        {
            bestScores bestScoresWindow = new bestScores(communicator ,this);
            bestScoresWindow.Show();
            this.Hide();
        }

        private void ClickSignOutBtn(object sender, RoutedEventArgs e)
        {
            LogoutRequest logout = new LogoutRequest
            {
                Logout = "true"
            };
            byte[] logoutJson = JsonSerializer.SerializeLogoutRequest(logout);
            communicator.Send(logoutJson);
            
            byte[] responseBytes = communicator.Receive();
            var deserializer = new JsonDeserializer(responseBytes);
            LogoutResponse loginRes = deserializer.DeserializeContent<LogoutResponse>();

            if (loginRes.Status == 1)
            {
                startScreen.Show();
                this.Close();

            }
            else
            {
                MessageBox.Show("Login failed. Please check your username or password.", "Login Error", MessageBoxButton.OK, MessageBoxImage.Error);
            }

        }

        private void ClickExitBtn(object sender, RoutedEventArgs e)
        {
            
            Application.Current.Shutdown();
        }
    }
}
