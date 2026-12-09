#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;


enum enQuestionLevel {Easy = 1, Medium = 2, Hard = 3, MixLVL = 4};

enum enOperationType {Addition = 1, Substruct = 2, Multiplication = 3, Division = 4, MixOP = 5};

enum enAnswerResult {Right = 1, Wrong = 2, Draw = 3};


struct stQuiz
{
    short NumberOfQuestions = 0;
    enQuestionLevel ChosenLevelByUser;
    enOperationType ChosenOperatorByUser;
    enAnswerResult AnswerResult;
};

struct stGameResults
{
    short GameQuestions = 0;
    short RightAnswersTimes = 0;
    short WrongAnswersTimes = 0;
    enAnswerResult AnswerResult;
};

void SetScreenColor(enAnswerResult AnswerResult);
int HowManyRounds();
int RandomNumber(int From, int To);
void ResetScreen();
string ChoiceLevel(stQuiz RoundInfo);
string UserStatus(stGameResults RoundInfo);
string ChoiceOperator(stQuiz RoundInfo);
void PrintRoundResults(stQuiz RoundInfo);
enQuestionLevel QuestionLevel();
enOperationType OperationType();
int ChosenLevel(enQuestionLevel RoundInfo);
enOperationType MixOperator();
enQuestionLevel MixLevel();
char OperatorChar(enOperationType RoundInfo);
bool CheckQuestionResult(enOperationType OpType, int Number1, int Number2, int UserAnswer);
void ArithmeticQuestion(stQuiz &RoundInfo);
enAnswerResult WhoWonTheGame(short &RightAnswerTimes, short &WrongAnswerTimes);
stGameResults PlayGame(int NumberOfRounds);
string Tabs(int Number);
void ShowOverScreen();
void ShowFinalResult(stGameResults FinalResult);
void StartGame();


int main()
{
    srand(static_cast<unsigned>(time(NULL)));
    StartGame();
    return 0;
}

    void SetScreenColor(enAnswerResult AnswerResult)
    {
            switch (AnswerResult)
            {
            case enAnswerResult::Right:
                system("color 2F");

            break;
            case enAnswerResult::Wrong:
                system("color 4F");
                cout << "\a";
            break;
            default:
                system("color 6F");
            break;
            }
    }



int HowManyRounds()
{
    int NumberOfQuestion = 0;
    cout << "How Many Numbers Do You Want To Answer = ";
    cin >> NumberOfQuestion;
    return NumberOfQuestion;
}

int RandomNumber(int From, int To)
{
    int Random = rand() % (To - From + 1) + From;
    return Random;
}




void ResetScreen()
{
    system("cls");
    system("color 0f");
}


string ChoiceLevel(stQuiz RoundInfo)
{
    string Choices[4] = {"Easy" , "Medium" , "Hard", "Mix"};
    return Choices[RoundInfo.ChosenLevelByUser - 1];
}

string UserStatus(stGameResults RoundInfo)
{
    switch (RoundInfo.AnswerResult)
    {
    case enAnswerResult::Right:
        return "Passed";
        break;
    case enAnswerResult::Wrong:
        return "Failed";
        break;
    default:
        return "Draw";
        break;
    }
}


