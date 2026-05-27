#include<string>
#include<vector>
#include "User.h";
#include "Article.h";
using namespace std;
void Article::SetTitle(string _title) { ArticleTitle = _title; };
void Article::SetArticleId(int _articleId) { ArticleId = _articleId; }
void Article::SetContent(string _content) { Content = _content; }
void Article::SetArticleCode(int _articleCode) { ArticleCode = _articleCode; }
string Article::GetArticleContent() { return Content; }
string Article::GetArticleTitle() { return ArticleTitle; }
User Article::GetAuthor() { return Author; }
void Article::SetAuthor(User _author) { Author = _author; }
bool Article::IsArticleValid() {

	return true;
}
void Article::SetIsAccepted(bool _isAccepted) { IsAccepted = _isAccepted; }
bool Article::GetAccepted() { return IsAccepted; }
int Article::GetArticleCode() { return ArticleCode; }
void Article::SetAuthor2(User _author) { Author2 = _author; }
void Article::SetIsTeam(bool _isTeam) { IsTeam = _isTeam; }
bool Article::GetIsTeam() { return IsTeam; }
User Article::GetAuthor2() { return Author2; }
