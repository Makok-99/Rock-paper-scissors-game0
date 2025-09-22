#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

enum enGame { Stone = 1, Paper = 2, Scissors = 3 };
enum enWinner { Player = 1, PC = 2, Draw = 3 };

struct stRound
{
    short RoundNumber = 0;
    enGame Player;
    enGame Pc;
    enWinner Winner;
    string Winner__Name;
};

struct stGame
{
    short Game_Rounds = 0;
    short Player_win = 0;
    short Pc_win = 0;
    short Draw_Times = 0;
    enWinner Game_Winner;
    string Winner_Name = "";
};

int randnum(int From, int To)
{
    return rand() % (To - From + 1) + From;
}

string Winner(enWinner Winner)
{
    string arrWinnerName[3] = { "Player", "PC", "No Winner" };
    return arrWinnerName[Winner - 1];
}

string Name(enGame Choice)
{
    string arrGameChoices[3] = { "Stone", "Paper", "Scissors" };
    return arrGameChoices[Choice - 1];
}

enWinner WIN_TO_GAME(int player, int PC)
{
    if (player > PC) return enWinner::Player;
    else if (PC > player) return enWinner::PC;
    else return enWinner::Draw;
}

enWinner mon_player_OR_Pc(stRound info)
{
    if (info.Player == info.Pc)
    {
        return enWinner::Draw;
    }

    switch (info.Player)
    {
    case enGame::Stone:
        if (info.Pc == enGame::Paper)
            return enWinner::PC;
        break;
    case enGame::Paper:
        if (info.Pc == enGame::Scissors)
            return enWinner::PC;
        break;
    case enGame::Scissors:
        if (info.Pc == enGame::Stone)
            return enWinner::PC;
        break;
    }
    return enWinner::Player;
}

enGame GetPc()
{
    return (enGame)randnum(1, 3);
}

enGame ReadPlayer()
{
    short Choice;
    do
    {
        cout << "\nYour Choice: [1]:Stone, [2]:Paper, [3]:Scissors? ";
        cin >> Choice;
    } while (Choice < 1 || Choice > 3);
    return (enGame)Choice;
}

void scaren_Color(enWinner win)
{
    switch (win)
    {
    case enWinner::Player:
        system("color 2F"); // أخضر
        break;
    case enWinner::PC:
        system("color 4F"); // أحمر
        break;
    case enWinner::Draw:
        system("color 6F"); // أصفر
        break;
    }
}

void PrintRoundResults(stRound RoundInfo)
{
    scaren_Color(RoundInfo.Winner); // تغيير اللون حسب الجولة

    cout << "\n____________ Round [" << RoundInfo.RoundNumber << "] ____________\n\n";
    cout << "Player1 Choice: " << Name(RoundInfo.Player) << endl;
    cout << "Computer Choice: " << Name(RoundInfo.Pc) << endl;
    cout << "Round Winner   : [" << RoundInfo.Winner__Name << "]\n";
    cout << "_________________________________________\n" << endl;
}

stGame PlayGame(short HowManyRounds)
{
    stRound RoundInfo;
    short Player1WinTimes = 0, ComputerWinTimes = 0, DrawTimes = 0;

    for (short GameRound = 1; GameRound <= HowManyRounds; GameRound++)
    {
        cout << "\nRound [" << GameRound << "] begins:\n";
        RoundInfo.RoundNumber = GameRound;
        RoundInfo.Player = ReadPlayer();
        RoundInfo.Pc = GetPc();
        RoundInfo.Winner = mon_player_OR_Pc(RoundInfo);
        RoundInfo.Winner__Name = Winner(RoundInfo.Winner);

        if (RoundInfo.Winner == enWinner::Player)
            Player1WinTimes++;
        else if (RoundInfo.Winner == enWinner::PC)
            ComputerWinTimes++;
        else
            DrawTimes++;

        PrintRoundResults(RoundInfo);
    }

    return { HowManyRounds, Player1WinTimes, ComputerWinTimes, DrawTimes,
             WIN_TO_GAME(Player1WinTimes, ComputerWinTimes),
             Winner(WIN_TO_GAME(Player1WinTimes, ComputerWinTimes)) };
}

string tap(short num)
{
    string t = "";
    for (int i = 1; i <= num; i++)
    {
        t = t + "\t";
        cout << t;
    }
    return t;
}

void show_game(stGame info)
{
    cout << tap(2) << "____________________ G A M E ___R E S U L T____________________  \n";
    cout << tap(2) << " game round    " << info.Game_Rounds << endl;
    cout << tap(2) << " player wins   > " << info.Player_win << endl;
    cout << tap(2) << " pc wins       > " << info.Pc_win << endl;
    cout << tap(2) << " draws         > " << info.Draw_Times << endl;
    cout << tap(2) << " Final Winner  > " << info.Winner_Name << endl;
    cout << tap(2) << "_____________________________________________________" << endl;
}

void printgameover()
{
    cout << tap(2) << "_____________________________________________________\n" << endl;
    cout << tap(2) << "           ++++  G  A  M  E   O  V  E  R  ++++    " << endl;
    cout << tap(2) << "_____________________________________________________\n" << endl;
}

void StartGame()
{
    char PlayAgain = 'Y';

    do
    {
        system("color 0F"); // reset لون الشاشة للأبيض كل جيم جديد

        short Rounds;
        cout << "\nHow many rounds do you want to play? ";
        cin >> Rounds;

        stGame GameResults = PlayGame(Rounds);

        show_game(GameResults);

        printgameover();

        cout << "\nDo you want to play again? (Y/N): ";
        cin >> PlayAgain;

    } while (PlayAgain == 'Y' || PlayAgain == 'y');

    cout << "\nThanks for playing! Goodbye.\n";
}

int main()
{
    srand((unsigned)time(NULL));
    StartGame();

    return 0;
}
