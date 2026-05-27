#include<string>
#include<vector>
#include "User.h";
#include "UserUtils.h";
using namespace std;

void UserUtils::RegisterUser(vector<User*>* list, User* user) {
	list->push_back(user);
}
void UserUtils::LoginUser(User* loggedInUser, User* user) {
	loggedInUser->SetUsername(user->GetUsername());
	loggedInUser->SetPassword(user->GetPassword());
	loggedInUser->SetUserId(user->GetUserId());
}
void UserUtils::SignOutUser(User* loggedInUser) {
	loggedInUser->SetUserId(-1);
	loggedInUser->SetUsername("");
	loggedInUser->SetPassword("");
}
User* UserUtils::FindUserByUsername(vector<User*> users, string username) {
	for (int i = 0; i < users.size(); i++)
	{
		if (users.at(i)->GetUsername() == username)
		{
			return users.at(i);
		}
	}
	return NULL;
}
User* UserUtils::FindUserByUsernameAndPassword(vector<User*> users, string username, string password) {
	for (int i = 0; i < users.size(); i++)
	{
		if (users.at(i)->GetUsername() == username && users.at(i)->GetPassword() == password)
		{
			return users[i];
		}
	}
	return NULL;
}
bool UserUtils::IsPasswordSafe(string password) {
	int l_case = 0, u_case = 0, digit = 0, special = 0;
	int l = password.length(), i;

	for (i = 0; i < l; i++)
	{
		if (islower(password[i]))
			l_case = 1;
		if (isupper(password[i]))
			u_case = 1;
		if (isdigit(password[i]))
			digit = 1;
		if (!isalpha(password[i]) && !isdigit(password[i]))
			special = 1;
	}

	//if (l_case && u_case && digit && special && l >= 8)
	//	cout << "Strong password." << endl;
	//else if ((l_case + u_case + digit + special >= 3) && l >= 6)
	//	cout << "Moderate password" << endl;
	//else
	//	cout << "Weak password" << endl;
	if (l_case && u_case && digit && special && l >= 8)
	{
		return true;
	}
	else {
		return false;
	}
}