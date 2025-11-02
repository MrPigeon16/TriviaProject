using System.Collections.Generic;
using System.Windows;
using static TriviaGUI.respondsCodes.resCodes;
using static TriviaGUI.requestCodes.reqCodes;
using System;
using System.Windows.Controls;
namespace TriviaGUI


{
    public partial class BestScores : Window
    {
        private Menu menu;

        public BestScores(Communicator communicator, Menu menuWindow)
        {
            InitializeComponent();
            this.menu = menuWindow;

            byte[] message = JsonSerializer.SerializeMessage((byte)GET_HIGHSCORE_REQUEST_CODE, "");
            communicator.Send(message);

            byte[] response = communicator.Receive();
            var deserializer = new JsonDeserializer(response);
            GetHighScoreResponse gameResult = deserializer.DeserializeContent<GetHighScoreResponse>();

            int counter = 0;

            foreach (string player in gameResult.Statistics)
            {
                ((TextBlock)RankList.Children[counter]).Text = (counter + 1).ToString() + ". " + player;
                counter++;
            }

        }
        

        private void BackButton_Click(object sender, RoutedEventArgs e)
        {
            menu.Show();
            this.Close();
        }
    }
}
