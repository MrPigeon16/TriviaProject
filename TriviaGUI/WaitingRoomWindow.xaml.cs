using System.Windows;
using static TriviaGUI.respondsCodes.resCodes;
using static TriviaGUI.requestCodes.reqCodes;
using System.Threading.Tasks;
using Newtonsoft.Json;
using System.Collections.Generic;
using System.Threading;
using Newtonsoft.Json.Linq;

namespace TriviaGUI
{
    public partial class WaitingRoomWindow : Window
    {
        private Communicator communicator;
        private Menu menu;
        private Thread refreshThread;
        private bool isRunning = true;

        public WaitingRoomWindow(Communicator comm, Menu previousMenu)
        {
            this.communicator = comm;
            this.menu = previousMenu;
            InitializeComponent(); 
            LoadRooms();

            refreshThread = new Thread(refreshingData);
            refreshThread.IsBackground = true;
            refreshThread.Start();
        }





        private void LoadRooms()
        {
            var rooms = getAllRoom();
            if (rooms != null)
            {
                RoomsListBox.ItemsSource = null;
                RoomsListBox.ItemsSource = rooms;
            }
        }

        private void RoomsListBox_SelectionChanged(object sender, System.Windows.Controls.SelectionChangedEventArgs e)
        {
            PlayersListBox.Items.Clear();

            if (RoomsListBox.SelectedItem is RoomData selectedRoom)
            {
                var playerResponse = GetPlayersInRoom(selectedRoom.Id);
                if (playerResponse?.Players != null)
                {
                    foreach (var player in playerResponse.Players)
                        PlayersListBox.Items.Add(player);
                }
                else
                {
                    MessageBox.Show("No players join the this room yet");
                }
            }
        }

        private void LeaveButton_Click(object sender, RoutedEventArgs e)
        {
            isRunning = false;
            menu.Show();
            this.Close();
        }

        private void JoinButton_Click(object sender, RoutedEventArgs e)
        {
            if (RoomsListBox.SelectedItem is RoomData selectedRoom)
            {
                MessageBox.Show($"Joining room: {selectedRoom.Name} with max players {selectedRoom.MaxPlayers}");
                byte[] joinRoom = JsonSerializer.SerializeMessage((byte)JOIN_ROOM_REQUEST_CODE, selectedRoom.Id.ToString());
                communicator.Send(joinRoom);

                byte[] responseBytes = communicator.Receive();
                var deserializer = new JsonDeserializer(responseBytes);
                JoinRoomResponse joinResponse = deserializer.DeserializeContent<JoinRoomResponse>();
                if (joinResponse.Status == 1)
                {
                    MessageBox.Show("Successfully joined the room!", "Success", MessageBoxButton.OK, MessageBoxImage.Information);
                    menu.Show();
                    this.Close();
                }
                else
                {
                    MessageBox.Show("Failed to join the room. Please try again.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                }
            }
            else
            {
                MessageBox.Show("Please select a room to join.");
            }
        }

        private List<RoomData> getAllRoom()
        {
            try
            {
                byte[] message = JsonSerializer.SerializeMessage((byte)GET_ROOMS_REQUEST_CODE, "");
                communicator.Send(message);

                byte[] responseBytes = communicator.Receive();
                string json = new JsonDeserializer(responseBytes).JsonContent;

                var flatJson = JsonConvert.DeserializeObject<Newtonsoft.Json.Linq.JObject>(json);

                var newRooms = new List<RoomData>();
                foreach (var eachRoom in flatJson["rooms"])
                {
                    var roomObj = eachRoom["room"]?.ToString();
                    if (!string.IsNullOrWhiteSpace(roomObj))
                    {
                        var room = JsonConvert.DeserializeObject<RoomData>(roomObj);
                        if (room != null)
                            newRooms.Add(room);
                    }
                }

                int status = flatJson["status"]?.Value<int>() ?? 0;
                if (status == 1)
                {
                    return newRooms;
                }
                else
                {
                    MessageBox.Show("Failed to retrieve available rooms.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                    return null;
                }
            }
            catch
            {
                MessageBox.Show("Error parsing room list response.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                return null;
            }
        }

        private GetPlayersInRoomResponse GetPlayersInRoom(int roomId)
        {
            try
            {
                byte[] message = JsonSerializer.SerializeMessage((byte)GET_USERS_IN_ROOM_REQUEST_CODE, roomId.ToString());
                communicator.Send(message);

                byte[] responseBytes = communicator.Receive();
                string json = new JsonDeserializer(responseBytes).JsonContent;

                return JsonConvert.DeserializeObject<GetPlayersInRoomResponse>(json);
            }
            catch
            {
                return null;
            }
        }

        private void refreshingData()
        {
            while (isRunning)
            {
                Dispatcher.Invoke(() =>
                {
                    LoadRooms();

                    if (RoomsListBox.SelectedItem is RoomData selectedRoom)
                    {
                        var playerResponse = GetPlayersInRoom(selectedRoom.Id);
                        if (playerResponse?.Players != null)
                        {
                            PlayersListBox.Items.Clear();
                            foreach (var player in playerResponse.Players)
                                PlayersListBox.Items.Add(player);
                        }
                        else
                        {
                            PlayersListBox.Items.Clear();
                            PlayersListBox.Items.Add("Failed to load players.");
                        }
                    }
                });

                Thread.Sleep(3000); 
            }
        }


    }
}
