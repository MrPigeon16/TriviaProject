using System.Windows;
using System.Windows.Controls;

namespace TriviaGUI
{
    public partial class QustionWindow : Window
    {
        public QustionWindow(Communicator comm, int player_count, int number_questions, int time_per_question)
        {
            InitializeComponent();

            // Example: set question and answers dynamically
            SetQuestion("What is the capital of France?",new string[] { "Berlin", "Paris", "Rome", "London" });
        }

        private void SetQuestion(string question, string[] answers)
        {
            QuestionText.Text = question;

            // Shuffle answers if needed
            // RandomizeArray(answers);

            AnswerBtn1.Content = answers[0];
            AnswerBtn2.Content = answers[1];
            AnswerBtn3.Content = answers[2];
            AnswerBtn4.Content = answers[3];
        }

        private void Answer_Click(object sender, RoutedEventArgs e)
        {
            if (sender is Button btn)
            {
                MessageBox.Show($"You selected: {btn.Content}");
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
