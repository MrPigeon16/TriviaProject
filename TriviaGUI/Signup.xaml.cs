using System;
using System.Text;
using System.Windows;
using System.Windows.Controls;

namespace TriviaGUI
{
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

            var deserializer = new JsonDeserializer(serverRes);
            SignupResponse signupRes = deserializer.DeserializeContent<SignupResponse>();
            if (signupRes.Status == 1)
            {
                MessageBox.Show("Signup successful!", "Success", MessageBoxButton.OK, MessageBoxImage.Information);
                Menu menu = new Menu();
                menu.Show();
                this.Close();
            }
            else
            {
                MessageBox.Show("Signup failed. Please try again.", "Signup Error", MessageBoxButton.OK, MessageBoxImage.Error);
            }
            
        }
    }
}
