using System.Windows;

namespace TriviaGUI
{
    public partial class WaitingRoomWindow : Window
    {
        private Communicator communicator;
        private Menu menu;

        public WaitingRoomWindow(Communicator comm, Menu previousMenu, RoomData[] Rooms)
        {
            InitializeComponent();
            this.communicator = comm;
            this.menu = previousMenu;

            foreach (var room in Rooms)
            {
                RoomsListBox.Items.Add(room);
            }
        }

        private void LeaveButton_Click(object sender, RoutedEventArgs e)
        {
            menu.Show();
            this.Close();
        }

        private void JoinButton_Click(object sender, RoutedEventArgs e)
        {
            // Example: get selected RoomData
            if (RoomsListBox.SelectedItem is RoomData selectedRoom)
            {
                MessageBox.Show($"Joining room: {selectedRoom.Name} with max players {selectedRoom.MaxPlayers}");
                // Add your join logic here
            }
            else
            {
                MessageBox.Show("Please select a room to join.");
            }
        }
    }
}
