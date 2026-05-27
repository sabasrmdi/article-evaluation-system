#include<string>
#include<vector>
using namespace std;
class User {
private:
	int user_id;
	string Username;
	string Password;
public:
	void SetUsername(string _username);
	void SetPassword(string _password);
	void SetUserId(int _user_id);
	int GetUserId();
	string GetUsername();
	string GetPassword();
	friend class Article;
	static int UserCount;
};