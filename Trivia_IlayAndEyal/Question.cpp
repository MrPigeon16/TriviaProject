#include "Question.h"

Question::Question() : m_correctAnsId(-1)
{
}

Question::Question(string question, string ans1, string ans2, string ans3, string correctAns) : m_question(question)
{
	std::srand(static_cast<unsigned int>(std::time(0)));
	int randNum = (std::rand() % 4); //generates a number from 0 to 3
	m_correctAnsId = randNum;
	m_possibleAnswers.resize(4);
	m_possibleAnswers[randNum] = correctAns;
	m_possibleAnswers[(randNum + 1) % 4] = ans1;
	m_possibleAnswers[(randNum + 2) % 4] = ans2;
	m_possibleAnswers[(randNum + 3) % 4] = ans3;
}

Question::~Question()
{
}

string Question::getQuestion()
{
	return m_question;
}

vector<string> Question::getPossibleAnswers()
{
	return m_possibleAnswers;
}

int Question::getCorrectAnswerId()
{
	return m_correctAnsId;
}

void Question::printQuestion()
{
	cout << m_question << endl;
	for (int i = 0; i < m_possibleAnswers.size(); i++)
	{
		cout << m_possibleAnswers[i] << endl;
	}
}

bool operator==(Question& lhs, Question& rhs)
{
	return lhs.getQuestion() == rhs.getQuestion() &&
		lhs.getPossibleAnswers() == rhs.getPossibleAnswers() &&
		lhs.getCorrectAnswerId() == rhs.getCorrectAnswerId();
}
