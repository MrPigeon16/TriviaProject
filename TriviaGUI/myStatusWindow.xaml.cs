using System.Windows;
using static TriviaGUI.respondsCodes.resCodes;
using static TriviaGUI.requestCodes.reqCodes;

namespace TriviaGUI
{
    public partial class myStatusWindow : Window
    {
        private Communicator communicator;
        private Menu menu;

        public myStatusWindow(Communicator comm, Menu menuWindow)
        {
            InitializeComponent();
            this.communicator = comm;
            this.menu = menuWindow;
            // Replace placeholders with actual values

            byte[] message = JsonSerializer.SerializeMessage((byte)GET_PERSONAL_STATISTICS_REQUEST_CODE, "");
            communicator.Send(message);

            byte[] reponse = communicator.Receive();
            var response = new JsonDeserializer(reponse);
            GetPersonalStatsResponse stats = response.DeserializeContent<GetPersonalStatsResponse>();

            //GamesText.Text = $"Number of Games: {gamesPlayed}";
            //RightAnswersText.Text = $"Number of Right Answers: {correctAnswers}";
            //WrongAnswersText.Text = $"Number of Wrong Answers: {wrongAnswers}";
            //AvgTimeText.Text = $"Average Time per Answer: {avgTimePerAnswer:F2} sec";
        }


        private void BackButton_Click(object sender, RoutedEventArgs e)
        {
            menu.Show();
            this.Close();
        }
    


    }
}
