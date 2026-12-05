#pragma once
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Skill { string name; int power; };
const int MAX_LEVEL = 50;

class Pocketmon {
private:
    int id;
    int maxHp;
    int crrHp;
    int level;
    int exp;
    string name;
    string art;
    vector<Skill> skills;

public:
    void printHpBar();
    void printExpBar();
    int getExp() { return exp; }
    void heal() { crrHp = maxHp; }
    // hide면 그림 대신 같은 줄 수만큼 빈 줄 (화면 배치가 안 흔들리게)
    void printArt(bool hide = false) {
        if (!hide) { cout << art; return; }
        for (char c : art) if (c == '\n') cout << c;
    }
    Pocketmon();
    Pocketmon(int id);
    void printPocketInfo();
    void printSkills();
    vector<Skill> getSkills();
    int getHp();
    int calcDamage(Skill skill) { return skill.power + level; } // 공격자 레벨 비례
    void takeDamage(int amount);
    string getName();
    bool tryCatch();
    bool gainExp(int amount);
    int getLevel();
    void setLevel(int amount);
};
