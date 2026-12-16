#include<iostream>
#include<fstream>
#include<string>
#include<ctime>
#include<cstdlib>
using namespace std;

void creatFile() {
	ifstream fin("words.txt");
	if (fin.good()) {
		fin.close();
		return;
	}
	fin.close();
	ofstream fout("words.txt");
	if (!fout.good())
{
    cout << "Error: Word file could not be created!" << endl;
    return;
}
	fout << "apple" << endl;
	fout << "chair" << endl;
	fout << "hello" << endl;
	fout << "cat" << endl;
	fout << "train" << endl;
	fout << "stone" << endl;
	fout << "sweet" << endl;
	fout << "alle6" << endl;
	fout.close();
}

string toupper(string word) {
	for (int i = 0; i < word.length(); i++) {
		if (word[i] >= 97 && word[i] <= 122) {
			word[i] = word[i] - 32;
		}
	}
	return word;
}

bool isValidWord(string word) {
	if (word.length() != 5) {
		return false;
	}
	for (int i = 0; i < 5; i++) {
		if (word[i] < 65 || word[i] > 90) {
			return false;
		}
	}
	return true;
}

void loadWords(string words[], int& count) {
	ifstream fin("words.txt");
	if (!fin.good()) {
		cout << "File couldnt be opened!" << endl;
		return;
	}
	string word;
	int linenum = 0;
	while (getline(fin, word)) {
		linenum++;
		word = toupper(word);
		if (!isValidWord(word)) {
			cout << "Warning: invalid word at line " << linenum << endl;
			continue;
		}
		if (count == 1000) {
			cout << "array is full!" << endl;
			break;
		}
		words[count] = word;
		count++;
	}
	fin.close();
	if (count == 0)
{
    cout << "Error: Word file is empty or contains no valid words!" << endl;
}
else
{
    cout << count << " valid words loaded successfully." << endl;
}
}


void initializeRandom() {
	srand(static_cast<unsigned int>(time(0)));
}

int getRandomIndex(int totalwords) {
	return rand() % totalwords;
}

string getRandomAnswer(string words[], int totalWords)
{
	int index = getRandomIndex(totalWords);

	return words[index];
}

string selectAnswer(string words[], int totalWords, bool testMode, string testAnswer)
{
	if (testMode == true)
	{
		return toupper(testAnswer);
	}
	else
	{
		return getRandomAnswer(words, totalWords);
	}
}
bool isValidGuess(string guess, string word[], int count) {
	guess = toupper(guess);
	if (!isValidWord(guess)) {
		return false;
	}
	for (int i = 0;i < count;i++) {
		if (guess == word[i]) {
			return true;
		}
	}
	return false;
}

string initializeFeedback()
{
	return "-----";
}


void findGreen(string guess, string answer,
	string& feedback, bool used[])
{
	for (int i = 0; i < 5; i++)
	{
		if (guess[i] == answer[i])
		{
			feedback[i] = 'G';
			used[i] = true;
		}
	}
}


void findYellow(string guess, string answer,
	string& feedback, bool used[])
{
	for (int i = 0; i < 5; i++)
	{
		if (feedback[i] == 'G')
		{
			continue;
		}

		for (int j = 0; j < 5; j++)
		{
			if (guess[i] == answer[j] && used[j] == false)
			{
				feedback[i] = 'Y';
				used[j] = true;
				break;
			}
		}
	}
}

