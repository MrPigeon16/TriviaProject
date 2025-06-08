using Newtonsoft.Json;
using System;
using static TriviaGUI.respondsCodes.resCodes;
using static TriviaGUI.requestCodes.reqCodes;
using System.Collections.Generic;
using System.Threading;
using System.Windows;

namespace TriviaGUI
{
    public partial class PlayerJoinRoomWaiting : Window
    {
        private Communicator communicator;
        private string roomName;
        private int questionCount;
        private int timeLimitPerQuestion;
        private List<string> participants;
        Menu menu;
        //private int hasGameBegun = 0;
        private bool isRunning = true;
        private Thread refreshThread;


        public PlayerJoinRoomWaiting(Communicator comm, Menu prevMenu, string roomName, int questionCount, int timeLimitPerQuestion /*List<string> participants*/)
        {
            this.communicator = comm;
            InitializeComponent();
            

            this.roomName = roomName;
            this.questionCount = questionCount;
            this.timeLimitPerQuestion = timeLimitPerQuestion;
            this.menu = prevMenu;
            //this.participants = participants;

            SetupUI();

            refreshThread = new Thread(refreshingData);
            refreshThread.IsBackground = true;
            refreshThread.Start();
        }

        private void SetupUI()
        {
            RoomTitle.Text = $"You are connected to room {roomName}";
            RoomName.Text = $"Room: {roomName}";
            NumberOfQuestions.Text = $"Questions: {questionCount}";
            TimePerQuestion.Text = $"Time per Question: {timeLimitPerQuestion} sec";

            UsersListBox.Items.Clear();
            //foreach (string user in participants)
            //{
            //    UsersListBox.Items.Add(user);
            //}
        }

        private GetStateRoomResponse getRoomState()
        {
            try
            {
                byte[] message = JsonSerializer.SerializeMessage((byte)GET_ROOM_STATE_REQUEST_CODE, "");
                communicator.Send(message);

                byte[] responseBytes = communicator.Receive();
                //string json = new JsonDeserializer(responseBytes).JsonContent;
                //var data = JsonConvert.DeserializeObject<GetStateRoomResponse>(json);
                var deserializer = new JsonDeserializer(responseBytes);
                GetStateRoomResponse getStateResponse = deserializer.DeserializeContent<GetStateRoomResponse>();
                return getStateResponse;
            }
            catch
            {
                MessageBox.Show("Error parsing room list response.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                return null;
            }
        }

        private void LeaveRoomBtn(object sender, RoutedEventArgs e)
        {
            StopRefreshingThread();

            byte[] leaveRoomMessage = JsonSerializer.SerializeMessage((byte)LEAVE_ROOM_REQUEST_CODE, roomName);
            communicator.Send(leaveRoomMessage);
            byte[] responseBytes = communicator.Receive();
            var deserializer = new JsonDeserializer(responseBytes);
            LeaveRoomResponse leaveResponse = deserializer.DeserializeContent<LeaveRoomResponse>();
            if (leaveResponse.Status == (int)SUCCESS)
            {
                this.Close();
                menu.Show();
            }
            else
            {
                MessageBox.Show("Failed to leave the room.", "Leave Room Failed", MessageBoxButton.OK, MessageBoxImage.Warning);
                this.Close();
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
            GetStateRoomResponse roomState = getRoomState();
            participants = roomState.Players;
            //hasGameBegun = roomState.HasGameBegun;
            if(roomState.Status == -1)
            {
                StopRefreshingThread();

                byte[] leaveRoomMessage = JsonSerializer.SerializeMessage((byte)LEAVE_ROOM_REQUEST_CODE, roomName);
                communicator.Send(leaveRoomMessage);
                byte[] responseBytes = communicator.Receive();
                var deserializer = new JsonDeserializer(responseBytes);
                LeaveRoomResponse leaveResponse = deserializer.DeserializeContent<LeaveRoomResponse>();
                if (leaveResponse.Status == (int)SUCCESS)
                {
                    this.Close();
                    menu.Show();
                }
                else
                {
                    MessageBox.Show("Failed to leave the room.", "Leave Room Failed", MessageBoxButton.OK, MessageBoxImage.Warning);
                    this.Close();
                }
            }
            else if(roomState.HasGameBegun)
            {
                
                QustionWindow qustionWindow = new QustionWindow(communicator, menu, participants.Count, questionCount, timeLimitPerQuestion);

                qustionWindow.Show();
                this.Hide();
                StopRefreshingThread();
            }
            else if(roomState.Players != null)
            {
                UpdateParticipants(roomState.Players);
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
            if (refreshThread != null && refreshThread.IsAlive)
            {
                refreshThread = null;
            }
        }
    }
}
