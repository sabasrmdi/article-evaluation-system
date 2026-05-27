#include<string>
#include<vector>
using namespace std;
class Utils {
public:
	static int GetWordsInText(string text);
	template<typename T>
	static bool IsxInArray(vector<T> arr, int x);
	static int GetEditDistance(std::string first, std::string second);
	static double Similarity(string first, string second);
	static bool SpellChecker(string text);
	static vector<string> ConvertStringToArrayOfWords(string text);
	static int CountXInText(string x, string text);
};