string getFeedback(string guess, string answer)
{
	guess = toupper(guess);
	answer = toupper(answer);
	string feedback = initializeFeedback();

	bool used[5] = { false, false, false, false, false };

	findGreen(guess, answer, feedback, used);

	findYellow(guess, answer, feedback, used);

	return feedback;
}
void initializeKeyboard(char keyboard[]) {
	for (int i = 0;i < 26;i++) {
		keyboard[i] = ' ';
	}
}
void updateKeyboard(char keyboard[], string guess, string feedback) {
	for (int i = 0;i < 5;i++) {
		int index = guess[i] - 'A';
		if (feedback[i] == 'G') {
			keyboard[index] = 'G';
		}
		else if (feedback[i] == 'Y') {
			if (keyboard[index] != 'G') {
				keyboard[index] = 'Y';
			}
		}
		else if (feedback[i] == '-') {
			if (keyboard[index] != 'G' && keyboard[index] != 'Y') {
				keyboard[index] = '-';
			}
		}
	}
}
void displayKeyboard(char keyboard[]) {
	cout << "keyboard state:" << endl;
	for (int i = 0;i < 26;i++) {
		cout << char(i + 'A');
		if (keyboard[i] != ' ') {
			cout << "(" << keyboard[i] << ")";
		}
		cout << " ";

	}
	cout << endl;
}
void initializeStats(int& gamesPlayed, int& gamesWon,
	int& currentStreak, int& bestStreak,
	double& winPercentage, int distribution[])
{
	gamesPlayed = 0;
	gamesWon = 0;
	currentStreak = 0;
	bestStreak = 0;
	winPercentage = 0;

	for (int i = 0; i < 6; i++)
	{
		distribution[i] = 0;
	}
}
void loadStats(int& gamesPlayed, int& gamesWon,
	int& currentStreak, int& bestStreak,
	double& winPercentage, int distribution[])
{
	initializeStats(gamesPlayed, gamesWon, currentStreak,
		bestStreak, winPercentage, distribution);

	ifstream fin("stats.txt");

	if (!fin.good())
	{
		return;
	}

	fin >> gamesPlayed;
	fin >> gamesWon;
	fin >> currentStreak;
	fin >> bestStreak;
	fin >> winPercentage;

	for (int i = 0; i < 6; i++)
	{
		fin >> distribution[i];
	}
	bool invalid = false;

if (gamesPlayed < 0 || gamesWon < 0 ||
    gamesWon > gamesPlayed ||
    currentStreak < 0 || bestStreak < 0 ||
    currentStreak > bestStreak ||
    bestStreak > gamesWon ||
    winPercentage < 0 || winPercentage > 100)
{
    invalid = true;
}

int totalWins = 0;

for (int i = 0; i < 6; i++)
{
    if (distribution[i] < 0)
    {
        invalid = true;
    }

    totalWins += distribution[i];
}

if (totalWins != gamesWon)
{
    invalid = true;
}

	if (fin.fail() || invalid)
	{
		cout << "Invalid statistics file!" << endl;

		initializeStats(gamesPlayed, gamesWon, currentStreak,
			bestStreak, winPercentage, distribution);
	}

	fin.close();
}
void updateStats(int& gamesPlayed, int& gamesWon,
	int& currentStreak, int& bestStreak,
	double& winPercentage, int distribution[],
	bool won, int tries)
{
	gamesPlayed++;

	if (won == true)
	{
		gamesWon++;
		currentStreak++;

		if (currentStreak > bestStreak)
		{
			bestStreak = currentStreak;
		}

		distribution[tries - 1]++;
	}
	else
	{
		currentStreak = 0;
	}

	winPercentage = (gamesWon * 100.0) / gamesPlayed;
}
void saveStats(int gamesPlayed, int gamesWon,
	int currentStreak, int bestStreak,
	double winPercentage, int distribution[])
{
	ofstream fout("stats.txt");

	if (!fout.good())
	{
		cout << "Statistics file could not be opened!" << endl;
		return;
	}

	fout << gamesPlayed << endl;
	fout << gamesWon << endl;
	fout << currentStreak << endl;
	fout << bestStreak << endl;
	fout << winPercentage << endl;

	for (int i = 0; i < 6; i++)
	{
		fout << distribution[i] << endl;
	}

	fout.close();
}
void displayStats(int gamesPlayed, int gamesWon,
	int currentStreak, int bestStreak,
	double winPercentage, int distribution[])
{
	cout << endl;
	cout << "======= WORDLE STATISTICS =======" << endl;

	cout << "Games Played: " << gamesPlayed << endl;
	cout << "Games Won: " << gamesWon << endl;
	cout << "Win Percentage: " << winPercentage << "%" << endl;
	cout << "Current Streak: " << currentStreak << endl;
	cout << "Best Streak: " << bestStreak << endl;

	cout << "Guess Distribution:" << endl;

	for (int i = 0; i < 6; i++)
	{
		cout << i + 1 << ": " << distribution[i] << endl;
	}

	cout << "=================================" << endl;
}
void showHistory(string guesses[], string feedback[], int attempts)
{
	if (attempts == 0)
	{
		return;
	}

	cout << "Previous guesses:" << endl;

	for (int i = 0; i < attempts; i++)
	{
		cout << guesses[i] << " " << feedback[i] << endl;
	}
}

int countLetter(string word, char letter)
{
	int total = 0;
	for (int i = 0; i < word.length(); i++)
	{
		if (word[i] == letter)
		{
			total++;
		}
	}
	return total;
}


