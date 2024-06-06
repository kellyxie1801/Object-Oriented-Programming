#pragma once
#include "pokemon.hpp"
// #define FULL_LOG

class Pokemon;
class Attack {
    string name;
    int power;
public:
    Attack(const string& name, int power);
    Attack(const string& name);
    int getDamage(const Pokemon& caster, const Pokemon& target);
    void execute(Pokemon& caster, Pokemon& target);
    virtual void specialEffect(Pokemon& caster, Pokemon& target, int dmg);
};


// Base attack moves
struct Ember: public Attack { 
    Ember(); 
};
struct Headbutt: public Attack {  
    Headbutt(); 
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override;
};
struct Drain: public Attack {
    Drain();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override;
};


// Moves modifying stats
struct Sleep: public Attack {
    Sleep();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override;
};
struct Snore: public Attack {
    Snore();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override;
};

struct Reinforce: public Attack {
    Reinforce();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override;
};
struct Roar: public Attack {
    Roar();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override;
};

struct SleepPowder: public Attack {
    SleepPowder();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override; 
};
struct Growl: public Attack {
    Growl();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override; 
};


struct WaterCanon: public Attack {
    WaterCanon();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override; 
};
struct Carapace: public Attack {
    Carapace();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override; 
};
struct Protect: public Attack {
    Protect();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg) override; 
};