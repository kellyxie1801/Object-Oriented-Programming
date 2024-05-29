#include "attack.hpp"
using std::max;

bool Attack::applyDamage = true;

Attack::Attack (int power): power(power) {}

int Attack::getDamage(const Pokemon& caster, const Pokemon& target)
{
    if (this->power == 0 || !applyDamage)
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
    int dmg = this->getDamage(caster, target);

    target.hp.modify(-dmg);

    this->specialEffect(caster, target, dmg);
}

void Attack::specialEffect(Pokemon& caster, Pokemon& target, int dmg) 
{
    (void)caster; 
    (void)target; 
    (void)dmg;

    applyDamage = true;
}


Ember::Ember(): Attack(20) {}

Drain::Drain(): Attack(15) {}
void Drain::specialEffect(Pokemon& caster, Pokemon& target, int dmg) 
{
    (void)target; 
    int add = 0.5 * dmg + 1;
    caster.hp.modify(add);

    applyDamage = true;
}        

Headbutt::Headbutt(): Attack(25) {}
void Headbutt::specialEffect(Pokemon& caster, Pokemon& target, int dmg) 
{
    (void)target; 
    (void)dmg; 
    caster.hp.modify(-4);

    applyDamage = true;
}


Sleep::Sleep(): Attack(0) {}
void Sleep::specialEffect(Pokemon& caster, Pokemon& target, int dmg)
{
    (void)target; 
    (void)dmg; 
    caster.hp.modify(14);
    caster.asleep = true;

    applyDamage = true;
}        

Snore::Snore(): Attack(0) {}
void Snore::specialEffect(Pokemon& caster, Pokemon& target, int dmg) 
{
    (void)caster; 
    (void)dmg; 
    target.def.modify(-1); 

    applyDamage = true;
}


Reinforce::Reinforce(): Attack(0) {}
void Reinforce::specialEffect(Pokemon& caster, Pokemon& target, int dmg)
{
    (void)target; 
    (void)dmg; 
    caster.def.modify(1);

    applyDamage = true;
}


Roar::Roar(): Attack(0) {}
void Roar::specialEffect(Pokemon& caster, Pokemon& target, int dmg)
{
    (void)target; 
    (void)dmg; 
    caster.atk.modify(1);

    applyDamage = true;
}


SleepPowder::SleepPowder(): Attack(0) {}
void SleepPowder::specialEffect(Pokemon& caster, Pokemon& target, int dmg)
{
    (void)caster; 
    (void)dmg; 
    target.asleep = true;

    applyDamage = true;
}


Growl::Growl(): Attack(0) {}
void Growl::specialEffect(Pokemon& caster, Pokemon& target, int dmg)
{
    (void)caster; 
    (void)dmg;
    target.atk.modify(-1);

    applyDamage = true;
}

WaterCanon::WaterCanon(): Attack(15) {}
void WaterCanon::specialEffect(Pokemon &caster, Pokemon &target, int dmg)
{
    (void)caster; 
    (void)dmg;
    target.def.modify(-1);

    applyDamage = true;
}

Carapace::Carapace(): Attack(0) {}
void Carapace::specialEffect(Pokemon &caster, Pokemon &target, int dmg)
{
    (void)target; 
    (void)dmg;
    caster.def.modify(2);

    applyDamage = true;
}

Protect::Protect(): Attack(0) {}
void Protect::specialEffect(Pokemon &caster, Pokemon &target, int dmg)
{
    (void)caster;
    (void)target; 
    (void)dmg;

    applyDamage = false;
}