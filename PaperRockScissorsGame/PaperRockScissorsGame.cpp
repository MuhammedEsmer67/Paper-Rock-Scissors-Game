#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

enum enGame{Rock = 1, Paper = 2, Scissors = 3};
enum enWinner{Player = 1, Computer = 2, Draw = 3};

struct stRoundInfo
{
	short RoundNumber = 0;
	enGame PlayerChoice;
	enGame ComputerChoice;
	enWinner RoundWinner;
	string RoundWinnerName = "";
};

struct stGameResults
{
	short GameRounds = 0;
	short PlayerWonTimes = 0;
	short ComputerWonTimes = 0;
	short DrawTimes = 0;
	enWinner FinalWinner;
	string FinalWinnerName = "";
};

short fnGenerateRandomNumber(short From, short To)
{
	return rand() % (To - From + 1) + From;
}

string fnWinnerName(enWinner RoundWinner)
{
	string ArrayWinnerName[3] = { "Player", "Computer", "Draw" };

	return ArrayWinnerName[RoundWinner - 1];
}

enWinner fnRoundWinner(stRoundInfo RoundInfo)
{
	if (RoundInfo.PlayerChoice == RoundInfo.ComputerChoice)
		return enWinner::Draw;
	switch (RoundInfo.PlayerChoice)
	{
	case enGame::Rock:
		if (RoundInfo.ComputerChoice == enGame::Paper)
			return enWinner::Computer;
		break;
	case enGame::Paper:
		if (RoundInfo.ComputerChoice == enGame::Scissors)
			return enWinner::Computer;
		break;
	case enGame::Scissors:
		if (RoundInfo.ComputerChoice == enGame::Rock)
			return enWinner::Computer;
		break;
	}

	return enWinner::Player;
}

string fnPlayerChoiceName(enGame PlayerChoice)
{
	string ArrayPlayerChoiceName[3] = { "Rock", "Paper", "Scissors" };

	return ArrayPlayerChoiceName[PlayerChoice - 1];
}

void prSetScreenColor(enWinner Winner)
{
	switch (Winner)
	{
	case enWinner::Draw:
		system("color 6F");
		break;
	case enWinner::Computer:
		cout << "\a";
		system("color 4F");
		break;
	default:
		system("color 2F");
		break;
	}
}

void prPrintRoundInfo(stRoundInfo RoundInfo)
{
	prSetScreenColor(RoundInfo.RoundWinner);

	cout << "\n______________________Round[" << RoundInfo.RoundNumber << "]______________________\n\n";
	cout << "Player Choice  : " << fnPlayerChoiceName(RoundInfo.PlayerChoice) << endl;
	cout << "Computer Choice: " << fnPlayerChoiceName(RoundInfo.ComputerChoice) << endl;
	cout << "Round Winner   : " << RoundInfo.RoundWinnerName << endl;
	cout << "____________________________________________________\n";
}

enWinner fnFinalWinner(short PlayerWonTimes, short ComputerWonTimes)
{
	if (ComputerWonTimes > PlayerWonTimes)
		return enWinner::Computer;
	else if (PlayerWonTimes > ComputerWonTimes)
		return enWinner::Player;
	
	return enWinner::Draw;
}

stGameResults fnFillGameResults(short GameRounds, short PlayerWonTimes, short ComputerWonTimes, short DrawTimes)
{
	stGameResults GameResults;

	GameResults.GameRounds = GameRounds;
	GameResults.PlayerWonTimes = PlayerWonTimes;
	GameResults.ComputerWonTimes = ComputerWonTimes;
	GameResults.DrawTimes = DrawTimes;
	GameResults.FinalWinner = fnFinalWinner(GameResults.PlayerWonTimes, GameResults.ComputerWonTimes);
	GameResults.FinalWinnerName = fnWinnerName(GameResults.FinalWinner);

	return GameResults;
}

