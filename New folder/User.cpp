#include<string>
#include<vector>
#include "User.h";
using namespace std;
void User::SetUsername(string _username) { Username = _username; }
void User::SetPassword(string _password) { Password = _password; }
void User::SetUserId(int _user_id) { user_id = _user_id; }
int User::GetUserId() { return user_id; }
string User::GetUsername() { return Username; }
string User::GetPassword() { return Password; }
