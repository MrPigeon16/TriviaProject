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
    /// Interaction logic for StartScreen.xaml
    /// </summary>
    public partial class StartScreen : Window
    {
        private Communicator communicator;

        public StartScreen()
        {
            InitializeComponent();
            communicator = new Communicator();
            communicator.Connect();
        }

        private void ClickLoginBtn(object sender, RoutedEventArgs e)
        {
            LoginWindow login = new LoginWindow(communicator);
            login.Show();
            this.Close();
        }

        private void ClickSignupBtn(object sender, RoutedEventArgs e)
        {
            SignupWindow signup = new SignupWindow(communicator);
            signup.Show();
            this.Close();
        }
    }
}
