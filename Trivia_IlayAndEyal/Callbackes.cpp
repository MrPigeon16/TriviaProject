#include "Callbackes.h"


int DoesPasswordMatch(void* data, int argc, char** argv, char** azColName)
{
    string* namePtr = static_cast<string*>(data); //this is a pointer to the fourth var of the exec request
    *namePtr = argv[0];
    return 0;
}

int GetPictureList(void* data, int argc, char** argv, char** azColName)
{
    std::list<Question>* questionList = static_cast<std::list<Question>*>(data);
    string question, ans1, ans2, ans3, correctAns;
    for (int i = 0; i < argc; i++)
    {
        if (string(azColName[i]) == "ANS1") {
            ans1 = argv[i];
        }
        else if (string(azColName[i]) == "ANS2") {
            ans2 = argv[i];
        }
        else if (string(azColName[i]) == "ANS3") {
            ans3 = argv[i];
        }
        else if (string(azColName[i]) == "CORRECT_ANS") {
            correctAns = argv[i];
        }
        else if (string(azColName[i]) == "QUESTION") {
            question = argv[i];
        }
    }
    Question newQuestion(question, ans1, ans2, ans3, correctAns);
    questionList->push_back(newQuestion);
    return 0;
}

int GetAvgTurnTime(void* data, int argc, char** argv, char** azColName)
{
    float* idPtr = static_cast<float*>(data); //this is a pointer to the fourth var of the exec request
    *idPtr = std::stof(argv[0]);
    return 0;
}

int GetSingleNumber(void* data, int argc, char** argv, char** azColName)
{
    int* idPtr = static_cast<int*>(data); //this is a pointer to the fourth var of the exec request
    *idPtr = std::atoi(argv[0]);
    return 0;
}

int GetHighScores(void* data, int argc, char** argv, char** azColName)
{
    std::vector<string>* scoreList = static_cast<std::vector<string>*>(data);
    string name, score;
    for (int i = 0; i < argc; i++)
    {
        if (string(azColName[i]) == "HIGH_SCORE") 
        {
            score = argv[i];
        }
        else if (string(azColName[i]) == "USER")
        {
            name = argv[i];
        }
    }

    scoreList->push_back(name + ": " + score);
    return 0;
}

int GetGameIds(void* data, int argc, char** argv, char** azColName)
{
    std::vector<int>* gameIds = static_cast<std::vector<int>*>(data);
    for (int i = 0; i < argc; i++)
    {
        if (string(azColName[i]) == "HIGH_SCORE") {
            gameIds->push_back(std::atoi(argv[0]));
        }
    }
    return 0;
}
