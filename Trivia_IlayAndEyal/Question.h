#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;


class Question
{
public:
	Question();
	Question(string question, string ans1, string ans2, string ans3, string correctAns);
	~Question();

	string getQuestion();
	vector<string> getPossibleAnswers();
	int getCorrectAnswerId();
	void printQuestion();


private:
	vector<string> m_possibleAnswers;
	string m_question;
	int m_correctAnsId;
	
};

bool operator==(Question& lhs, Question& rhs);