enGame fnReadPlayerChoice()
{
	short PlayerChoice = 0;

	do
	{
		cout << "Your Choice: [1]Rock, [2]Paper, [3]Scissors? ";
		cin >> PlayerChoice;
	} while (PlayerChoice < 1 || PlayerChoice > 3);

	return enGame(PlayerChoice);
}

enGame fnGenerateComputerChoice()
{
	return enGame(fnGenerateRandomNumber(1, 3));
}

stGameResults fnFillRoundInfo(short HowManyRounds)
{
	stRoundInfo RoundInfo;
	short PlayerWonTimes = 0, ComputerWonTimes = 0, DrawTimes = 0;

	for (short RoundNumber = 1; RoundNumber <= HowManyRounds; RoundNumber++)
	{
		cout << "\nRound [" << RoundNumber << "] Begins: \n\n";

		RoundInfo.RoundNumber = RoundNumber;
		RoundInfo.PlayerChoice = fnReadPlayerChoice();
		RoundInfo.ComputerChoice = fnGenerateComputerChoice();
		RoundInfo.RoundWinner = fnRoundWinner(RoundInfo);
		RoundInfo.RoundWinnerName = fnWinnerName(RoundInfo.RoundWinner);

		if (RoundInfo.RoundWinner == enWinner::Draw)
			DrawTimes++;
		else if (RoundInfo.RoundWinner == enWinner::Computer)
			ComputerWonTimes++;
		else
			PlayerWonTimes++;

		prPrintRoundInfo(RoundInfo);
	}

	return fnFillGameResults(HowManyRounds, PlayerWonTimes, ComputerWonTimes, DrawTimes);
}

string fnPrintTabs(short TabsNumber)
{
	string t = "";

	for (short x = 1; x < TabsNumber; x++)
		t = t + "\t";

	return t;
}

void prPrintGameOverScreen()
{
	cout << fnPrintTabs(2) << "___________________________________________________________________________\n";
	cout << fnPrintTabs(2) << "                           +++ Game Over +++\n";
	cout << fnPrintTabs(2) << "___________________________________________________________________________\n";
}

void prPrintGameResults(stGameResults GameResults)
{
	prSetScreenColor(GameResults.FinalWinner);

	cout << fnPrintTabs(2) << "__________________________ [Game Results] _________________________________\n";
	cout << fnPrintTabs(2) << "Game Rounds       : " << GameResults.GameRounds << endl;
	cout << fnPrintTabs(2) << "Player Won Times  : " << GameResults.PlayerWonTimes << endl;
	cout << fnPrintTabs(2) << "Computer Won Times: " << GameResults.ComputerWonTimes << endl;
	cout << fnPrintTabs(2) << "Draw Times        : " << GameResults.DrawTimes << endl;
	cout << fnPrintTabs(2) << "The Final Winner  : " << GameResults.FinalWinnerName << endl;
	cout << fnPrintTabs(2) << "___________________________________________________________________________\n";
}

short fnReadHowManyRounds(string Message)
{
	short HowManyRounds = 0;

	do
	{
		cout << Message << endl;
		cin >> HowManyRounds;
	} while (HowManyRounds < 1 || HowManyRounds > 10);

	return HowManyRounds;
}

void prResetScreen()
{
	system("cls");
	system("color 0F");
}

void prStartGame()
{
	char PlayAgain = 'Y';

	do
	{
		prResetScreen();

		stGameResults GameResults = fnFillRoundInfo(fnReadHowManyRounds("How Many Rounds Do You Want To Play (1 to 10)?"));

		prPrintGameOverScreen();
		prPrintGameResults(GameResults);

		cout << endl;
		cout << fnPrintTabs(2) << "Do You Want to Play Again? (Y/N) ";
		cin >> PlayAgain;

	} while (PlayAgain == 'Y' || PlayAgain == 'y');
}

int main()
{
	srand((unsigned)time(NULL));

	prStartGame();


	return 0;
}
