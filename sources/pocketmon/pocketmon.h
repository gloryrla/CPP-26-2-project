#pragma once
#include <iostream>
#include <string>
#include <vector>
using namespace std;

enum Type { NORMAL, FIRE, WATER, GRASS, ELECTRIC, ICE, FIGHTING, POISON, GROUND, PSYCHIC, BUG, ROCK, GHOST, DRAGON };
struct Skill { string name; int power; };
const int MAX_LEVEL = 50;

class Pocketmon {
private:
    int id;
    Type type;
    int maxHp;
    int crrHp;
    int level;
    int exp;
    string name;
    string art;
    vector<Skill> skills;
    void updateSkills();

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
    float effect(const Pocketmon& target) const; // 타입 상성 배율 (2 / 1 / 0.5)
    int calcDamage(Skill skill, const Pocketmon& target) { return (skill.power + level) * effect(target); } // 공격자 레벨 비례 x 상성
    void takeDamage(int amount);
    string getName();
    string typeName();
    bool tryCatch();
    bool gainExp(int amount);
    int getLevel();
    void setLevel(int amount);
    friend ostream& operator<<(ostream& os, Pocketmon& p); // 한 줄 요약 출력
};
