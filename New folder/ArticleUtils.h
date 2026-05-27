#include<string>
#include<vector>
using namespace std;
class ArticleUtils {
public:
	static void RegisterArticle(vector<Article*>* articles, Article* article);
	static bool ValidateArticle(vector<Article*> articles, Article* article);
	static Article GetArticleByArticleCode(vector<Article*> articles, int articleCode);

private:

};