string ChoiceOperator(stQuiz RoundInfo)
{
    string Choices[5] = {"Addition", "Substruct", "Multiplication" , "Division", "Mix"};
    return Choices[RoundInfo.ChosenOperatorByUser - 1];
}

    void PrintRoundResults(stQuiz RoundInfo)
    {
        cout << "\n____________ Round [" << RoundInfo.NumberOfQuestions << "] ____________\n";
        cout << "The Chosen Level = " << ChoiceLevel(RoundInfo) << "\n";
        cout << "The Chosen Operator = " << ChoiceOperator(RoundInfo) << "\n";
        cout << "_________________________________________\n" << endl;
        SetScreenColor(RoundInfo.AnswerResult);
    }

    enQuestionLevel QuestionLevel()
    {
        short QuestionLevel = 0;
        cout << "Enter Questions Level [1] Easy, [2] Medium, [3] Hard, [4] Mix\n";
        cin >> QuestionLevel;
        return static_cast<enQuestionLevel>(QuestionLevel);
    }

    enOperationType OperationType()
    {
        short OperationType = 0;
        cout << "Enter Operation Type [1] Add, [2] Sub, [3] Mul, [4] Div, [5] Mix\n";
        cin >> OperationType;
        return static_cast<enOperationType>(OperationType);
    }


    int ChosenLevel(enQuestionLevel RoundInfo)
    {
        switch (RoundInfo)
        {
        case enQuestionLevel::Easy:
            return RandomNumber(1, 9);
        break;
        case enQuestionLevel::Medium:
            return RandomNumber(10, 99);
        break;
        case enQuestionLevel::Hard:
            return RandomNumber(100, 1000);
        break;
            default:
            return RandomNumber(1, 1000);
            break;
        }
    }

    enOperationType MixOperator()
    {
        return static_cast<enOperationType>(RandomNumber(1, 4));
    }

    enQuestionLevel MixLevel()
    {
        return static_cast<enQuestionLevel>(RandomNumber(1, 3));
    }
    

    char OperatorChar(enOperationType RoundInfo)
    {
        switch (RoundInfo)
        {
        case enOperationType::Addition:
            return '+';
        break;
        case enOperationType::Substruct:
            return '-';
        break;
        case enOperationType::Division:
            return '/';
        break;
        case enOperationType::Multiplication:
            return '*';
        break;
        default:
            return '+';
        break;
        }
    }




    bool CheckQuestionResult(enOperationType OpType, int Number1, int Number2, int UserAnswer)
    {
        switch (OpType)
        {
        case enOperationType::Addition:
            return (Number1 + Number2 == UserAnswer);
            break;
        case enOperationType::Substruct:
            return (Number1 - Number2 == UserAnswer);
            break;
        case enOperationType::Multiplication:
            return (Number1 * Number2 == UserAnswer);
            break;
        case enOperationType::Division:
            return (Number1 / Number2 == UserAnswer);
            break;
        default:
            return false;
            break;
        }
        
    }


    void ArithmeticQuestion(stQuiz &RoundInfo)
    {
        int Result = 0;
        enQuestionLevel LevelType = RoundInfo.ChosenLevelByUser;
        enOperationType OperationType = RoundInfo.ChosenOperatorByUser;
        if(LevelType == enQuestionLevel::MixLVL)
        {
            LevelType = MixLevel();
        }
        int Number1 = ChosenLevel(LevelType);
        int Number2 = ChosenLevel(LevelType);

        if (OperationType == enOperationType::MixOP)
        {
            OperationType = MixOperator();
        }
        cout << Number1 << "\n";
        cout << Number2 << " " << OperatorChar(OperationType);
        cout << "\n________\n";
        cin >> Result;
        if (CheckQuestionResult(OperationType, Number1, Number2, Result) == true)
        {
            RoundInfo.AnswerResult = enAnswerResult::Right;
        } else
        {
            RoundInfo.AnswerResult = enAnswerResult::Wrong;
        }
        

    }

    enAnswerResult WhoWonTheGame(short &RightAnswerTimes, short &WrongAnswerTimes)
    {
        if (RightAnswerTimes > WrongAnswerTimes)
            return enAnswerResult::Right;
        else if(RightAnswerTimes < WrongAnswerTimes)
            return enAnswerResult::Wrong;
        else
            return enAnswerResult::Draw;
    }

stGameResults PlayGame(int NumberOfRounds)
{
    stQuiz RoundInfo;
    short RightAnswersTimes = 0, WrongAnswersTimes = 0;
    RoundInfo.ChosenLevelByUser = QuestionLevel();
    RoundInfo.ChosenOperatorByUser = OperationType();
    for (int GameRound = 1; GameRound <= NumberOfRounds; GameRound++)
    {
        RoundInfo.NumberOfQuestions = GameRound;
        cout << "Question [" << GameRound << "/" << NumberOfRounds << "]\n";
        ArithmeticQuestion(RoundInfo);
        PrintRoundResults(RoundInfo);
        if (RoundInfo.AnswerResult == enAnswerResult::Right)
        {
            RightAnswersTimes++;
        } else if (RoundInfo.AnswerResult == enAnswerResult::Wrong)
        {
            WrongAnswersTimes++;
        }
    }

    return {RoundInfo.NumberOfQuestions, RightAnswersTimes, WrongAnswersTimes, WhoWonTheGame(RightAnswersTimes, WrongAnswersTimes)};  //  Uniform Initialization
}

string Tabs(int Number)
{
    string Tabs = "";
    for (int i = 1; i <= Number; i++)
    {
        Tabs += "\t";
    }
    return Tabs;
}
void ShowOverScreen()
{
    cout << Tabs(2) << "__________________________________________________________\n\n";
    cout << Tabs(2) << "                 +++ G a m e  O v e r +++\n";
    cout << Tabs(2) << "__________________________________________________________\n\n";
}

    void ShowFinalResult(stGameResults FinalResult)
    {
        cout << Tabs(2) << "_____________________ [Game Results ]_____________________\n\n";
        cout << Tabs(2) << "The Number Of Questions        : " << FinalResult.GameQuestions << endl;
        cout << Tabs(2) << "The Number Of Right Answers  : " << FinalResult.RightAnswersTimes << endl;
        cout << Tabs(2) << "The Number Of Wrong Answers : " << FinalResult.WrongAnswersTimes << endl;
        cout << Tabs(2) << "Student Status : " << UserStatus(FinalResult) << endl;
        cout << Tabs(2) << "___________________________________________________________\n";

        SetScreenColor(FinalResult.AnswerResult);
    }

    void StartGame()
    {
        char PlayAgain = 'Y';
        do
        {
            ResetScreen();
            stGameResults GameResults = PlayGame(HowManyRounds());
            ShowOverScreen();
            ShowFinalResult(GameResults);
            cout << endl << Tabs(3) << "Do you want to play again? Y/N? ";
            cin >> PlayAgain;
        } while (PlayAgain == 'Y' || PlayAgain == 'y');
        
    }
