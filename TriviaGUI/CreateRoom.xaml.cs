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
