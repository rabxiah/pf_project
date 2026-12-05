#include<iostream>
#include<fstream>
#include<string>
#include<ctime>
#include<cctype>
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

	cout << "Random answers (3 games):" << endl;
	for (int i = 0; i < 3; i++)
	{
		cout << "  " << selectAnswer(words, count, false, "") << endl;
	}

	cout << "Test mode answer: "
		<< selectAnswer(words, count, true, "stone") << endl;

	cout << "Feedback demo (guess, answer -> feedback):" << endl;
	string g[] = { "SWEET", "HELLO", "APPLE", "STONE", "TRAIN" };
	string a[] = { "STONE", "APPLE", "HELLO", "STONE", "CHAIR" };
	for (int i = 0; i < 5; i++)
	{
		cout << "  " << g[i] << ", " << a[i] << " -> "
			<< getFeedback(g[i], a[i]) << endl;
	}

	cout << "Feedback for APPLE vs " << answer << ": "
		<< getFeedback("apple", answer) << endl;


		

	return 0;	


}

