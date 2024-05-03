#include <iostream>
#include <fstream>
#include <string>
#include <cmath>

using std::cout, std::endl;
using std::ifstream;
using std::string, std::to_string;
using std::max;

class Pokemon 
{
    int baseHP;
    int currentHP;
    int attack;
    int defense;
    
    public:

    Pokemon(int hp, int att, int def): baseHP(hp), currentHP(hp), attack(att), defense(def) {}
    Pokemon(): Pokemon(0,0,0) {}

    void setPokemon(int hp, int att, int def)
    {
        this->baseHP = hp;
        this->currentHP = hp;
        this->attack = att;
        this->defense = def;
    }

    bool isKO() const
    {
        return (this->currentHP == 0);
    }
    
    string stats() const
    {
        // (HP: 45/50, ATK: 70, DEF: 35)

        return "(HP: " + to_string(currentHP) + "/" + to_string(baseHP) + ", ATK: " + to_string(attack) + ", DEF: " + to_string(defense) + ")";
    }

    void changeHP(int hp)
    {
        if (this->currentHP + hp <= 0)
        {
            this->currentHP = 0;
        }
        else if (this->currentHP + hp >= this->baseHP)
        {
            this->currentHP = baseHP;  
        }
        else 
        {
            this->currentHP += hp;
        } 
    }

    void changeStat(const string& stat, int value)
    {
        if (stat == "attack")
        {
            if (this->attack + value <= 1)
            {
                this->attack = 1;
            }
            else if (this->attack + value >= 100)
            {
                this->attack = 100;
            }
            else
            {
                this->attack += value;
            }
        }
        else if (stat == "defense")
        {
            if (this->defense + value <= 1)
            {
                this->defense = 1;
            }
            else if (this->defense + value >= 100)
            {
                this->defense = 100;
            }
            else
            {
                this->defense += value;
            }
        }   
    }

    int getHPLoss(int power, const Pokemon& other) const
    {
        int hpLoss;
        double p, a, d;
        p = (double) power;
        a = (double) this->attack;
        d = (double) other.defense;

        hpLoss = floor((int) (max(p * (a - d) / 100.0, 0.0) + 1));

        return hpLoss;
    }
};

class Fukano: public Pokemon 
{
    using Pokemon::Pokemon;

    public:

    Pokemon& howl(Pokemon& other) 
    {
        this->changeStat("attack", 5);

        return other;
    }

    Pokemon& ember(Pokemon& other) 
    {
        int hp;

        hp = this->getHPLoss(15, other);
        other.changeHP(-hp);

        return other;
    }

    string stats() const
    {
        return "Fukano " + Pokemon::stats(); 
    }
};

class Nebulak: public Pokemon 
{
    using Pokemon::Pokemon;

    public:

    Pokemon& scare(Pokemon& other) 
    {
        other.changeStat("defense", -5);

        return other;
    }

    Pokemon& suck(Pokemon& other) 
    {
        int hp;

        hp = this->getHPLoss(10, other);
        this->changeHP(0.5*hp+1);
        other.changeHP(-hp);

        return other;
    }

    string stats() const
    {
        return "Nebulak " + Pokemon::stats(); 
    }
};

ifstream& operator>>(ifstream& input, Pokemon& pok)
{
    int hp, att, def;
    input >> hp >> att >> def;
    pok.setPokemon(hp, att, def);
    return input;
}

int main() {
    Fukano fuka;
    Nebulak nebu;

    ifstream inputFile("fight.txt");
    if (!inputFile.is_open()) return 1;
    inputFile >> fuka >> nebu;
    cout << "Beginning of the fight :" << endl;
    cout << fuka.stats() << endl; cout << nebu.stats() << endl;

    while (!inputFile.eof()) {
        string fukaAttack;
        string nebuAttack;
        cout << "----------------------------------------" << endl;
        inputFile >> fukaAttack >> nebuAttack;
        if (fukaAttack == "howl") if (fuka.howl(nebu).isKO()) break;
        if (fukaAttack == "ember") if (fuka.ember(nebu).isKO()) break;
        if (nebuAttack == "scare") if (nebu.scare(fuka).isKO()) break;
        if (nebuAttack == "suck") if (nebu.suck(fuka).isKO()) break;
        if (fukaAttack.empty() or nebuAttack.empty()) break;
        cout << fuka.stats() << endl; cout << nebu.stats() << endl;
    }

    if (fuka.isKO()) { 
        cout << "Winner is : " << nebu.stats() << endl;
    } else if (nebu.isKO()) { 
        cout << "Winner is : " << fuka.stats() << endl;
    } else {
        cout << "No winner" << endl;
    }
}
