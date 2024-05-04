#include <iostream>
#include <string>
#include <fstream>

using std::string, std::to_string;
using std::endl, std::cin, std::cout;
using std::ifstream;
using std::max;


class Pokemon {
    int baseHP;
    int currentHP;
    int attack;
    int defense;

public:
   Pokemon(int bHP, int a, int d): baseHP(bHP), currentHP(bHP), attack(a), defense(d) {}
   Pokemon(): Pokemon(0, 0, 0) {}

   void setPokemon(int bHP, int a, int d){

    this->baseHP = bHP;
    this->attack = a;
    this->defense = d;
    this->currentHP = bHP;

   }
 
   bool isKO() const {
    
    if(currentHP == 0){
        return true;
    } else {
        return false;
    }

   }

   string stats() const {
    
    return "(HP: " + to_string(currentHP) + "/" + to_string(baseHP) + ", ATK: " + to_string(attack) + ", DEF: " + to_string(defense) + ")";

   }

   void changeHP(int c){

    if(this->currentHP + c <= 0){
        this->currentHP = 0;
    } else if(this->currentHP + c >= this->baseHP){
        this->currentHP = this->baseHP;
    } else {
        this->currentHP += c;
    }

   }

   void changeStat(const string& stat, int value){
    
    if(stat == "attack"){
       
        if((this->attack + value) <= 1){
            this->attack = 1;
        } else if(this->attack + value >= 100){
            this->attack = 100;
        } else {
            this->attack += value;
        }

    } else if(stat == "defense"){

         if((this->defense + value) <= 1){
            this->defense = 1;
        } else if(this->defense + value >= 100){
            this->defense = 100;
        } else {
            this->defense += value;
        }
    }

   }

   int getHPLoss(int power, const Pokemon& other) const {
    
    double hpLoss = max(power * (this->attack - other.defense) / 100.0, 0.0) +1;

    return int(hpLoss);

   }

};

class Fukano: public Pokemon {
   using Pokemon::Pokemon;

public:
    
    Pokemon& howl(Pokemon& other){
        this->changeStat("attack", 5);
        return other;
    }
    
    Pokemon& ember(Pokemon& other){
    
    int loss = this->getHPLoss(15, other);
    other.changeHP(-loss);
    
    return other;

    }

    string stats() const {

        return "Fukano " + Pokemon::stats();

    }

};

class Nebulak: public Pokemon {
    using Pokemon::Pokemon;

public:

    Pokemon& scare(Pokemon& other){
        
        other.changeStat("defense", -5);

        return other;

    }

    Pokemon& suck(Pokemon& other){

        int loss =  this->getHPLoss(10, other);
        other.changeHP(-loss);

        this->changeHP(0.5 * loss + 1);
        
        return other;

    }

    string stats() const {

        return "Nebulak " + Pokemon::stats();
        
    }
};

ifstream& operator>>(ifstream& input, Pokemon& p){
    
    int hp, attack, defense;
    input >> hp >> attack >> defense;
    p.setPokemon(hp, attack, defense);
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

