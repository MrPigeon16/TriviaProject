using System.Windows;
using static TriviaGUI.respondsCodes.resCodes;
using static TriviaGUI.requestCodes.reqCodes;
using System.Threading.Tasks;
using Newtonsoft.Json;
using System.Collections.Generic;
using System.Threading;
using Newtonsoft.Json.Linq;
using System.Windows.Media;
using System;
using System.Linq;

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
            var selectedRoomId = (RoomsListBox.SelectedItem as RoomData)?.ID;

            var rooms = getAllRoom();
            if (rooms == null || rooms.Count == 0)
            {
                RoomsListBox.ItemsSource = null;
                PlayersListBox.ItemsSource = null;
                return;
            }

            RoomsListBox.ItemsSource = rooms;

            if (selectedRoomId.HasValue)
            {
                var roomToSelect = rooms.FirstOrDefault(r => r.ID == selectedRoomId.Value);
                if (roomToSelect != null)
                {
                    RoomsListBox.SelectedItem = roomToSelect;
                    UpdatePlayerList(roomToSelect.ID);
                }
                else
                {
                    PlayersListBox.ItemsSource = null;
                }
            }
            else
            {
                PlayersListBox.ItemsSource = null;
            }
        }


        private void UpdatePlayerList(int roomId)
        {
            var playerResponse = GetPlayersInRoom(roomId);
            if (playerResponse?.Players != null)
            {
                PlayersListBox.ItemsSource = null;
                PlayersListBox.ItemsSource = playerResponse.Players;
            }
        }

        private void UpdatePlayerListIfSameRoom(int previousRoomId)
        {
            if (RoomsListBox.SelectedItem is RoomData currentRoom && currentRoom.ID == previousRoomId)
            {
                UpdatePlayerList(currentRoom.ID);
            }
        }

        private void RoomsListBox_SelectionChanged(object sender, System.Windows.Controls.SelectionChangedEventArgs e)
        {
            if (RoomsListBox.SelectedItem is RoomData selectedRoom)
            {
                UpdatePlayerList(selectedRoom.ID);
            }
        }

        private void LeaveButton_Click(object sender, RoutedEventArgs e)
        {
            StopRefreshingThread();
            menu.Show();
            this.Close();
        }

        private void JoinButton_Click(object sender, RoutedEventArgs e)
        {
            if (RoomsListBox.SelectedItem is RoomData selectedRoom)
            {
                StopRefreshingThread();

                byte[] joinRoomMessage = JsonSerializer.SerializeMessage((byte)JOIN_ROOM_REQUEST_CODE, selectedRoom.ID.ToString());
                communicator.Send(joinRoomMessage);

                byte[] responseBytes = communicator.Receive();
                var deserializer = new JsonDeserializer(responseBytes);
                JoinRoomResponse joinResponse = deserializer.DeserializeContent<JoinRoomResponse>();

                if (joinResponse.Status == (int)SUCCESS)
                {
                    byte[] joinRoomMessage1 = JsonSerializer.SerializeMessage((byte)GET_ROOM_STATE_REQUEST_CODE, selectedRoom.ID.ToString());
                    communicator.Send(joinRoomMessage1);
                    byte[] responseBytes1 = communicator.Receive();
                    string json = new JsonDeserializer(responseBytes1).JsonContent;
                    var data = JsonConvert.DeserializeObject<GetStateRoomResponse>(json);

                    PlayerJoinRoomWaiting playerJoinRoomWaiting = new PlayerJoinRoomWaiting(
                        communicator,
                        menu,
                        selectedRoom.Name,
                        selectedRoom.NumOfQustionInGame,
                        selectedRoom.TimePerQustion
                    );

                    playerJoinRoomWaiting.Show();
                    this.Hide();
                }
                else
                {
                    MessageBox.Show("Failed to join the room.", "Join Failed", MessageBoxButton.OK, MessageBoxImage.Warning);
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
                var data = JsonConvert.DeserializeObject<GetRoomsResponse>(json);
                return data.Rooms;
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
                Dispatcher.Invoke(() => LoadRooms());
                Thread.Sleep(3000);
            }
        }

        private void StopRefreshingThread()
        {
            isRunning = false;
            if (refreshThread != null && refreshThread.IsAlive)
            {
                refreshThread.Join();
            }
        }
    }
}
