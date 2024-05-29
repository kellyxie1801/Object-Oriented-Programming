#include "attack.hpp"
using std::max;

Attack::Attack (int power): power(power) {}

int Attack::getDamage(const Pokemon& caster, const Pokemon& target)
{
    if (this->power == 0)
    {
        return 0;
    }
    int dmg;
    double p, a, la, d, ld, lm;
    p = (double) this->power;
    a = (double) caster.atk.current;
    la = (double) caster.level;
    d = (double) target.def.current;
    ld = (double) target.level;
    lm = (double) (caster.level + target.level) / 2;

    dmg = (int) max(p*(a*la - d*ld)/(100.0 * lm), 0.0) + 1;

    return dmg;
}

void Attack::execute(Pokemon& caster, Pokemon& target)
{
    int dmg = getDamage(caster, target);
    if (!caster.affected) 
    {
        target.hp.modify(-dmg);
        specialEffect(caster, target, dmg);
    } 
    else 
    {
        caster.affected = false;
        specialEffect(caster, target, 0);
    }
}

void Attack::specialEffect(Pokemon& caster, Pokemon& target, int dmg) 
{
    (void)caster; 
    (void)target; 
    (void)dmg;
}


Ember::Ember(): Attack(20) {}

Drain::Drain(): Attack(15) {}
void Drain::specialEffect(Pokemon& caster, Pokemon& target, int dmg) 
{
    (void)target; 
    int add = 0.5 * dmg + 1;
    caster.hp.modify(add);
}        

Headbutt::Headbutt(): Attack(25) {}
void Headbutt::specialEffect(Pokemon& caster, Pokemon& target, int dmg) 
{
    (void)target; 
    (void)dmg; 
    caster.hp.modify(-4);
}


Sleep::Sleep(): Attack(0) {}
void Sleep::specialEffect(Pokemon& caster, Pokemon& target, int dmg)
{
    (void)target; 
    (void)dmg; 
    caster.hp.modify(14);
    caster.asleep = true;
}        

Snore::Snore(): Attack(0) {}
void Snore::specialEffect(Pokemon& caster, Pokemon& target, int dmg) 
{
    (void)caster; 
    (void)dmg; 
    target.def.modify(-1); 
}


Reinforce::Reinforce(): Attack(0) {}
void Reinforce::specialEffect(Pokemon& caster, Pokemon& target, int dmg)
{
    (void)target; 
    (void)dmg; 
    caster.def.modify(1);
}


Roar::Roar(): Attack(0) {}
void Roar::specialEffect(Pokemon& caster, Pokemon& target, int dmg)
{
    (void)target; 
    (void)dmg; 
    caster.atk.modify(1);
}


SleepPowder::SleepPowder(): Attack(0) {}
void SleepPowder::specialEffect(Pokemon& caster, Pokemon& target, int dmg)
{
    (void)caster; 
    (void)dmg; 
    target.asleep = true;
}


Growl::Growl(): Attack(0) {}
void Growl::specialEffect(Pokemon& caster, Pokemon& target, int dmg)
{
    (void)caster; 
    (void)dmg;
    target.atk.modify(-1);
}

WaterCanon::WaterCanon(): Attack(15) {}
void WaterCanon::specialEffect(Pokemon &caster, Pokemon &target, int dmg)
{
    (void)caster; 
    (void)dmg;
    target.def.modify(-1);
}

Carapace::Carapace(): Attack(0) {}
void Carapace::specialEffect(Pokemon &caster, Pokemon &target, int dmg)
{
    (void)target; 
    (void)dmg;
    caster.def.modify(2);
}

Protect::Protect(): Attack(0) {}
void Protect::specialEffect(Pokemon &caster, Pokemon &target, int dmg)
{
    (void)caster;
    (void)dmg;
    target.affected = true;
}