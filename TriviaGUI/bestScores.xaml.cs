using System.Collections.Generic;
using System.Windows;

namespace TriviaGUI
{
    public partial class bestScores : Window
    {
        private Menu menu;

        public bestScores(Communicator communicator ,Menu menuWindow)
        {
            InitializeComponent();
            this.menu = menuWindow;

            var bestPlayers = new List<PlayerScore>
            {
                // Add here real info
            };

            BestPlayersListView.ItemsSource = bestPlayers;
        }

        private void BackButton_Click(object sender, RoutedEventArgs e)
        {
            menu.Show();
            this.Close();
        }
    }

    public class PlayerScore
    {
        public int Rank { get; set; }
        public string Username { get; set; }
        public int Score { get; set; }
    }
}
