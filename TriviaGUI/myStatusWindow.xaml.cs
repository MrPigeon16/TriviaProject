using System.Windows;

namespace TriviaGUI
{
    public partial class myStatusWindow : Window
    {
        private Communicator communicator;
        private Menu menu;

        public myStatusWindow(Communicator comm, Menu menuWindow)
        {
            InitializeComponent();
            this.communicator = comm;
            this.menu = menuWindow;

        }

        private void BackButton_Click(object sender, RoutedEventArgs e)
        {
            menu.Show();
            this.Close();
        }
    }
}
