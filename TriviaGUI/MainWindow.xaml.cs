using System.Windows;
using System.Windows.Controls;
using System.Windows.Navigation;

namespace TriviaGUI
{
    public partial class MainWindow : Window
    {
        public MainWindow()
        {
            InitializeComponent();
            MainFrame.Navigate(new StartScreen(MainFrame, BackButton));
        }

        private void BackButton_Click(object sender, RoutedEventArgs e)
        {
            if (MainFrame.CanGoBack)
                MainFrame.GoBack();

            BackButton.Visibility = MainFrame.CanGoBack ? Visibility.Visible : Visibility.Collapsed;
        }
    }

    public partial class StartScreen : Page
    {
        Frame _frame;
        Button _back;

        public StartScreen(Frame frame, Button back)
        {
            _frame = frame;
            _back = back;

            var grid = new StackPanel { Margin = new Thickness(20) };
            grid.Children.Add(new TextBlock { Text = "Welcome to Terrific Trivia", FontSize = 40, FontWeight = FontWeights.Bold });

            var login = new Button { Content = "Login", FontSize = 30, Margin = new Thickness(0, 10, 0, 0) };
            login.Click += (s, e) => { _frame.Navigate(new LoginPage(_frame, _back)); _back.Visibility = Visibility.Visible; };

            var signup = new Button { Content = "Signup", FontSize = 30, Margin = new Thickness(0, 10, 0, 0) };
            signup.Click += (s, e) => { _frame.Navigate(new SignupPage(_frame, _back)); _back.Visibility = Visibility.Visible; };

            var join = new Button { Content = "Join Room", FontSize = 30, Margin = new Thickness(0, 10, 0, 0) };
            join.Click += (s, e) => { _frame.Navigate(new JoinRoomPage(_frame, _back)); _back.Visibility = Visibility.Visible; };

            grid.Children.Add(login);
            grid.Children.Add(signup);
            grid.Children.Add(join);
            Content = grid;
        }
    }

    public partial class LoginPage : Page
    {
        public LoginPage(Frame frame, Button back)
        {
            var grid = new StackPanel { Margin = new Thickness(20) };
            grid.Children.Add(new TextBlock { Text = "Login", FontSize = 40 });

            grid.Children.Add(new TextBlock { Text = "Username:" });
            grid.Children.Add(new TextBox());

            grid.Children.Add(new TextBlock { Text = "Password:" });
            grid.Children.Add(new PasswordBox());

            var loginBtn = new Button { Content = "Login", FontSize = 20, Margin = new Thickness(0, 10, 0, 0) };
            loginBtn.Click += (s, e) => MessageBox.Show("Login clicked");

            grid.Children.Add(loginBtn);
            Content = grid;
        }
    }

    public partial class SignupPage : Page
    {
        public SignupPage(Frame frame, Button back)
        {
            var grid = new StackPanel { Margin = new Thickness(20) };
            grid.Children.Add(new TextBlock { Text = "Signup", FontSize = 40 });

            grid.Children.Add(new TextBlock { Text = "Username:" });
            grid.Children.Add(new TextBox());

            grid.Children.Add(new TextBlock { Text = "Password:" });
            grid.Children.Add(new PasswordBox());

            grid.Children.Add(new TextBlock { Text = "Email:" });
            grid.Children.Add(new TextBox());

            var signupBtn = new Button { Content = "Signup", FontSize = 20, Margin = new Thickness(0, 10, 0, 0) };
            signupBtn.Click += (s, e) => MessageBox.Show("Signup clicked");

            grid.Children.Add(signupBtn);
            Content = grid;
        }
    }

    public partial class JoinRoomPage : Page
    {
        public JoinRoomPage(Frame frame, Button back)
        {
            var grid = new StackPanel { Margin = new Thickness(20) };
            grid.Children.Add(new TextBlock { Text = "Join Room", FontSize = 40 });

            var listBox = new ListBox { Height = 150 };
            listBox.Items.Add("Room 1");
            listBox.Items.Add("Room 2");
            grid.Children.Add(listBox);

            grid.Children.Add(new TextBlock { Text = "Username:" });
            grid.Children.Add(new TextBox());

            var joinBtn = new Button { Content = "Join", FontSize = 20 };
            joinBtn.Click += (s, e) => MessageBox.Show("Join Room clicked");

            grid.Children.Add(joinBtn);
            Content = grid;
        }
    }

    // You can similarly add CreateRoomPage and WaitingRoomPage
}
