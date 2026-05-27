#include<string>
#include<vector>
#include "User.h";
#include "Article.h";
#include "ArticleUtils.h";
#include "Utils.h";
using namespace std;
void ArticleUtils::RegisterArticle(vector<Article*>* articles, Article* article) {
	articles->push_back(article);
}
Article ArticleUtils::GetArticleByArticleCode(vector<Article*> articles, int articleCode) {
	for (int i = 0; i < articles.size(); i++)
	{
		Article* article = articles.at(i);
		if (article->GetArticleCode() == articleCode)
		{
			return *article;
		}
	}
}
bool ArticleUtils::ValidateArticle(vector<Article*> articles, Article* article) {
	//article content validation first
	bool flagArticleContent = true;
	// notice that when there is only one article , similarity means stupid .
	if (Article::ArticleCount == 1)
	{
		//simply do nothing
		//return true;

	}
	else {
		for (int i = 0; i < articles.size(); i++) {
			if (articles.at(i) != article) {
				double similaityPercentage = Utils::Similarity(article->GetArticleContent(), articles.at(i)->GetArticleContent());
				if (similaityPercentage > 0.5)
					flagArticleContent = false;
				//return false;

			}
		}
	}
	if (Utils::GetWordsInText(article->GetArticleContent()) > 5000 || Utils::GetWordsInText(article->GetArticleContent()) < 100)
		flagArticleContent = false;
	//return false;

	// according to the project assignment  , the template should be at least 3 paragraphs
	bool flagParagraphCountCondition = true;
	string content = article->GetArticleContent();
	int counter = 0;
	size_t index_of_new_line = content.find("\n");
	while (index_of_new_line != string::npos)
	{
		counter++;
		content.erase(content.begin() + index_of_new_line);
		index_of_new_line = content.find("\n");
	}
	if (counter < 3)
	{
		flagParagraphCountCondition = false;
	}
	// TITLE VALIDATION
	bool flagArticleTitle = true;
	if (Utils::GetWordsInText(article->GetArticleTitle()) > 12)
	{
		flagArticleTitle = false;
	}
	// spell checking . just calling the function here : 
	//bool flagSpellChecker = SpellChecker(article->GetArticleContent());



	//validating that there is no words which has repeated more than 50 times
	content = article->GetArticleContent();
	bool flagCountWordUnder50 = true;
	vector<string>wordsArr = Utils::ConvertStringToArrayOfWords(content);
	for (int i = 0; i < wordsArr.size(); i++)
	{
		string x = wordsArr[i];
		int countX = Utils::CountXInText(x, content);
		if (countX > 50)
		{
			flagCountWordUnder50 = false;
			break;
		}
	}
	bool flagSpellChecker = Utils::SpellChecker(article->GetArticleContent());
	//total validation : 
	if (flagArticleContent && flagArticleTitle && flagParagraphCountCondition && flagCountWordUnder50 && flagSpellChecker)
	{
		return true;
	}
	else {
		return false;
	}
}
