#include<iostream>
#include<string>
#include<vector>
#include<algorithm>
#include "User.h";
#include "Article.h";
#include "UserUtils.h";
#include "ArticleUtils.h";
#include "Utils.h";

using namespace std;

vector<User*> Users;
int User::UserCount = 0;
vector <Article*> Articles;
int Article::ArticleCount = 0;
User LoggedInUser;

bool RegisterUser() {
	cout << "USER REGISTER PAGE" << endl;
	User* tempUser = new User();
	cout << "Username: ";
	string name;
	cin >> name;
	cout << "Password: ";
	string pass;
	cin >> pass;
	if (UserUtils::IsPasswordSafe(pass) == false) {
		cout << "[X] Can not register ! Your password is weak" << endl;
		return false;
	}
	else {
		tempUser->SetUsername(name);
		tempUser->SetPassword(pass);
		tempUser->SetUserId(User::UserCount);
		UserUtils::RegisterUser(&Users, tempUser);
		User::UserCount++;
		cout << "Register Done!" << endl;
		return true;
	}
}

bool LoginUser() {
	cout << "USER LOGIN PAGE" << endl;
	string username, password;
	cout << "Username : ";
	cin >> username;
	cout << "Password : ";
	cin >> password;
	User* usr = UserUtils::FindUserByUsernameAndPassword(Users, username, password);
	if (usr)
	{
		UserUtils::LoginUser(&LoggedInUser, usr);
		cout << "The user with id : " << LoggedInUser.GetUserId() << " and username : " << LoggedInUser.GetUsername() << " is logged in now !" << endl;
		return true;
	}
	else {
		cout << "Login failed" << endl;
		return false;
	}

}

bool RegisterArticle() {
	cout << "ARTICLE REGISTER PAGE" << endl;
	Article* tempArticle = new Article();
	cout << "Title: ";
	string title;
	string t;
	getline(cin, title);
	getline(cin, title);
	tempArticle->SetTitle(title);
	cout << "Article Code: ";
	int code;
	cin >> code;

	cout << "Article content : ";
	string content, line;
	while (getline(cin, line)) {
		content += line + '\n';
		if (line == ";;;")
		{
			content.erase(content.end() - 5, content.end());
			break;
		}
	}



	tempArticle->SetContent(content);
	tempArticle->SetArticleCode(code);
	tempArticle->SetAuthor(LoggedInUser);
	Article::ArticleCount++;
	tempArticle->SetArticleId(Article::ArticleCount);

	bool result = false;
	if (ArticleUtils::ValidateArticle(Articles, tempArticle)) // check wether this temp article is valid or not . if it is valid , we add this article to the list otherwise we don't add this article to ther article's list
	{
		tempArticle->SetIsAccepted(true);
		cout << "Article registered successfully :)" << endl;
		result = true;
	}
	else {
		tempArticle->SetIsAccepted(false);
		cout << "[X] Article rejected !" << endl;
		cout << "Article Code : " << tempArticle->GetArticleCode() << endl;
		result = false;
	}
	int choice;
	cout << "does your article have a co-worker ? type 1 for yes 2 for no : " << endl;
	cin >> choice;
	if (choice == 1)
	{
		cout << "Type the username of your friend : " << endl;
		string uname;
		cin >> uname;
		User* usr = UserUtils::FindUserByUsername(Users, uname);
		if (usr == NULL)
		{
			cout << "not found";
			tempArticle->SetIsTeam(false);
		}
		else {
			tempArticle->SetAuthor2(*usr);
			tempArticle->SetIsTeam(true);
		}
	}

	else {
		// do nothing
		tempArticle->SetIsTeam(false);
	}
	ArticleUtils::RegisterArticle(&Articles, tempArticle);

	cout << "Article Code : " << tempArticle->GetArticleCode() << endl;
	return result;
}


void ShowAllArticles() {
	if (Articles.size() <= 0)
		cout << "\nNo Articles Were Found\n" << endl;
	else {
		for (int i = 0; i < Articles.size(); i++)
		{
			string authors_text;
			if (Articles[i]->GetIsTeam())
			{
				authors_text = Articles[i]->GetAuthor().GetUsername() + " , " + Articles[i]->GetAuthor2().GetUsername();
			}
			else {
				authors_text = Articles[i]->GetAuthor().GetUsername();
			}
			if (Articles[i]->GetAccepted())
			{
				cout << "[*]" << Articles[i]->GetArticleTitle() << "  By:  " << authors_text << "  " << "Accepted" << endl;

			}
			else {
				cout << "[*]" << Articles[i]->GetArticleTitle() << "  By:  " << authors_text << "  " << "Rejected" << endl;

			}

		}
	}
}
void ShowArticleByArticleCode() {
	cout << "Enter the article code : ";
	int articleCode;
	cin >> articleCode;
	Article article = ArticleUtils::GetArticleByArticleCode(Articles, articleCode);
	cout << "[*] found the article with article code : " << articleCode << endl;
	cout << "Article Title : " << article.GetArticleTitle();
	cout << "Article Author : " << article.GetAuthor().GetUsername();
	if (article.GetAccepted())
	{
		cout << "Article Acception status : Accepted " << endl;
	}
	else {
		cout << "Article Acception status : Rejected" << endl;
	}
}

int main() {
firstpage:
	cout << "WELCOME TO ARTICLE EVAL SYSTEM" << endl;
	cout << "1. Sign Up\t2. Login" << endl;
	int command;
	cin >> command;
	switch (command) {
	case 1: {
		bool fl = RegisterUser();
		if (fl)
		{
			goto login;

		}
		else {
			goto firstpage;
		}
	}
	case 2: {
	login:
		bool flag = LoginUser();
		if (flag)
		{
			goto panel;

		}
		else {
			goto firstpage;
		}

	}
	default:
		cout << "Error: Unknown command!!";
		goto firstpage;

	}
panel:
	cout << " Welcome " << LoggedInUser.GetUsername() << " :)" << endl;
panel2:
	cout << "User Panel" << endl;
	cout << "1. Register Article\t2. See List of Articles\t3. Sign Out \t 4. Get article by code" << endl;
	int cmd;
	cin >> cmd;
	switch (cmd) {
	case 1: {

		bool flag = RegisterArticle();
		// no mater whether the article is accpeted or not , we will go to panel2
		goto panel2;

	}
	case 2:
		ShowAllArticles();
		goto panel2;
	case 3: {
		LoggedInUser.SetPassword("");
		LoggedInUser.SetUserId(-1);
		LoggedInUser.SetUsername("");
		goto firstpage;
	}
	case 4: {
		ShowArticleByArticleCode();
		goto panel2;
	}

	default:
		goto panel;
	}

}