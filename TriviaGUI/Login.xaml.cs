using System.Windows;

namespace TriviaGUI
{
    public partial class LoginWindow : Window
    {
        private Communicator communicator;
        private StartScreen startScreen;

        // Accept the existing Communicator and StartScreen
        public LoginWindow(Communicator comm, StartScreen startScreen)
        {
            InitializeComponent();
            this.communicator = comm;
            this.startScreen = startScreen;
        }

        private void ClickLoginBtn(object sender, RoutedEventArgs e)
        {
            string username = UsernameBox.Text;
            string password = PasswordBox.Password;

            LoginRequest loginReq = new LoginRequest
            {
                Username = username,
                Password = password
            };

            byte[] loginJson = JsonSerializer.SerializeLoginRequest(loginReq);
            communicator.Send(loginJson);

            byte[] responseBytes = communicator.Receive();
            var deserializer = new JsonDeserializer(responseBytes);
            LoginResponse loginRes = deserializer.DeserializeContent<LoginResponse>();

            if (loginRes.Status == 1)
            {
                MessageBox.Show("Login successful!", "Success", MessageBoxButton.OK, MessageBoxImage.Information);
                Menu menu = new Menu(communicator, startScreen, username);
                menu.Show();
                this.Close();

            }
            else
            {
                MessageBox.Show("Login failed. Please check your username or password.", "Login Error", MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }

        // Back button logic
        private void ClickBackBtn(object sender, RoutedEventArgs e)
        {
            startScreen.Show(); // Show the original StartScreen
            this.Close();       // Close LoginWindow
        }
    }
}
