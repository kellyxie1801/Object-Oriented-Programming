#pragma once
#include "stats.hpp"
#include "attack.hpp"
#include <vector>
#include <string>
#include <iostream>
using std::vector, std::string;
using std::istream, std::ostream;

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
    Pokemon(const Pokemon& other);

public:
    bool asleep;
    bool affected;
    Stat hp;
    Stat atk;
    Stat def;
    
    static int number;
public:
    Pokemon(const string& name, int level);
    Pokemon(Pokemon&& other);
    Pokemon& operator=(Pokemon&& other);
    
    virtual ~Pokemon();

    bool isKO() const;
    void rest();
    void recharge();
    void levelUp();
    
    string toString() const;

    bool attack(Pokemon& other);
    bool fightWith(Pokemon& other);

    void readStrategy(vector<string> tokens);
    virtual void setup() = 0;

    static void infos();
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

class Tortank : public Pokemon
{
    public:
    Tortank(int level);  
    void setup();
};