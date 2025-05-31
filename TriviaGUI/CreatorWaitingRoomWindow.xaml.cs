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
namespace TriviaGUI
{
    /// <summary>
    /// Interaction logic for CreatorWaitingRoomWindow.xaml
    /// </summary>
    public partial class CreatorWaitingRoomWindow : Window
    {
        private Communicator communicator;
        private Menu menu;

        public CreatorWaitingRoomWindow(Communicator comm, Menu previousMenu,string theRoomName ,int max_players, int number_questions, int time_per_question)
        {
            InitializeComponent();
            this.communicator = comm;
            this.menu = previousMenu;
            
            RoomName.Text = $"You are connected to room: {theRoomName}";
            maxNumberOfPlayers.Text = $"max number of players: {max_players}";
            timePerQustion.Text = $"Time per question {time_per_question}";
            numberOfQustions.Text = $"You are connected to room: {number_questions}";

        }

        private void CloseRoomBtn(object sender, RoutedEventArgs e)
        {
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

            MessageBox.Show("Game Started!");

        }

    }
}
