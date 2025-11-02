using System;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Threading;
using static TriviaGUI.respondsCodes.resCodes;
using static TriviaGUI.requestCodes.reqCodes;
using Newtonsoft.Json;
using System.Windows.Media;
using System.Threading;
using System.Threading.Tasks;

namespace TriviaGUI
{
    public partial class QustionWindow : Window
    {
        private Communicator communicator;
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
                System.Threading.Thread.Sleep(1000);
                byte[] finishedMessage = JsonSerializer.SerializeMessage((byte)PLAYER_FINISHED, "");
                communicator.Send(finishedMessage);
                byte[] nothing = communicator.Receive();


                new Thread(() =>
                {
                    bool receivedResults = false;
                    GetGameResultRespone gameResult = null;

                    while (!receivedResults)
                    {
                        byte[] msg = JsonSerializer.SerializeMessage((byte)GET_GAME_RESULT_REQUEST_CODE, "");
                        communicator.Send(msg);
                        byte[] responseBytes = communicator.Receive();
                        string json = new JsonDeserializer(responseBytes).JsonContent;
                        var data = JsonConvert.DeserializeObject<GetGameResultRespone>(json);

                        if (data.Status == 1)
                        {
                            receivedResults = true;
                            gameResult = data;
                        }
                        else
                        {
                            Thread.Sleep(3000);
                        }
                    }

                    Dispatcher.Invoke(() =>
                    {
                        ShowLeaderboard(gameResult);
                    });

                }).Start();
            }
            else
            {
                flag = true;
                hasAnswered = false; 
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
                    if (!hasAnswered)
                    {
                        NoAnswer();
                        HighlightAnsRes(-1);
                        _timer.Stop();
                        Task.Delay(1500).ContinueWith(_ => Dispatcher.Invoke(AskNextQuestion));
                    }
                    CountdownText.Text = "Done!";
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
                MessageBox.Show("Error parsing question response.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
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

                        int ansNum = int.Parse(btn.Name.Substring(btn.Name.Length - 1)) - 1;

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

                        _timer.Stop();

                        Dispatcher.InvokeAsync(async () =>
                        {
                            await Task.Delay(1500); // short delay before loading next question
                            AskNextQuestion();
                        });
                    }
                    else
                    {
                        MessageBox.Show("You already chose: " + tempAns, "Trivia", MessageBoxButton.OK, MessageBoxImage.Information);
                    }
                }
                catch
                {
                    MessageBox.Show("Error submitting answer.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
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
            deserializer.DeserializeContent<SubmitAnswerResponse>();
            flag = false;
        }

        private void HighlightAnsRes(int correctAnsId)
        {
            Button[] buttons = { AnswerBtn1, AnswerBtn2, AnswerBtn3, AnswerBtn4 };
            Brush correctBrush = new SolidColorBrush(Color.FromRgb(144, 190, 109)); // green
            Brush wrongBrush = new SolidColorBrush(Color.FromRgb(240, 128, 128));  // red

            for (int i = 0; i < buttons.Length; i++)
            {
                if (i == correctAnsId)
                {
                    buttons[i].Background = correctBrush;
                }
                else if (buttons[i].Content.ToString() == tempAns)
                {
                    buttons[i].Background = wrongBrush;
                }
                else
                {
                    buttons[i].Background = originalButtonBackgrounds[i];
                }
            }
        }

        private void ShowLeaderboard(GetGameResultRespone results)
        {
            QuestionText.Text = "Game Over! Here are the results:";
            CountdownText.Text = "";

            AnswerBtn1.Visibility = Visibility.Collapsed;
            AnswerBtn2.Visibility = Visibility.Collapsed;
            AnswerBtn3.Visibility = Visibility.Collapsed;
            AnswerBtn4.Visibility = Visibility.Collapsed;

            AnswerButtonsGrid.Visibility = Visibility.Collapsed;
            LeaderboardPanelBorder.Visibility = Visibility.Visible;

            LeaderboardList.Items.Clear();
            foreach (var player in results.results)
            {
                string item = $"{player.userName} - {player.correctAnsCount},  {player.wrongAnsCount},  Avg: {player.averageAnswerTime:F2}s";
                LeaderboardList.Items.Add(item);
            }
        }

        private void BackToMenuBtn_Click(object sender, RoutedEventArgs e)
        {
            byte[] leaveMsg = JsonSerializer.SerializeMessage((byte)LEAVE_GAME_REQUEST_CODE, "");
            communicator.Send(leaveMsg);
            byte[] responseBytes = communicator.Receive();
            var deserializer = new JsonDeserializer(responseBytes);
            LeaveGameResponse getStateResponse = deserializer.DeserializeContent<LeaveGameResponse>();
            this.Close();
            menu.Show();
        }
    }
}
