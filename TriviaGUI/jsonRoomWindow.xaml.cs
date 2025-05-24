using System;
using System.Collections.Generic;
using System.Windows;
using System.Windows.Controls;

namespace TriviaGUI
{
    public partial class JoinRoomWindow : Window
    {
        public JoinRoomWindow()
        {
            InitializeComponent();
            LoadAvailableRooms();
        }

        private void LoadAvailableRooms()
        {
            // Sample data — replace with actual room retrieval logic
            List<string> rooms = new List<string>
            {
                "Trivia Room 1",
                "General Knowledge",
                "Pop Culture",
                "Science & Tech"
            };

            RoomsListBox.ItemsSource = rooms;
        }

        private void JoinButton_Click(object sender, RoutedEventArgs e)
        {
            string selectedRoom = RoomsListBox.SelectedItem as string;
            string username = UsernameTextBox.Text.Trim();

            if (string.IsNullOrEmpty(selectedRoom))
            {
                MessageBox.Show("Please select a room to join.", "Missing Room", MessageBoxButton.OK, MessageBoxImage.Warning);
                return;
            }

            if (string.IsNullOrWhiteSpace(username))
            {
                MessageBox.Show("Please enter a username.", "Missing Username", MessageBoxButton.OK, MessageBoxImage.Warning);
                return;
            }

            // Proceed to join the selected room
            MessageBox.Show($"Joining '{selectedRoom}' as '{username}'...", "Joining Room", MessageBoxButton.OK, MessageBoxImage.Information);

            // TODO: Implement transition to game lobby or next step
            // Example: new LobbyWindow(selectedRoom, username).Show();
            // this.Close();
        }
    }
}
