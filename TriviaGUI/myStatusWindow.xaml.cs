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

            int correct = int.Parse(stats.Statistics[1]);
            int total = int.Parse(stats.Statistics[2]);
            int wrong = total - correct;


            GamesText.Text = $"Number of Games: {stats.Statistics[3]}";
            RightAnswersText.Text = $"Number of Right Answers: {stats.Statistics[1]}";
            WrongAnswersText.Text = $"Number of Wrong Answers: {wrong}";
            AvgTimeText.Text = $"Average Time per Answer: {stats.Statistics[0]}";
        }


        private void BackButton_Click(object sender, RoutedEventArgs e)
        {
            menu.Show();
            this.Close();
        }
    


    }
}
