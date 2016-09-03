#ifndef ACCOUNT
#define ACCOUNT

#include <QString>
#include <vector>
#include <fstream>
#include <string>
#include <sstream>

using namespace std;

class Account
{
public:

    Account(const string aName);
    Account(const string aName, const int aWin, const int aTie, const int aLose);

    const string &getName();
    const int &getWin();
    const int &getTie();
    const int &getLose();
    double getRate();
    int getAll();
    const unsigned &getAccountNum();

    ~Account();

    void iWin();
    void iTie();
    void iLose();

private:

    string Name;
    int NWin;
    int NTie;
    int NLose;

    static unsigned AccountNum;
    static vector<string> nAccount;

};

void saveIn(ostream &out, vector<Account> AV);
void Load(istream &is, vector<Account> &AV);

#endif // ACCOUNT
