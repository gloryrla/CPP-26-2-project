#include "user.h"


void User::addPocketmon(const Pocketmon& pocketmon) 
{
    pocketmons.push_back(pocketmon);
}

vector<Pocketmon>& User::getPocketmons() 
{
    return pocketmons;
}


void User::printPocketmon()
{
    for (size_t i = 0; i < pocketmons.size(); i++){
        cout << i + 1 << ". ";
        pocketmons[i].printPocketInfo();
    }
}

void User::releasePocketmon(int idx)
{
    pocketmons.erase(pocketmons.begin() + idx);
}



