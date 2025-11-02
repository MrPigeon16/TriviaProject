using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Data;
using System.Windows.Documents;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Windows.Shapes;
using static TriviaGUI.respondsCodes.resCodes;
using static TriviaGUI.requestCodes.reqCodes;
using System.Threading;
using Newtonsoft.Json;
namespace TriviaGUI
{
    /// <summary>
    /// Interaction logic for CreatorWaitingRoomWindow.xaml
    /// </summary>
    public partial class CreatorWaitingRoomWindow : Window
    {
        private Communicator communicator;
        private Menu menu;
        private List<string> participants;
        private int questionCount;
        private int timePerQuestion;
        private bool isRunning = true;
        private Thread refreshThread;

        public CreatorWaitingRoomWindow(Communicator comm, Menu previousMenu, string theRoomName ,int max_players, int number_questions, int time_per_question)
        {
            InitializeComponent();
            this.communicator = comm;
            this.menu = previousMenu;
            
            RoomName.Text = $"You are connected to room: {theRoomName}";
            maxNumberOfPlayers.Text = $"max number of players: {max_players}";
            timePerQustion.Text = $"Time per question {time_per_question}";
            numberOfQustions.Text = $"You are connected to room: {number_questions}";

            timePerQuestion = time_per_question;
            questionCount = number_questions;

            refreshThread = new Thread(refreshingData);
            refreshThread.IsBackground = true;
            refreshThread.Start();
        }

        private void CloseRoomBtn(object sender, RoutedEventArgs e)
        {
            StopRefreshingThread();
            string json = "Closing room...";
            byte[] closeRoomJson = JsonSerializer.SerializeMessage((byte)CLOSE_ROOM_REQUEST_CODE, json);

            communicator.Send(closeRoomJson);
            byte[] serverRes = communicator.Receive();
            var deserializer = new JsonDeserializer(serverRes);
            CloseRoomResponse closeRoomRes = deserializer.DeserializeContent<CloseRoomResponse>();
            if (closeRoomRes.Status == 1)
            {
                MessageBox.Show("Room closed successfully!", "Success", MessageBoxButton.OK, MessageBoxImage.Information);
            }
            else
            {
                MessageBox.Show("Failed to close the room. Please try again.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
            }
            menu.Show();
            this.Close();
        }
        private void StartGameBtn(object sender, RoutedEventArgs e)
        {
            string json = "starting game...";
            StopRefreshingThread();
            byte[] closeRoomJson = JsonSerializer.SerializeMessage((byte)START_GAME_REQUEST_CODE, json);

            communicator.Send(closeRoomJson);
            byte[] serverRes = communicator.Receive();
            var deserializer = new JsonDeserializer(serverRes);
            StartGameResponse startGameRes = deserializer.DeserializeContent<StartGameResponse>();
            if (startGameRes.Status == 1)
            {
                //MessageBox.Show("game startes successfully!", "Success", MessageBoxButton.OK, MessageBoxImage.Information);
            }
            else
            {
                MessageBox.Show("Failed to start the game. Please try again.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
            }

            QustionWindow qustionWindow = new QustionWindow(communicator, menu, participants.Count, questionCount, timePerQuestion);

            qustionWindow.Show();
            this.Hide();
            
        }

        private GetStateRoomResponse getRoomState()
        {
            try
            {
                if(isRunning)
                {
                    byte[] message = JsonSerializer.SerializeMessage((byte)GET_ROOM_STATE_REQUEST_CODE, "");
                    communicator.Send(message);

                    byte[] responseBytes = communicator.Receive();
                    string json = new JsonDeserializer(responseBytes).JsonContent;
                    var data = JsonConvert.DeserializeObject<GetStateRoomResponse>(json);
                    GetStateRoomResponse getStateResponse = new GetStateRoomResponse();
                    getStateResponse.players = data.players;
                    getStateResponse.status = data.status;  
                    getStateResponse.questionCount = data.questionCount;
                    getStateResponse.hasGameBegun = data.hasGameBegun;
    
                    return getStateResponse;
                }
                return null;
            }
            catch
            {
                MessageBox.Show("Error parsing room list response.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                return null;
            }
        }

        public void UpdateParticipants(List<string> newParticipants)
        {
            participants = newParticipants;
            UsersListBox.Items.Clear();
            foreach (string user in participants)
            {
                UsersListBox.Items.Add(user);
            }
        }

        private void LoadRoomState()
        {
            if(isRunning)
            {
                GetStateRoomResponse roomState = getRoomState();
                participants = roomState.players;
                if (roomState.players != null)
                {
                    UpdateParticipants(roomState.players);
                }
            }
        }

        private void refreshingData()
        {
            while (isRunning)
            {
                Dispatcher.Invoke(() => LoadRoomState());
                Thread.Sleep(3000);
            }
        }

        private void StopRefreshingThread()
        {
            isRunning = false;
            refreshThread = null;
        }

    }
}
