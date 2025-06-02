using Newtonsoft.Json;
using System.Windows;
using static TriviaGUI.respondsCodes.resCodes;
using static TriviaGUI.requestCodes.reqCodes;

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
            UsernameBox.Text = "player1";
            PasswordBox.Password = "player1";
        }

        private void ClickLoginBtn(object sender, RoutedEventArgs e)
        {
            string username = UsernameBox.Text;
            string password = PasswordBox.Password;

            string json = JsonConvert.SerializeObject(new
            {
                Username = username,
                Password = password
            });

            byte[] message = JsonSerializer.SerializeMessage((byte)LOGIN_REQUEST_CODE, json);
            communicator.Send(message);

            byte[] responseBytes = communicator.Receive();
            var deserializer = new JsonDeserializer(responseBytes);
            LoginResponse loginRes = deserializer.DeserializeContent<LoginResponse>();

            if (loginRes.Status == 1)
            {
                Menu menu = new Menu(communicator, startScreen, username);
                menu.Show();
                this.Close();

            }
            else
            {
                MessageBox.Show("Login failed. Please check your username or password, or maybe this user doesn't exit", "Login Error", MessageBoxButton.OK, MessageBoxImage.Error);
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
