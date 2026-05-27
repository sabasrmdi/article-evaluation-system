#include<string>
#include<vector>
#include "Utils.h";
using namespace std;
int Utils::GetWordsInText(string text) {
	int words = 0;

	int lenOfSentence = text.length();
	for (int i = 0; i < lenOfSentence; i++)
	{
		if (text[i] == ' ')
		{
			words++;
		}
	}
	words = words + 1;
	return words;

}
template<typename T>
bool Utils::IsxInArray(vector<T> arr, int x) {
	for (int i = 0; i < arr.size(); i++)
	{
		if (x == arr[i])
		{
			return true;
		}
	}
	return false;
}
int  Utils::GetEditDistance(string first, string second)
{
	int m = first.length();
	int n = second.length();


	vector< vector<int> > T(m + 1, vector<int>(n + 1, 0));
	for (int i = 1; i <= m; i++) {
		T[i][0] = i;
	}

	for (int j = 1; j <= n; j++) {
		T[0][j] = j;
	}

	for (int i = 1; i <= m; i++) {
		for (int j = 1; j <= n; j++) {
			int weight = first[i - 1] == second[j - 1] ? 0 : 1;
			T[i][j] = std::min(std::min(T[i - 1][j] + 1, T[i][j - 1] + 1), T[i - 1][j - 1] + weight);
		}
	}

	return T[m][n];
}
double Utils::Similarity(string first, string second) {
	double max_length = std::max(first.length(), second.length());
	if (max_length > 0) {
		return (max_length - GetEditDistance(first, second)) / max_length;
	}
	return 1.0;

}
//TO DO
bool Utils::SpellChecker(string text) {
	string str = text;
	string chs = ",.!?";
	string space = " ";
	string dot = ".";
	int count = 0;



	for (unsigned int i = 0; i < str.size() - 1; i++)
	{
		if (chs.find(str[i]) != string::npos)
		{
			if (chs.find(str[i + 1]) != string::npos || space.find(str[i + 1]) == string::npos)
			{
				return false;
			}

		}

		else if (space.find(str[i + 1]) != string::npos)
		{
			if (chs.find(str[i + 1]) != string::npos)
			{
				return false;
			}
		}

		if (dot.find(str[i]) != string::npos)
		{
			return false;
		}
	}
	return true;

}
vector<string> Utils::ConvertStringToArrayOfWords(string text) {
	size_t t = text.find("\n");
	while (t != string::npos)
	{

		text.erase(text.begin() + t);
		t = text.find("\n");
	}
	// now all spaces are moved
	vector<string> wordsArr;
	t = text.find(" ");
	while (t != string::npos)
	{
		string x = text.substr(0, t);
		wordsArr.push_back(x);
		text.erase(0, t + 1);
		t = text.find(" ");
	}
	return wordsArr;
}

int Utils::CountXInText(string x, string text) {
	vector<string> wordsArr = ConvertStringToArrayOfWords(text);
	// now er have the array of words;
	int counter = 0;
	for (int i = 0; i < wordsArr.size(); i++)
	{
		if (x == wordsArr[i])
		{
			counter++;
		}
	}
	return counter;
}
