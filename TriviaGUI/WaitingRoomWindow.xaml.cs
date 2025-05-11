using System.Collections.Generic;
using System.Windows;

namespace TriviaGUI
{
    public partial class WaitingRoomWindow : Window
    {
        private string _roomName;
        private List<string> _connectedUsers;

        public WaitingRoomWindow(string roomName, List<string> connectedUsers)
        {
            InitializeComponent();
            _roomName = roomName;
            _connectedUsers = connectedUsers;

            // Set the room title and populate the user list
            RoomTitle.Text = $"Waiting Room: {_roomName}";
            UsersListBox.ItemsSource = _connectedUsers;
        }

        // Logic to handle leaving the room
        private void LeaveButton_Click(object sender, RoutedEventArgs e)
        {
            MessageBox.Show("You have left the room.");
            this.Close();
        }
    }
}
