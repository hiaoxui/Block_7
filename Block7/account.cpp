#include "account.h"

unsigned Account::AccountNum = 0;
vector<string> Account::nAccount;

Account::Account(const string aName)
{
    Name = aName;
    NWin = 0;
    NTie = 0;
    NLose = 0;
    AccountNum += 1;
    nAccount.push_back(aName);
}

Account::Account(const string aName, const int aWin, const int aTie, const int aLose)
{
    Name = aName;
    NWin = aWin;
    NTie = aTie;
    NLose = aLose;
    AccountNum += 1;
    nAccount.push_back(aName);
}

void Account::iWin()
{
    ++ NWin;
}

void Account::iTie()
{
    ++ NTie;
}

void Account::iLose()
{
    ++ NLose;
}

Account::~Account()
{
    AccountNum -= 1;
}

const string &Account::getName()
{
    return Name;
}

const int &Account::getWin()
{
    return NWin;
}

const int &Account::getTie()
{
    return NTie;
}

const int &Account::getLose()
{
    return NLose;
}

int Account::getAll()
{
    return (NWin + NTie + NLose);
}

double Account::getRate()
{
    if(getAll() != 0)
        return ((double)NWin / getAll());
    else
        return 0;
}

const unsigned &Account::getAccountNum()
{
    return AccountNum;
}

void saveIn(ostream &out, vector<Account> AV)
{
    for(auto iter = AV.begin(); iter != AV.end(); ++ iter)
    {
        out  << iter->getName() << " "
             << iter->getWin() <<  " "
             << iter->getTie() << " "
             << iter->getLose() << " ";
    }
}

void Load(istream &is, vector<Account> &AV)
{
    int aWin(0), aTie(0), aLose(0);
    string aName;
    is >> aName;
    while(is)
    {
        is >> aWin >> aTie >> aLose;
        if (aName[0] != '\0')
            AV.push_back(Account(aName, aWin, aTie, aLose));
        is >> aName;
    }
}
