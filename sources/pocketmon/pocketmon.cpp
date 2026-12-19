#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include "pocketmon.h"
using namespace std;

const string NAMES[151] = {
    "이상해씨","이상해풀","이상해꽃","파이리","리자드","리자몽","꼬부기","어니부기","거북왕","캐터피",
    "단데기","버터플","뿔충이","딱충이","독침붕","구구","피죤","피죤투","꼬렛","레트라",
    "깨비참","깨비드릴조","아보","아보크","피카츄","라이츄","모래두지","고지","니드런암컷","니드리나",
    "니드퀸","니드런수컷","니드리노","니드킹","삐삐","픽시","식스테일","나인테일","푸린","푸크린",
    "주뱃","골뱃","뚜벅쵸","냄새꼬","라플레시아","파라스","파라섹트","콘팡","도나리","디그다",
    "닥트리오","나옹","페르시온","고라파덕","골덕","망키","성원숭","가디","윈디","발챙이",
    "슈륙챙이","강챙이","캐이시","윤겔라","후딘","알통몬","근육몬","괴력몬","모다피","우츠동",
    "우츠보트","왕눈해","독파리","꼬마돌","데구리","딱구리","포니타","날쌩마","야돈","야도란",
    "코일","레어코일","파오리","두두","두트리오","쥬쥬","쥬레곤","질퍽이","질뻐기","셀러",
    "파르셀","고오스","고우스트","팬텀","롱스톤","슬리프","슬리퍼","크랩","킹크랩","찌리리공",
    "붐볼","아라리","나시","탕구리","텅구리","시라소몬","홍수몬","내루미","또가스","또도가스",
    "뿔카노","코뿌리","럭키","덩쿠리","캥카","쏘드라","시드라","콘치","왕콘치","별가사리",
    "아쿠스타","마임맨","스라크","루주라","에레브","마그마","쁘사이저","켄타로스","잉어킹","갸라도스",
    "라프라스","메타몽","이브이","샤미드","쥬피썬더","부스터","폴리곤","암나이트","암스타","투구",
    "투구푸스","프테라","잠만보","프리져","썬더","파이어","미뇽","신뇽","망나뇽","뮤츠",
    "뮤"
};

// NAMES와  TYPES 같은 인덱싱 해서 포켓몬 별 타입 지정
const Type TYPES[151] = {
    GRASS,GRASS,GRASS,FIRE,FIRE,FIRE,WATER,WATER,WATER,BUG,
    BUG,BUG,BUG,BUG,BUG,NORMAL,NORMAL,NORMAL,NORMAL,NORMAL,
    NORMAL,NORMAL,POISON,POISON,ELECTRIC,ELECTRIC,GROUND,GROUND,POISON,POISON,
    POISON,POISON,POISON,POISON,NORMAL,NORMAL,FIRE,FIRE,NORMAL,NORMAL,
    POISON,POISON,GRASS,GRASS,GRASS,BUG,BUG,BUG,BUG,GROUND,
    GROUND,NORMAL,NORMAL,WATER,WATER,FIGHTING,FIGHTING,FIRE,FIRE,WATER,
    WATER,WATER,PSYCHIC,PSYCHIC,PSYCHIC,FIGHTING,FIGHTING,FIGHTING,GRASS,GRASS,
    GRASS,WATER,WATER,ROCK,ROCK,ROCK,FIRE,FIRE,WATER,WATER,
    ELECTRIC,ELECTRIC,NORMAL,NORMAL,NORMAL,WATER,WATER,POISON,POISON,WATER,
    WATER,GHOST,GHOST,GHOST,ROCK,PSYCHIC,PSYCHIC,WATER,WATER,ELECTRIC,
    ELECTRIC,GRASS,GRASS,GROUND,GROUND,FIGHTING,FIGHTING,NORMAL,POISON,POISON,
    GROUND,GROUND,NORMAL,GRASS,NORMAL,WATER,WATER,WATER,WATER,WATER,
    WATER,PSYCHIC,BUG,ICE,ELECTRIC,FIRE,BUG,NORMAL,WATER,WATER,
    WATER,NORMAL,NORMAL,WATER,ELECTRIC,FIRE,NORMAL,ROCK,ROCK,ROCK,
    ROCK,ROCK,NORMAL,ICE,ELECTRIC,FIRE,DRAGON,DRAGON,DRAGON,PSYCHIC,
    PSYCHIC
};

