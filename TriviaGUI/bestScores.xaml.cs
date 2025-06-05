using System.Collections.Generic;
using System.Windows;
using static TriviaGUI.respondsCodes.resCodes;
using static TriviaGUI.requestCodes.reqCodes;
using System;
namespace TriviaGUI


{
    public partial class BestScores : Window
    {
        private Menu menu;

        public BestScores(Communicator communicator, Menu menuWindow)
        {
            InitializeComponent();
            this.menu = menuWindow;

            byte[] message = JsonSerializer.SerializeMessage((byte)GET_GAME_RESULT_REQUEST_CODE, "");
            communicator.Send(message);

            byte[] response = communicator.Receive();
            var deserializer = new JsonDeserializer(response);
            GetGameResultRespone gameResult = deserializer.DeserializeContent<GetGameResultRespone>();

            int counter = 1;
            var bestPlayers = new List<Player>();

            foreach (PlayerResult player in gameResult.results)
            {
                bestPlayers.Add(new Player { Rank = counter, Username = player.userName, Score = (int)Math.Round((15 - player.averageAnswerTime / 2) * (((float)player.correctAnsCount / ((float)player.correctAnsCount + (float)player.wrongAnsCount)) * 100)) });
            }

            BestPlayersListView.ItemsSource = bestPlayers;
        }
        

        private void BackButton_Click(object sender, RoutedEventArgs e)
        {
            menu.Show();
            this.Close();
        }

        public class Player
        {
            public int Rank { get; set; }
            public string Username { get; set; }
            public int Score { get; set; }
        }
    }

}
