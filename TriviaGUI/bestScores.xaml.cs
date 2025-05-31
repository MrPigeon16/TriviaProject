using System.Collections.Generic;
using System.Windows;
using static TriviaGUI.respondsCodes.resCodes;
using static TriviaGUI.requestCodes.reqCodes;
namespace TriviaGUI


{
    public partial class bestScores : Window
    {
        private Menu menu;

        public bestScores(Communicator communicator ,Menu menuWindow)
        {
            InitializeComponent();
            this.menu = menuWindow;

            byte[] message = JsonSerializer.SerializeMessage((byte)GET_HIGHSCORE_REQUEST_CODE, "");
            communicator.Send(message);

            byte[] response = communicator.Receive();
            var deserializer = new JsonDeserializer(response);
            GetHighScoreResponse highScoreResponse = deserializer.DeserializeContent<GetHighScoreResponse>();
             
    

            //BestPlayersListView.ItemsSource = bestPlayers;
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
