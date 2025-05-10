using System;
using System.Text;
using System.Windows;
using System.Windows.Controls;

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
                Mail = email
            };

            byte[] signupJson = JsonSerializer.SerializeSignupRequest(signupReq);

            communicator.Send(signupJson);
            byte[] serverRes = communicator.Receive();
            
        }
    }
}
