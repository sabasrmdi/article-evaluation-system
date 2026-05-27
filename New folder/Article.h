#include<string>
#include<vector>
using namespace std;
class Article {

	int ArticleId;
	string ArticleTitle;
	User Author;
	User Author2;
	string Content;
	int ArticleCode;
	bool IsAccepted;
	bool IsTeam;

public:
	void SetIsTeam(bool _isTeam);
	bool GetIsTeam();
	void SetIsAccepted(bool _isAccepted);
	bool GetAccepted();
	void SetTitle(string _title);
	void SetArticleId(int _articleId);
	void SetContent(string _content);
	void SetArticleCode(int _articleCode);
	int GetArticleCode();
	string GetArticleContent();
	string GetArticleTitle();
	User GetAuthor();
	User GetAuthor2();
	void SetAuthor2(User _author);
	void SetAuthor(User _author);
	bool IsArticleValid();
	friend class User;
	static int ArticleCount;
};