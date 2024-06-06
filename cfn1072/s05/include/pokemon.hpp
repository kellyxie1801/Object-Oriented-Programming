#pragma once
#include <string>
#include <vector>
#include <iostream>
using std::string, std::vector;
using std::istream, std::ostream;
using std::cout, std::endl;

#include "stats.hpp"
#include "attack.hpp"

class Attack;
class Pokemon {
public:
    static int number;

private:
    string name;
    int level;

    friend Attack;
protected:
    vector<Attack*> moves;
    vector<int> strategy;
private:
    int currentMove;
    Pokemon(const Pokemon& other) { (void)other; cout << "Cloning Pokemon is forbidden in this world !!!" << endl; };
public:
    Stat hp;
    Stat atk;
    Stat def;

    bool asleep;
    bool protec;

public:
    static void infos();

    Pokemon(const string& name, int level);
    

    virtual ~Pokemon() { --number; }
    friend ostream& operator<<(ostream& out, const Pokemon& p);

    bool isKO() const;
    void rest();
    void reset();
    void levelUp();
    
    bool attack(Pokemon& other);
    bool fightWith(Pokemon& other);

    virtual void setup() = 0;
    void readStrategy(vector<string> tokens);
};

// Specialized Pokemon classes
class Ronflex: public Pokemon {
public:
    Ronflex(int level);
    void setup() override;
};
class Dracofeu: public Pokemon {
public:
    Dracofeu(int level);
    void setup() override;
};
class Florizarre: public Pokemon {
public:
    Florizarre(int level);
    void setup() override;
};
class Tortank: public Pokemon {
public:
    Tortank(int level);
    void setup() override;
};