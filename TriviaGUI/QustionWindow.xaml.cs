using System;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Threading;
using static TriviaGUI.respondsCodes.resCodes;
using static TriviaGUI.requestCodes.reqCodes;
using Newtonsoft.Json;
using System.Threading.Tasks;
using System.Windows.Media;
using Newtonsoft.Json.Linq;
using System.Threading;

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
        private bool flag = true;
        private Menu menu;
        private string tempAns;
        private Brush[] originalButtonBackgrounds;
        private bool hasAnswered = false;
        private DateTime questionStartTime;

        public QustionWindow(Communicator comm, Menu previousMenu, int player_count, int number_questions, int time_per_question)
        {
            InitializeComponent();
            this.communicator = comm;
            this.playerCount = player_count;
            this.timePerQuestion = time_per_question;
            this.questionCount = number_questions;
            this.menu = previousMenu;
            originalButtonBackgrounds = new Brush[]
            {
                AnswerBtn1.Background,
                AnswerBtn2.Background,
                AnswerBtn3.Background,
                AnswerBtn4.Background
            };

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

                //need to add game score

                byte[] message = JsonSerializer.SerializeMessage((byte)LEAVE_GAME_REQUEST_CODE, "");
                communicator.Send(message);

                byte[] responseBytes = communicator.Receive();
                var deserializer = new JsonDeserializer(responseBytes);
                LeaveGameResponse getStateResponse = deserializer.DeserializeContent<LeaveGameResponse>();

                if (getStateResponse.Status != 0)
                {
                    menu.Show();
                    this.Hide();
                }
                else
                {
                    MessageBox.Show("Error Leave3 Game response.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                }
                
            }
            else
            {
                flag = true;
                SetQuestion();
                StartCountdown(timePerQuestion);
            }
        }

        private void StartCountdown(int startTime)
        {
            currentTimeLeft = startTime;
            questionStartTime = DateTime.Now;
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
                    if(!hasAnswered)
                    {
                        NoAnswer();
                    }
                    hasAnswered = false;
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

                //reseting the backgrounds after changing color for answer
                AnswerBtn1.Background = originalButtonBackgrounds[0];
                AnswerBtn2.Background = originalButtonBackgrounds[1];
                AnswerBtn3.Background = originalButtonBackgrounds[2];
                AnswerBtn4.Background = originalButtonBackgrounds[3];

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
                    if (flag)
                    {
                        hasAnswered = true;
                        TimeSpan timeTaken = DateTime.Now - questionStartTime;
                        int ansTime = (int)timeTaken.TotalSeconds;

                        int ansNum = int.Parse(btn.Name[btn.Name.Length - 1].ToString());
                        ansNum--;


                        string json = JsonConvert.SerializeObject(new
                        {
                            answerId = ansNum,
                            avgAnsTime = ansTime
                        });

                        byte[] message = JsonSerializer.SerializeMessage((byte)SUBMIT_ANSWER_REQUEST_CODE, json);
                        communicator.Send(message);

                        byte[] responseBytes = communicator.Receive();
                        var deserializer = new JsonDeserializer(responseBytes);
                        SubmitAnswerResponse getStateResponse = deserializer.DeserializeContent<SubmitAnswerResponse>();
                        tempAns = btn.Content.ToString();
                        flag = false;
                        HighlightAnsRes(getStateResponse.correctAnswer);

                    }
                    else
                    {
                        MessageBox.Show("You already chose: " + tempAns, "Trivia", MessageBoxButton.OK, MessageBoxImage.Information);
                    }
                }
                catch
                {
                    MessageBox.Show("Error parsing room list response.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                }
            }
        }

        private void NoAnswer()
        {

            int ansNum = 5;

            string json = JsonConvert.SerializeObject(new
            {
                answerId = ansNum,
                avgAnsTime = (float)timePerQuestion
            });

            byte[] message = JsonSerializer.SerializeMessage((byte)SUBMIT_ANSWER_REQUEST_CODE, json);
            communicator.Send(message);

            byte[] responseBytes = communicator.Receive();
            var deserializer = new JsonDeserializer(responseBytes);
            SubmitAnswerResponse getStateResponse = deserializer.DeserializeContent<SubmitAnswerResponse>();
            flag = false;
        }

        private void HighlightAnsRes(int correctAnsId)
        {
            // Reset all button backgrounds first
            Brush normal1 = new SolidColorBrush(Color.FromRgb(230, 57, 70));  // #E63946
            Brush normal2 = new SolidColorBrush(Color.FromRgb(241, 250, 60)); // #F1FA3C
            Brush normal3 = new SolidColorBrush(Color.FromRgb(42, 157, 143)); // #2A9D8F
            Brush normal4 = new SolidColorBrush(Color.FromRgb(69, 123, 157)); // #457B9D

            AnswerBtn1.Background = normal1;
            AnswerBtn2.Background = normal2;
            AnswerBtn3.Background = normal3;
            AnswerBtn4.Background = normal4;

            // Soft colors for result
            Brush correctBrush = new SolidColorBrush(Color.FromRgb(144, 190, 109));  // Soft green
            Brush wrongBrush = new SolidColorBrush(Color.FromRgb(240, 128, 128));  // Soft red

            switch (correctAnsId)
            {
                case 0:
                    AnswerBtn1.Background = correctBrush;
                    AnswerBtn2.Background = wrongBrush;
                    AnswerBtn3.Background = wrongBrush;
                    AnswerBtn4.Background = wrongBrush;
                    //MessageBox.Show("The correct answer is: " + AnswerBtn1.Content, "Trivia", MessageBoxButton.OK, MessageBoxImage.Information);
                    break;

                case 1:
                    AnswerBtn1.Background = wrongBrush;
                    AnswerBtn2.Background = correctBrush;
                    AnswerBtn3.Background = wrongBrush;
                    AnswerBtn4.Background = wrongBrush;
                    //MessageBox.Show("The correct answer is: " + AnswerBtn2.Content, "Trivia", MessageBoxButton.OK, MessageBoxImage.Information);
                    break;

                case 2:
                    AnswerBtn1.Background = wrongBrush;
                    AnswerBtn2.Background = wrongBrush;
                    AnswerBtn3.Background = correctBrush;
                    AnswerBtn4.Background = wrongBrush;
                    //MessageBox.Show("The correct answer is: " + AnswerBtn3.Content, "Trivia", MessageBoxButton.OK, MessageBoxImage.Information);
                    break;

                case 3:
                    AnswerBtn1.Background = wrongBrush;
                    AnswerBtn2.Background = wrongBrush;
                    AnswerBtn3.Background = wrongBrush;
                    AnswerBtn4.Background = correctBrush;
                    //MessageBox.Show("The correct answer is: " + AnswerBtn4.Content, "Trivia", MessageBoxButton.OK, MessageBoxImage.Information);
                    break;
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
