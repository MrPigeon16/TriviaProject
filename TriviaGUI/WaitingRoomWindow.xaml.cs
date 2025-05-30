using System.Windows;
using static TriviaGUI.respondsCodes.resCodes;
using static TriviaGUI.requestCodes.reqCodes;
using System.Threading.Tasks;
using Newtonsoft.Json;
using System.Collections.Generic;


namespace TriviaGUI
{
    public partial class WaitingRoomWindow : Window
    {
        private Communicator communicator;
        private Menu menu;

        public WaitingRoomWindow(Communicator comm, Menu previousMenu)
        {
            InitializeComponent();
            this.communicator = comm;
            this.menu = previousMenu;

            LoadRooms(); 
        }

        private void LoadRooms()
        {
            List<RoomData> rooms = getAllROom();
            if (rooms != null)
            {
                RoomsListBox.ItemsSource = rooms;
            }
        }



        private void RoomsListBox_SelectionChanged(object sender, System.Windows.Controls.SelectionChangedEventArgs e)
        {
            PlayersListBox.Items.Clear();

            if (RoomsListBox.SelectedItem is RoomData selectedRoom)
            {
                GetPlayersInRoomResponse playerResponse = GetPlayersInRoom(selectedRoom.Id);

                if (playerResponse != null && playerResponse.Players != null)
                {
                    foreach (var player in playerResponse.Players)
                    {
                        PlayersListBox.Items.Add(player);
                    }
                }
                else
                {
                    MessageBox.Show("Failed to get players in room.");
                }
            }
        }


        private void LeaveButton_Click(object sender, RoutedEventArgs e)
        {
            menu.Show();
            this.Close();
        }

        private void JoinButton_Click(object sender, RoutedEventArgs e)
        {
            if (RoomsListBox.SelectedItem is RoomData selectedRoom)
            {
                MessageBox.Show($"Joining room: {selectedRoom.Name} with max players {selectedRoom.MaxPlayers}");
            }
            else
            {
                MessageBox.Show("Please select a room to join.");
            }
        }


        private List<RoomData> getAllROom()
        {
            byte[] message = JsonSerializer.SerializeMessage((byte)GET_ROOMS_REQUEST_CODE, "");
            communicator.Send(message);

            byte[] responseBytes = communicator.Receive();
            string json = new JsonDeserializer(responseBytes).JsonContent;


            var flatJson = JsonConvert.DeserializeObject<Newtonsoft.Json.Linq.JObject>(json);

            var newRooms = new List<RoomData>();
            foreach (var eachRoom in flatJson["rooms"])
            {
                var roomObj = eachRoom["room"].ToString();
                var room = JsonConvert.DeserializeObject<RoomData>(roomObj);
                newRooms.Add(room);
            }

            GetRoomsResponse response = new GetRoomsResponse
            {
                Status = (int)flatJson["status"],
                Rooms = newRooms
            };

            if (response.Status == 1)
            {
                return response.Rooms;
            }
            else
            {
                MessageBox.Show("Failed to retrieve available rooms.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                return null;
            }

        }

        private GetPlayersInRoomResponse GetPlayersInRoom(int roomId)
        {
            byte[] message = JsonSerializer.SerializeMessage((byte)GET_USERS_IN_ROOM_REQUEST_CODE, roomId.ToString());
            communicator.Send(message);

            byte[] responseBytes = communicator.Receive();
            string json = new JsonDeserializer(responseBytes).JsonContent;

            return JsonConvert.DeserializeObject<GetPlayersInRoomResponse>(json);
        }


    }
}
