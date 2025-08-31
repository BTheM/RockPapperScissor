#include <iostream>
#include <cmath>
#include <string>
#include <limits>
#include <random>
#include <ctime>
#include <cstdlib>

using namespace std;


enum enRPSChoice {Rock = 1, Papper = 2, Scissor = 3 };
enum enWinner {Player1 = 1, Computer = 2, Draw = 3};


struct stRoundInfo
{
    short RoundNumber = 0;
    enRPSChoice Player1Choice;
    enRPSChoice ComputerChoice;
    enWinner Winner;
    string WinnerName = "";
};

struct stGameResults
{
    short GameRounds = 0;
    short Player1Wins = 0;
    short ComputerWins = 0;
    short DrawTimes = 0;
    enWinner GameWinner;
    string WinnerName = "";
};


int RandomNumber(int from, int to)
{
    int RandNum = rand() % (to - from + 1) + from;
    return RandNum;
}


enWinner WhoWonTheRound(stRoundInfo Roundinfo)
{
    if (Roundinfo.Player1Choice == Roundinfo.ComputerChoice)
    {
        return enWinner::Draw;
    }

    switch (Roundinfo.Player1Choice)
    {
    case enRPSChoice::Rock:
        if (Roundinfo.ComputerChoice == enRPSChoice::Papper)
        {
            return enWinner::Computer;
        }
        break;
    case enRPSChoice::Papper:
        if (Roundinfo.ComputerChoice == enRPSChoice::Scissor)
        {
            return enWinner::Computer;
        }
        break;
    case enRPSChoice::Scissor:
        if (Roundinfo.ComputerChoice == enRPSChoice::Rock)
        {
            return enWinner::Computer;
        }
        break;
    }

    return enWinner::Player1;
}


string WinnerName(enWinner Winner)
{
    string arrWinnerName[3] = { "Player1", "Computer", "DRAW" };
    return arrWinnerName[Winner - 1];
}


string Tabs(short NumberOfTabs)
{
    string t = "";

    for (int i = 0; i < NumberOfTabs; i++)
    {
        t = t + "\t";
        cout << t;
    }
    return t;
}


string ChoiceName(enRPSChoice NumberChoice)
{
    string arrRPSChoiceName[3] = { "Rock", "Papper", "Scissor" };
    return arrRPSChoiceName[NumberChoice - 1];
}


void SetWinnerScreenColor(enWinner Winner)
{
    switch (Winner)
    {
    case enWinner::Player1:
        system("color 2F");
        break;
    case enWinner::Computer:
        system("color 4F");
        cout << "\a";
        break;
    case enWinner::Draw:
        system("color 6F");
        break;
    }
}


void PrintGameOver()
{
    cout << Tabs(2) << "-------------------------------------------------------------------------------------------\n\n";
    cout << Tabs(2) << "                             +++ G A M E   O V E R +++\n\n";
    cout << Tabs(2) << "-------------------------------------------------------------------------------------------\n\n";
}


void PrintFinalGameScore(stGameResults GameResults)
{
        cout << Tabs(2) << "----------------------------------- [Game Results] ----------------------------------------\n\n";
        cout << Tabs(2) << "Game rounds                         : " << GameResults.GameRounds << endl;
        cout << Tabs(2) << "Player 1 wins                       : " << GameResults.Player1Wins << endl;
        cout << Tabs(2) << "Computer wins                       : " << GameResults.ComputerWins << endl;
        cout << Tabs(2) << "Draw times                          : " << GameResults.DrawTimes << endl;
        cout << Tabs(2) << "Final Winner                        : " << WinnerName(GameResults.GameWinner) << endl;
        cout << Tabs(2) << "-------------------------------------------------------------------------------------------\n";

        SetWinnerScreenColor(GameResults.GameWinner);
}


void PrintRoundScore(stRoundInfo Roundinfo)
{
    cout << "\n_________________Round [" << Roundinfo.RoundNumber << "]_________________\n";
    cout << "Player1       choice: " << ChoiceName(Roundinfo.Player1Choice) << endl;
    cout << "Computer      choice: " << ChoiceName(Roundinfo.ComputerChoice) << endl;
    cout << "Round         winner: [" << Roundinfo.WinnerName <<"]" << endl;
    cout << "___________________________________________\n";

    SetWinnerScreenColor(Roundinfo.Winner);
}


enWinner WhoWonTheGame(short PlayerWins, short ComputerWins)
{
    if (PlayerWins > ComputerWins)
        return enWinner::Player1;
    else if (PlayerWins < ComputerWins)
        return enWinner::Computer;
    else
        return enWinner::Draw;
}


stGameResults FillGameResults(short Gamerounds, short PlayerScore, short ComputerScore, short Drawtimes)
{
    stGameResults GameInfo;

    GameInfo.GameRounds = Gamerounds;
    GameInfo.Player1Wins = PlayerScore;
    GameInfo.ComputerWins = ComputerScore;
    GameInfo.DrawTimes = Drawtimes;
    GameInfo.GameWinner = WhoWonTheGame(PlayerScore, ComputerScore);
    GameInfo.WinnerName = WinnerName(GameInfo.GameWinner);

    return GameInfo;
}


void Screenreset()
{
    system("cls");
    system("color 07");
}


short HowManyRounds()
{
    short GameRounds = 1;
    do
    {
        cout << "\nHow many rounds do you wish to play? 1-10\n";
        cin >> GameRounds;
    } while (GameRounds < 1 || GameRounds > 10);

    return GameRounds;
}


enRPSChoice ReadPlayerChoice()
{
    short Choice = 1;

    do
    {
        cout << "\nSelect: [1]: Rock, [2]: Papper, [3]: Scissor \n";
        cin >> Choice;
    } while (Choice < 1 || Choice > 3);

    return (enRPSChoice)Choice;
}


enRPSChoice GetComputerChoice()
{
    return (enRPSChoice)RandomNumber(1, 3);
}


stGameResults PlayGame(short Howmanyrounds)
{
    stRoundInfo RoundInfo;

    short Player1Score = 0, ComputerScore = 0, DrawTimes = 0;

    for (short GameRounds = 1; GameRounds <= Howmanyrounds; GameRounds++)
    {
        cout << "\nRound[" << GameRounds << "] start :\n";
        RoundInfo.RoundNumber = GameRounds;
        RoundInfo.Player1Choice = ReadPlayerChoice();
        RoundInfo.ComputerChoice = GetComputerChoice();
        RoundInfo.Winner = WhoWonTheRound(RoundInfo);
        RoundInfo.WinnerName = WinnerName(RoundInfo.Winner);

        if (RoundInfo.Winner == enWinner::Player1)
            Player1Score++;
        else if (RoundInfo.Winner == enWinner::Computer)
            ComputerScore++;
        else
            DrawTimes++;

        PrintRoundScore(RoundInfo);
    }

    return FillGameResults(Howmanyrounds, Player1Score, ComputerScore, DrawTimes);
}


void StartGame()
{
    char PlayAgain = 'Y';

    do
    {
        Screenreset();
        stGameResults GameResults = PlayGame(HowManyRounds());
        PrintGameOver();
        PrintFinalGameScore(GameResults);

        cout << endl << Tabs(3) << "Do you wish to play more? Y/N ";
        cin >> PlayAgain;
    } while (PlayAgain == 'Y' || PlayAgain == 'y');
}


int main()
{
    srand((unsigned)time(NULL));

    StartGame();
    return 0;
}