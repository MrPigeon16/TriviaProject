using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Data;
using System.Windows.Documents;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Windows.Shapes;

namespace TriviaGUI
{
    /// <summary>
    /// Interaction logic for Signup.xaml
    /// </summary>
    public partial class SignupWindow : Window
    {
        private Communicator communicator;

        public SignupWindow(Communicator comm)
        {
            InitializeComponent();
            communicator = comm;
        }

        private void ClickSignupBtn(object sender, RoutedEventArgs e)
        {
            string username = UsernameBox.Text;
            string password = PasswordBox.Password;
            string email = EmailBox.Text;

            SignupRequest signupReq = new SignupRequest
            {
                Username = username,
                Password = password,
                Email = email
            };

            byte[] signupJson = JsonSerializer.SerializeSignupRequest(signupReq);

            communicator.Send(signupJson);

            string serverRes = communicator.Receive();

            SignupResponse signupRes = JsonResponseDeserializer.DeserializeSignupResponse(serverRes);

            if (signupRes.Status == 1)
            {

                Menu menu = new Menu();
                menu.Show();
                this.Close();

            }
            else
            {
                MessageBox.Show("Signup failed. Please check your username or password or email.", "Signup Error", MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }
    }
}
