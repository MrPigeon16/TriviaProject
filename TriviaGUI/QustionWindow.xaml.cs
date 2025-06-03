using System;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Threading;
using static TriviaGUI.respondsCodes.resCodes;
using static TriviaGUI.requestCodes.reqCodes;
using Newtonsoft.Json;

namespace TriviaGUI
{
    public partial class QustionWindow : Window
    {
        private  Communicator communicator;
        private int timePerQuestion;
        private DispatcherTimer _timer;
        private int playerCount;
        private int questionCount;
        private int currentTimeLeft;

        public QustionWindow(Communicator comm, int player_count, int number_questions, int time_per_question)
        {
            InitializeComponent();
            this.communicator = comm;
            this.playerCount = player_count;
            this.timePerQuestion = time_per_question;
            this.questionCount = number_questions;

            this.Loaded += QustionWindow_Loaded;
        }

        private void QustionWindow_Loaded(object sender, RoutedEventArgs e)
        {
            AskNextQuestion();
        }


        private void AskNextQuestion()
        {
            if (questionCount == 0)
            {
                MessageBox.Show("Finished Questions", "Trivia", MessageBoxButton.OK, MessageBoxImage.Information);

            }

            SetQuestion();
            StartCountdown(timePerQuestion);
        }

        private void StartCountdown(int startTime)
        {
            currentTimeLeft = startTime;
            CountdownText.Text = "Time Left: " + currentTimeLeft.ToString();

            _timer = new DispatcherTimer();
            _timer.Interval = TimeSpan.FromSeconds(1);
            _timer.Tick += (s, e) =>
            {
                currentTimeLeft--;
                if (currentTimeLeft > 0)
                {
                    CountdownText.Text = "Time Left: " + currentTimeLeft.ToString();
                }

                if (currentTimeLeft <= 0)
                {
                    _timer.Interval = TimeSpan.FromSeconds(3);
                    //need to add somthing thar shows which button was correct
                    CountdownText.Text = "Done!";
                    _timer.Stop();
                    AskNextQuestion();
                }

            };

            _timer.Start();
        }

        private void SetQuestion()
        {
            try
            {
                byte[] message = JsonSerializer.SerializeMessage((byte)GET_QUESTION_REQUEST_CODE, "");
                communicator.Send(message);

                byte[] responseBytes = communicator.Receive();
                var deserializer = new JsonDeserializer(responseBytes);
                GetQuestionResponse getStateResponse = deserializer.DeserializeContent<GetQuestionResponse>();

                QuestionText.Text = getStateResponse.Question;

                AnswerBtn1.Content = getStateResponse.Answers[0];
                AnswerBtn2.Content = getStateResponse.Answers[1];
                AnswerBtn3.Content = getStateResponse.Answers[2];
                AnswerBtn4.Content = getStateResponse.Answers[3];
                questionCount--;
            }
            catch
            {
                MessageBox.Show("Error parsing room list response.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
            }

        }

        private void Answer_Click(object sender, RoutedEventArgs e)
        {
            if (sender is Button btn)
            {
                try
                {
                    int ansNum = btn.Name[Name.Length - 1];

                    string json = JsonConvert.SerializeObject(new
                    {
                        answerId = ansNum
                    });

                    byte[] message = JsonSerializer.SerializeMessage((byte)SUBMIT_ANSWER_REQUEST_CODE, json);
                    communicator.Send(message);

                    byte[] responseBytes = communicator.Receive();
                    var deserializer = new JsonDeserializer(responseBytes);
                    SubmitAnswerResponse getStateResponse = deserializer.DeserializeContent<SubmitAnswerResponse>();

                }
                catch
                {
                    MessageBox.Show("Error parsing room list response.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                }
            }
        }

        // Optional: Shuffle helper
        private void RandomizeArray(string[] array)
        {
            var rnd = new System.Random();
            for (int i = array.Length - 1; i > 0; i--)
            {
                int j = rnd.Next(i + 1);
                (array[i], array[j]) = (array[j], array[i]);
            }
        }
    }
}