bool followsHardMode(string guess, string guesses[], string feedbacks[],
	int attempts, string& message)
{
	for (int g = 0; g < attempts; g++)
	{
		string oldGuess = guesses[g];
		string oldFeedback = feedbacks[g];

		for (int i = 0; i < 5; i++)
		{
			if (oldFeedback[i] == 'G' && guess[i] != oldGuess[i])
			{
				message = string("Hard mode: position ") + char('1' + i)
					+ " must be " + oldGuess[i] + ".";
				return false;
			}
		}

		for (int i = 0; i < 5; i++)
		{
			if (oldFeedback[i] == 'G' || oldFeedback[i] == 'Y')
			{
				char letter = oldGuess[i];

				int needed = 0;
				for (int j = 0; j < 5; j++)
				{
					if (oldGuess[j] == letter &&
						(oldFeedback[j] == 'G' || oldFeedback[j] == 'Y'))
					{
						needed++;
					}
				}

				if (countLetter(guess, letter) < needed)
				{
					message = string("Hard mode: guess must contain ")
						+ letter + (needed > 1 ? " (more than once)." : ".");
					return false;
				}
			}
		}
	}
	return true;
}

bool askHardMode()
{
	string choice;
	while (true)
	{
		cout << "Play in hard mode? (y/n): ";
		cin >> choice;

		if (choice == "y" || choice == "Y")
		{
			return true;
		}
		if (choice == "n" || choice == "N")
		{
			return false;
		}
		cout << "Please enter y or n." << endl;
	}
}


bool isConsistent(string candidate, string guess, string feedback)
{
	return getFeedback(guess, candidate) == feedback;
}

int findPossible(string words[], int count, string guesses[],
	string feedbacks[], int attempts, string possible[])
{
	int possibleCount = 0;

	for (int i = 0; i < count; i++)
	{
		bool fits = true;

		for (int g = 0; g < attempts; g++)
		{
			if (!isConsistent(words[i], guesses[g], feedbacks[g]))
			{
				fits = false;
				break;
			}
		}

		if (fits == true)
		{
			possible[possibleCount] = words[i];
			possibleCount++;
		}
	}
	return possibleCount;
}

int feedbackToIndex(string feedback)
{
	int index = 0;
	for (int i = 0; i < 5; i++)
	{
		index = index * 3;
		if (feedback[i] == 'G')
		{
			index = index + 2;
		}
		else if (feedback[i] == 'Y')
		{
			index = index + 1;
		}
	}
	return index;
}

int worstCase(string guess, string possible[], int possibleCount)
{
	int groups[243];
	for (int i = 0; i < 243; i++)
	{
		groups[i] = 0;
	}

	for (int i = 0; i < possibleCount; i++)
	{
		groups[feedbackToIndex(getFeedback(guess, possible[i]))]++;
	}

	int worst = 0;
	for (int i = 0; i < 243; i++)
	{
		if (groups[i] > worst)
		{
			worst = groups[i];
		}
	}
	return worst;
}

bool isInList(string word, string list[], int listCount)
{
	for (int i = 0; i < listCount; i++)
	{
		if (list[i] == word)
		{
			return true;
		}
	}
	return false;
}

string suggestGuess(string words[], int count, string possible[],
	int possibleCount, int& bestWorst)
{
	string best = "";
	bestWorst = 0;

	for (int i = 0; i < count; i++)
	{
		int worst = worstCase(words[i], possible, possibleCount);

		bool better = false;
		if (best == "" || worst < bestWorst)
		{
			better = true;
		}
		else if (worst == bestWorst &&
			isInList(words[i], possible, possibleCount) &&
			!isInList(best, possible, possibleCount))
		{
			better = true;
		}

		if (better == true)
		{
			best = words[i];
			bestWorst = worst;
		}
	}
	return best;
}

void showHint(string words[], int count, string guesses[],
	string feedbacks[], int attempts)
{
	string possible[1000];
	int possibleCount = findPossible(words, count, guesses,
		feedbacks, attempts, possible);

	if (possibleCount == 0)
	{
		cout << "No words in the list fit the feedback so far." << endl;
		return;
	}

	cout << "Possible words (" << possibleCount << "):" << endl;
	for (int i = 0; i < possibleCount; i++)
	{
		cout << possible[i] << " ";
		if ((i + 1) % 10 == 0)
		{
			cout << endl;
		}
	}
	cout << endl;

	int bestWorst;
	string suggestion = suggestGuess(words, count, possible,
		possibleCount, bestWorst);

	cout << "Suggested guess: " << suggestion << endl;
	cout << "Worst case: " << bestWorst << " possible word(s) left."
		<< endl;
}





