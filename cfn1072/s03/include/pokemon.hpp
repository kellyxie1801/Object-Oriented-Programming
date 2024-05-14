#pragma once
#include "stats.hpp"
#include "attack.hpp"
#include <vector>
#include <iostream>
using std::vector;
using std::istream;
using std::ostream;

class Attack;
class Pokemon 
{
    string name;
    int level;

    friend Attack;
protected:
    vector<Attack*> moves;
    vector<int> strategy;
private:
    int currentMove;

public:
    bool asleep;
    Stat hp;
    Stat atk;
    Stat def;
    

public:
    Pokemon(const string& name, int level);

    bool isKO() const;
    void rest();
    void levelUp();
    
    string toString() const;

    bool attack(Pokemon& other);
    bool fightWith(Pokemon& other);

    void readStrategy(istream& input);
    virtual void setup() = 0;
};

ostream& operator<<(ostream& out, const Pokemon& pok);

class Ronflex : public Pokemon
{
    public:
    Ronflex(int level);
    void setup();
};

class Dracofeu : public Pokemon
{
    public:
    Dracofeu(int level);
    void setup();
};

class Florizarre : public Pokemon
{
    public:
    Florizarre(int level);  
    void setup();
};