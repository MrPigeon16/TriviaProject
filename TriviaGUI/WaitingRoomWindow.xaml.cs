using System.Windows;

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
        }

        private void LeaveButton_Click(object sender, RoutedEventArgs e)
        {
            MessageBox.Show("You have left the room.");
        }

        private void BackButton_Click(object sender, RoutedEventArgs e)
        {
            menu.Show();
            this.Close();
        }
    }
}