// 슬롯별 습득 레벨: 1, 2번째는 처음부터, 3번째는 15레벨, 4번째는 30레벨
const int LEARN_LV[4] = {1, 1, 15, 30};

//타입별 포켓몬 스킬 (4개: 기존 2개 + 새로 배우는 2개)
const Skill TYPE_SKILLS[][4] = {
    {{"몸통박치기", 10}, {"할퀴기", 12},   {"필살앞니", 35},     {"파괴광선", 50}},     //노멀
    {{"불꽃세례", 15},   {"화염방사", 25}, {"불대문자", 35},     {"오버히트", 50}},     //불
    {{"물대포", 15},     {"파도타기", 25}, {"거품광선", 35},     {"하이드로펌프", 50}}, //물
    {{"덩굴채찍", 15},   {"솔라빔", 25},   {"잎날가르기", 35},   {"리프스톰", 50}},     //풀
    {{"전기쇼크", 15},   {"10만볼트", 25}, {"스파크", 35},       {"번개", 50}},         //전기
    {{"얼음뭉치", 15},   {"냉동빔", 25},   {"오로라빔", 35},     {"눈보라", 50}},       //얼음
    {{"태권당수", 15},   {"지옥의바퀴", 25}, {"크로스촙", 35},   {"인파이트", 50}},     //격투
    {{"독침", 15},       {"오물폭탄", 25}, {"산성", 35},         {"더스트슈트", 50}},   //독
    {{"진흙뿌리기", 15}, {"지진", 25},     {"뼈다귀부메랑", 35}, {"대지의힘", 50}},     //땅
    {{"염동력", 15},     {"사이코키네시스", 25}, {"사이코커터", 35}, {"미래예지", 50}}, //에스퍼
    {{"벌레먹음", 15},   {"시저크로스", 25}, {"더블니들", 35},   {"메가혼", 50}},       //벌레
    {{"돌떨구기", 15},   {"스톤샤워", 25}, {"락블레스트", 35},   {"스톤에지", 50}},     //바위
    {{"핥기", 15},       {"섀도볼", 25},   {"섀도클로", 35},     {"고스트다이브", 50}}, //고스트
    {{"용의분노", 15},   {"역린", 25},     {"드래곤클로", 35},   {"용성군", 50}},       //드래곤
};

// 현재 레벨에서 배운 스킬로 목록을 다시 만든다 (생성, 레벨업, 레벨 지정 때 호출)
void Pocketmon::updateSkills() {
    skills.clear();
    for (int i = 0; i < 4; i++)
        if (LEARN_LV[i] <= level) skills.push_back(TYPE_SKILLS[type][i]);
}

// 상성 배열: {공격, 방어} = 효과가 굉장. 반대 방향이면 효과가 별로(0.5)
const struct { Type atk, def; } STRONG[] = {
    {FIRE,GRASS},{FIRE,BUG},{FIRE,ICE},
    {WATER,FIRE},{WATER,GROUND},{WATER,ROCK},
    {GRASS,WATER},{GRASS,GROUND},{GRASS,ROCK},
    {ELECTRIC,WATER},
    {ICE,GRASS},{ICE,GROUND},{ICE,DRAGON},
    {FIGHTING,NORMAL},{FIGHTING,ICE},{FIGHTING,ROCK},
    {GROUND,FIRE},{GROUND,ELECTRIC},{GROUND,POISON},{GROUND,ROCK},
    {PSYCHIC,FIGHTING},{PSYCHIC,POISON},
    {BUG,GRASS},{BUG,PSYCHIC},
    {ROCK,FIRE},{ROCK,ICE},{ROCK,BUG},
    {GHOST,GHOST},{GHOST,PSYCHIC},
    {DRAGON,DRAGON},
};

float Pocketmon::effect(const Pocketmon& t) const {
    for (auto& s : STRONG) {
        if (s.atk == type && s.def == t.type) return 2;
        if (s.atk == t.type && s.def == type) return 0.5;
    }
    return 1;
}

// 1. 기본 생성자: 랜덤 id를 뽑아서 아래 생성자를 호출
Pocketmon::Pocketmon() : Pocketmon(rand() % 151 + 1) {
}

