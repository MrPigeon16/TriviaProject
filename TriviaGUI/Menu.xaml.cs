using Newtonsoft.Json;
using System;
using System.Windows;
using static TriviaGUI.respondsCodes.resCodes;
using static TriviaGUI.requestCodes.reqCodes;
using Newtonsoft.Json.Serialization;

namespace TriviaGUI
{
    public partial class Menu : Window
    {
        private Communicator communicator;
        private StartScreen startScreen;
        private string username;

        public Menu(Communicator comm, StartScreen screen, string username)
        {
            InitializeComponent();
            this.communicator = comm;
            this.startScreen = screen;
            this.username = username;
            UsernameDisplay.Text = $"Welcome, {username}";
        }

        private void ClickCreateRoomBtn(object sender, RoutedEventArgs e)
        {
            // Navigate to CreateRoom window
            CreateRoom createRoom = new CreateRoom(communicator, this, username);
            createRoom.Show();
            this.Hide();
        }

        private void ClickJoinRoomBtn(object sender, RoutedEventArgs e)
        {
            WaitingRoomWindow waitingRoomWin = new WaitingRoomWindow(communicator, this);
            waitingRoomWin.Show();
            this.Hide();
          
        }


        private void ClickMyStatusBtn(object sender, RoutedEventArgs e)
        {
            myStatusWindow myStatusWindow = new myStatusWindow(communicator, this);
            myStatusWindow.Show();
            this.Hide();
        }

        private void ClickBestScoresBtn(object sender, RoutedEventArgs e)
        {
            BestScores bestScoresWindow = new BestScores(communicator, this);
            bestScoresWindow.Show();
            this.Hide();
        }

        private void ClickSignOutBtn(object sender, RoutedEventArgs e)
        {
            string json = "Logging out...";

            byte[] logoutJson = JsonSerializer.SerializeMessage((byte)LOGOUT_REQUEST_CODE ,json);
            communicator.Send(logoutJson);
            
            byte[] responseBytes = communicator.Receive();
            var deserializer = new JsonDeserializer(responseBytes);
            LogoutResponse loginRes = deserializer.DeserializeContent<LogoutResponse>();

            if (loginRes.Status == 1)
            {
                startScreen.Show();
                this.Close();

            }
            else
            {
            }

        }

        private void ClickAddQuestionBtn(object sender, RoutedEventArgs e)
        {
            AddQuestion addQuestionWindow = new AddQuestion(communicator, this);
            addQuestionWindow.Show();
            this.Hide();

        }

        private void ClickExitBtn(object sender, RoutedEventArgs e)
        {
            

            byte[] logoutJson = JsonSerializer.SerializeMessage((byte)EXIT_CLIENT_REQUEST_CODE, "");
            communicator.Send(logoutJson);

            //  When debug it not always kill the process, this will run when debug and make sure the debug process is killed
            System.Diagnostics.Process.GetCurrentProcess().Kill();


            Application.Current.Shutdown();
        
            


        }


    }
}
