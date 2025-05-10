using System;
using System.Windows;

namespace TriviaGUI
{
    public partial class LoginWindow : Window
    {
        private Communicator communicator;

        public LoginWindow(Communicator comm)
        {
            InitializeComponent();
            communicator = comm;
        }

        // Event handler for the login button click
        private void ClickLoginBtn(object sender, RoutedEventArgs e)
        {
            string username = UsernameBox.Text;
            string password = PasswordBox.Password;

            // Create the login request object
            LoginRequest loginReq = new LoginRequest
            {
                Username = username,
                Password = password
            };

            // Serialize login request to byte array
            byte[] loginJson = JsonSerializer.SerializeLoginRequest(loginReq);

            // Send the login request
            communicator.Send(loginJson);

            // Receive response from server
            byte[] responseBytes = communicator.Receive();

            // Deserialize response using JsonDeserializer
            var deserializer = new JsonDeserializer(responseBytes);
            LoginResponse loginRes = deserializer.DeserializeContent<LoginResponse>();

            // Check login status
            if (loginRes.Status == 1)
            {
                Menu menu = new Menu(); // Navigate to Menu window
                menu.Show();
                this.Close();
            }
            else
            {
                MessageBox.Show("Login failed. Please check your username or password.", "Login Error", MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }
    }
}
