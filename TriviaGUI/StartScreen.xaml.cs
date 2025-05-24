using System.Windows;

namespace TriviaGUI
{
    public partial class StartScreen : Window
    {
        private Communicator communicator;

        public StartScreen()
        {
            InitializeComponent();
            communicator = new Communicator();
            try
            {
                communicator.Connect();
            }
            catch (System.Net.Sockets.SocketException ex)
            {
                MessageBox.Show($"Connection error: {ex.Message}", "Connection Error", MessageBoxButton.OK, MessageBoxImage.Error);
                Application.Current.Shutdown();
            }
        }

        private void ClickLoginBtn(object sender, RoutedEventArgs e)
        {
            LoginWindow login = new LoginWindow(communicator, this);
            login.Show();
            this.Hide();
        }

        private void ClickSignupBtn(object sender, RoutedEventArgs e)
        {
            SignupWindow signup = new SignupWindow(communicator, this);
            signup.Show();
            this.Hide();
        }

        private void ClickExitBtn(object sender, RoutedEventArgs e)
        {
            Application.Current.Shutdown();
        }
    }
}
