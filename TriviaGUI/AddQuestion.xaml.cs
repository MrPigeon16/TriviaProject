using Newtonsoft.Json;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows;
using static TriviaGUI.requestCodes.reqCodes;

namespace TriviaGUI
{
    /// <summary>
    /// Interaction logic for AddQuestion.xaml
    /// </summary>
    public partial class AddQuestion : Window
    {

        private Menu menu;
        private Communicator comm;
        public AddQuestion(Communicator communicator, Menu menuWindow)
        {
            InitializeComponent();
            this.menu = menuWindow;
            this.comm = communicator;
        }

        private void SubmitButton_Click(object sender, RoutedEventArgs e)
        {
            string json = JsonConvert.SerializeObject(new
            {
                question = QuestionTextBox.Text,
                ans1 = Answer1TextBox.Text,
                ans2 = Answer2TextBox.Text,
                ans3 = Answer3TextBox.Text,
                correctAns = CorrectAnsTextBox.Text

            });

            byte[] message = JsonSerializer.SerializeMessage((byte)ADD_QUESTION_REQUEST_CODE, json);
            comm.Send(message);

            byte[] responseBytes = comm.Receive();
            var deserializer = new JsonDeserializer(responseBytes);
            SubmitQuestionResponse loginRes = deserializer.DeserializeContent<SubmitQuestionResponse>();

            MessageBox.Show("Qestion submited succesfully" , "Trivia", MessageBoxButton.OK, MessageBoxImage.Information);

            menu.Show();
            this.Close();
        }
    }


}
