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
            menu.Show();
            this.Close();
        }
        private void StartGameBtn(object sender, RoutedEventArgs e)
        {

            MessageBox.Show("Game Started!");

        }

    }
}
