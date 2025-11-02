using Newtonsoft.Json;
using System.Windows;
using System.Windows.Media.Media3D;
using static TriviaGUI.respondsCodes.resCodes;
using static TriviaGUI.requestCodes.reqCodes;


namespace TriviaGUI
{
    public partial class SignupWindow : Window
    {
        private Communicator communicator;
        private StartScreen startScreen;

        public SignupWindow(Communicator comm, StartScreen startScreen)
        {
            InitializeComponent();
            this.communicator = comm;
            this.startScreen = startScreen;
        }

        private void ClickSignupBtn(object sender, RoutedEventArgs e)
        {
            string username = UsernameBox.Text;
            string password = PasswordBox.Password;
            string email = EmailBox.Text;

            string json = JsonConvert.SerializeObject(new
            {
                Username = username,
                Password = password,
                Mail = email
            });



            byte[] signupJson = JsonSerializer.SerializeMessage((byte)SIGN_UP_REQUEST_CODE,json);
            communicator.Send(signupJson);

            byte[] serverRes = communicator.Receive();
            var deserializer = new JsonDeserializer(serverRes);
            SignupResponse signupRes = deserializer.DeserializeContent<SignupResponse>();

            if (signupRes.Status == 1)
            {
                MessageBox.Show("Signup successful!", "Success", MessageBoxButton.OK, MessageBoxImage.Information);
                Menu menu = new Menu(communicator, startScreen,username);
                menu.Show();
                this.Close();
            }
            else
            {
                SignupErrorDisplay.Text = " + " +
                    "Error: Signup failed.\n" +
                    "Please check your username, password, and email.\n" +
                    "Or this username alread Exiting.";
            }
        }

        // Back button logic
        private void ClickBackBtn(object sender, RoutedEventArgs e)
        {
            startScreen.Show(); // Show the original StartScreen instance
            this.Close();       // Close SignupWindow
        }
    }
}
