#include <string>
#include <vector>
#include "pocketmon.h"
using namespace std;


class User {
private:
    string name;
    vector<Pocketmon> pocketmons;
    int balls = 10;
    int championLevel = 20; // 챔피언 포켓몬 레벨 (난이도로 정함)

public:
    void addPocketmon(const Pocketmon& pocketmon);
    vector<Pocketmon>& getPocketmons();
    void printPocketmon();
    void releasePocketmon(int idx);
    int getBalls() { return balls; }
    bool useBall() { if (balls <= 0) return false; balls--; return true; }
    void addBall() { balls++; }
    int getChampionLevel() { return championLevel; }
    void setChampionLevel(int lv) { championLevel = lv; }

};



