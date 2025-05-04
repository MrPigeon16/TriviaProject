using System.Runtime.CompilerServices;
using System.Text;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Data;
using System.Windows.Documents;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Windows.Navigation;
using System.Windows.Shapes;
using Newtonsoft.Json;

namespace TriviaGUI
{
    /// <summary>
    /// Interaction logic for MainWindow.xaml
    /// </summary>
    
    public partial class LoginWindow : Window
    {
        private Communicator communicator;

        public LoginWindow(Communicator comm)
        {
            InitializeComponent();
            communicator = comm;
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

            string serverRes = communicator.Receive();

            LoginResponse loginRes = JsonResponseDeserializer.DeserializeLoginResponse(serverRes);

            if (loginRes.Status == 1) //Login Response
            {

                Menu menu = new Menu();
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