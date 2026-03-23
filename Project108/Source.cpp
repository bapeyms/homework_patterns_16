#include <iostream>
#include <string>
using namespace std;

class IDatabase
{
public:
	virtual void query() = 0;
	virtual ~IDatabase() {}
};
class RealDatabase : public IDatabase
{
public:
	RealDatabase() {}
	void query() override
	{
		cout << "[DB] Connecting to database" << endl;
	}
};
class ProxyDatabase : public IDatabase
{
	RealDatabase* database;
	string password;
public:
	ProxyDatabase()
	{
		database = nullptr;
		password = "helloworld";
	}
	~ProxyDatabase()
	{
		delete database;
	}
	void query() override
	{
		string proxyPassword;
		bool access = true;
		for (int i = 0; i < 3; i++)
		{
			cout << "Please, enter your password: ";
			cin >> proxyPassword;
			if (proxyPassword != password)
			{
				cout << "Try #" << i + 1 << ": password is invalid" << endl;
				cout << "[Proxy] Access denied! Incorrect password" << endl << endl;
				access = false;
			}
			else if (proxyPassword == password)
			{
				cout << "Try #" << i + 1 << ": password is valid" << endl;
				cout << "[Proxy] Correct password. Creating database object..." << endl;
				access = true;
				if (!database)
				{
					database = new RealDatabase();
				}
				database->query();
				break;
			}
			if (!access)
			{
				cout << "[Proxy] Three incorrect tries! Access denied forever!" << endl;
			}
		}
	}
};

int main()
{
	IDatabase* db = new ProxyDatabase();
	db->query();
	delete db;
	return 0;
}