// 2. id를 받는 생성자: 실제 초기화 로직을 한 곳에서만 관리
Pocketmon::Pocketmon(int id) {
    this->id = id;          // <-- 멤버 변수 id에 저장 (필수!)
    level = 1; // maxHp 계산 전에 초기화
    maxHp = 100 + level * 10;
    crrHp = maxHp;
    name = NAMES[id - 1];   // 배열은 0부터라서 -1
    type = TYPES[id - 1]; // 이 포켓몬의 타입
    updateSkills();       // 레벨 1에서 배운 스킬만
    exp = 0;
    ifstream fin("../pocketmonImages/" + to_string(id) + "_" + name + ".txt");
    string line;
    while (getline(fin, line)) {
        art += line + "\n";
    }

}



void Pocketmon::printPocketInfo() {
    cout << name << " [" << typeName() << "]" << endl;
    printHpBar();
    cout << art;
}

// 가방 목록용 한 줄 요약: 이름 [타입] Lv.N HP 현재/최대
ostream& operator<<(ostream& os, Pocketmon& p) {
    os << p.name << " [" << p.typeName() << "] Lv." << p.level << " HP " << p.crrHp << "/" << p.maxHp;
    return os;
}

void Pocketmon::printHpBar() {
    int width = 20;
    if (crrHp < 0) crrHp = 0;
    int filled = crrHp * width / maxHp;

    // 50% 초과 초록, 20~50% 노랑, 20% 미만 빨강
    int pct = crrHp * 100 / maxHp;
    string color;
    if (pct > 50)
        color = "\033[32m";
    else if (pct >= 20)
        color = "\033[33m";
    else
        color = "\033[31m";

    cout << "HP [" << color;


    for (int i = 0; i < width; i++)
        cout << (i < filled ? "█" : "░");
        
    cout << "\033[0m] " << crrHp << "/" << maxHp << endl;
}


// 경험치 바: 다음 레벨까지 필요한 경험치(level * 10) 대비 현재 exp
void Pocketmon::printExpBar() {
    if (level >= MAX_LEVEL) {
        cout << "EXP[MAX]" << endl;
        return;
    }
    int width = 20;
    int need = level * 10;
    int filled = exp * width / need;

    cout << "EXP[\033[34m";
    for (int i = 0; i < width; i++)
        cout << (i < filled ? "█" : "░");
    cout << "\033[0m] " << exp << "/" << need << endl;
}

void Pocketmon::printSkills() {
    for(int i = 0; i < skills.size(); i++) {
        cout << i + 1 << ". " << skills[i].name << endl;
    }
}

vector<Skill> Pocketmon::getSkills() {
    return skills;
}

int Pocketmon::getHp() {
    return crrHp;
}

// 출력은 배틀 화면(drawBattle)이 담당, 여기선 HP만 깎는다
void Pocketmon::takeDamage(int amount) {
    crrHp -= amount;
    if (crrHp < 0) crrHp = 0;
}

string Pocketmon::typeName() {
    const string T[] = {"노멀","불","물","풀","전기","얼음","격투","독","땅","에스퍼","벌레","바위","고스트","드래곤"};
    return T[type];
}

string Pocketmon::getName() {
    return name;
};

//Hp가 적을 수록 잘잡힘
bool Pocketmon::tryCatch() {
    int chance = (maxHp - crrHp) * 100 / maxHp + 10;
    // return rand() % 100 < chance; 
    return true; //테스트용

}

//경험치를 얻고 레벨업 했는지 t/f 반환 (한 번에 여러 레벨 가능, 최대 MAX_LEVEL)
bool Pocketmon::gainExp(int amount) {
    int before = level;
    exp += amount;
    while (level < MAX_LEVEL && exp >= level * 10) {
        exp -= level * 10; // 레밸 업 후 남은 경험치
        level++;
        maxHp += 10; // 최대체력 추가
        crrHp = maxHp;
    }
    updateSkills(); // 레벨이 올랐으면 새 스킬 반영
    if (level == MAX_LEVEL) exp = 0; // 만렙이면 경험치 안 쌓임
    return level > before;
}

int Pocketmon::getLevel() {
    return level;
}

void Pocketmon::setLevel(int amount) {
    // 1 ~ MAX_LEVEL 범위로 제한
    if (amount < 1) {
        level = 1;
    } else if (amount > MAX_LEVEL) {
        level = MAX_LEVEL;
    } else {
        level = amount;
    }
    maxHp = 100 + level * 10; // 레벨에 맞춰 체력 재계산
    crrHp = maxHp;
    updateSkills(); // 야생 포켓몬도 레벨에 맞는 스킬을 가짐
}
