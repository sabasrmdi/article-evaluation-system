#pragma once
#include<vector>
#include<string>
using namespace std;
class UserUtils {
private:

public:
	static void RegisterUser(vector<User*>* list, User* user);
	static void LoginUser(User* loggedInUser, User* user);
	static void SignOutUser(User* loggedInUser);
	static User* FindUserByUsernameAndPassword(vector<User*> users, string username, string password);
	static bool IsPasswordSafe(string password);
	static User* FindUserByUsername(vector<User*> users, string username);

};