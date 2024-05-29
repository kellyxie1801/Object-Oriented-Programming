#pragma once
#include "pokemon.hpp"

class Pokemon; // Important !
class Attack 
{
    int power;

    public:
    static bool applyDamage;

    public:
    Attack(int power);
    int getDamage(const Pokemon& caster, const Pokemon& target);
    void execute(Pokemon& caster, Pokemon& target);
    virtual void specialEffect(Pokemon& caster, Pokemon& target, int dmg);
};

class Ember : public Attack
{
    public:
    Ember();
};

class Drain : public Attack
{
    public:
    Drain();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg);
};

class Headbutt : public Attack
{
    public:
    Headbutt();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg);
};

class Sleep : public Attack
{
    public:
    Sleep();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg);
};

class Snore : public Attack
{
    public:
    Snore();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg);
};

class Reinforce : public Attack
{
    public:
    Reinforce();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg);
};

class Roar : public Attack
{
    public:
    Roar();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg);
};

class SleepPowder : public Attack
{
    public:
    SleepPowder();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg);
};

class Growl : public Attack
{
    public:
    Growl();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg);
};

class WaterCanon : public Attack
{
    public:
    WaterCanon();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg);
};

class Carapace : public Attack
{
    public:
    Carapace();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg);
};

class Protect : public Attack
{
    public:
    Protect();
    void specialEffect(Pokemon& caster, Pokemon& target, int dmg);
};