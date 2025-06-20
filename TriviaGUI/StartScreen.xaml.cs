using System.Windows;
using static TriviaGUI.respondsCodes.resCodes;
using static TriviaGUI.requestCodes.reqCodes;


namespace TriviaGUI
{
    public partial class StartScreen : Window
    {
        private Communicator communicator;

        public StartScreen()
        {
            
            communicator = new Communicator();
            try
            {
                InitializeComponent();
                if (!(communicator.Connect()))
                {
                    Application.Current.Shutdown();
                }

            }
            catch (System.Net.Sockets.SocketException ex)
            {
                Application.Current.Shutdown();
                MessageBox.Show($"Connection error: {ex.Message}", "Connection Error", MessageBoxButton.OK, MessageBoxImage.Error);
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
           
            byte[] logoutJson = JsonSerializer.SerializeMessage((byte)EXIT_CLIENT_REQUEST_CODE, "");
            communicator.Send(logoutJson);

            //  When debug it not always kill the process, this will run when debug and make sure the debug process is killed
            System.Diagnostics.Process.GetCurrentProcess().Kill();


            Application.Current.Shutdown();
        }
    }
}