bool playTurn(string words[], int count, string answer,
	string guesses[], string feedbacks[], int& tries, char keyboard[], bool hardMode)
{
	string guess;

	cout << "Enter guess " << tries + 1 << " of 6: ";
	if (!getline(cin, guess))
{
    return false;
}

	guess = toupper(guess);

	if (guess == "HINT")
	{
		showHint(words, count, guesses, feedbacks, tries);
		return false;
	}

	if (!isValidGuess(guess, words, count))
	{
		cout << "Invalid guess! Enter a valid 5-letter word."
			<< endl;

		return false;
	}
		if (hardMode == true)
	{
		string message;
		if (!followsHardMode(guess, guesses, feedbacks, tries, message))
		{
			cout << message << endl;
			return false;
		}
	}

    string feedback = getFeedback(guess, answer);
	updateKeyboard(keyboard, guess, feedback);

	guesses[tries] = guess;
	feedbacks[tries] = feedback;

	tries++;

	cout << "Feedback: " << feedback << endl;
	displayKeyboard(keyboard);
	if (guess == answer)
	{
		cout << "Congratulations! You won in "
			<< tries << " guesses!" << endl;

		return true;
	}

	return false;
}

void playGame(string words[], int count, string answer, bool hardMode)
{
	string guesses[6];
	string feedbacks[6];
	char keyboard[26];
	initializeKeyboard(keyboard);
	int tries = 0;
	bool won = false;
	int gamesPlayed;
	int gamesWon;
	int currentStreak;
	int bestStreak;
	double winPercentage;
	int distribution[6];
	loadStats(gamesPlayed, gamesWon, currentStreak,
		bestStreak, winPercentage, distribution);
	while (tries < 6 && won == false)
{
    showHistory(guesses, feedbacks, tries);

    won = playTurn(words, count, answer,
        guesses, feedbacks, tries, keyboard, hardMode);

    if (cin.fail())
    {
        cout << "Game ended due to input failure." << endl;
        return;
    }
}

	showHistory(guesses, feedbacks, tries);

	if (won == false)
	{
		cout << "You lost! The answer was: "
			<< answer << endl;
	}
	updateStats(gamesPlayed, gamesWon, currentStreak,
		bestStreak, winPercentage, distribution, won, tries);

	saveStats(gamesPlayed, gamesWon, currentStreak,
		bestStreak, winPercentage, distribution);

	displayStats(gamesPlayed, gamesWon, currentStreak,
		bestStreak, winPercentage, distribution);
}
void displayMenu()
{
    cout << "\n======= WORDLE GAME =======" << endl;
    cout << "1. Play Normal Mode" << endl;
    cout << "2. Play Hard Mode" << endl;
    cout << "3. Test Mode" << endl;
    cout << "4. View Statistics" << endl;
    cout << "5. Quit" << endl;
    cout << "Enter your choice: ";
}
int getMenuChoice()
{
    string choice;

    if (!getline(cin >> ws, choice))
    {
        return 5;
    }

    if (choice == "1" || choice == "2" ||
        choice == "3" || choice == "4" ||
        choice == "5")
    {
        return choice[0] - '0';
    }

    return 0;
}
void showSavedStats()
{
    int gamesPlayed;
    int gamesWon;
    int currentStreak;
    int bestStreak;
    double winPercentage;
    int distribution[6];

    loadStats(gamesPlayed, gamesWon, currentStreak,
        bestStreak, winPercentage, distribution);

    displayStats(gamesPlayed, gamesWon, currentStreak,
        bestStreak, winPercentage, distribution);
}





int main()
{
	static string words[1000];
	int count = 0;

	creatFile();
	loadWords(words, count);

	if (count == 0)
	{
		cout << "No valid words available!" << endl;
		return 0;
	}

	initializeRandom();

	int choice = 0;

	while (choice != 5)
	{
		displayMenu();
		choice = getMenuChoice();

		if (choice == 1)
		{
			string answer = selectAnswer(words, count, false, "");
			playGame(words, count, answer, false);
		}
		else if (choice == 2)
		{
			string answer = selectAnswer(words, count, false, "");
			playGame(words, count, answer, true);
		}
		else if (choice == 3)
		{
			string testAnswer;

			cout << "Enter a fixed answer: ";
			getline(cin, testAnswer);

			testAnswer = toupper(testAnswer);

			if (isValidGuess(testAnswer, words, count))
			{
				string answer = selectAnswer(words, count, true, testAnswer);
				playGame(words, count, answer, false);
			}
			else
			{
				cout << "Invalid test answer!" << endl;
			}
		}
		else if (choice == 4)
		{
			showSavedStats();
		}
		else if (choice == 5)
		{
			cout << "Thank you for playing Wordle!" << endl;
		}
		else
		{
			cout << "Invalid choice! Try again." << endl;
		}
	}

	return 0;
}