#include <algorithm>
#include <iostream>
#include "attack.hpp"
using std::cout, std::endl;

Attack::Attack(const string& name, int power): name(name), power(power) {}
Attack::Attack(const string& name): name(name), power(0) {}

int Attack::getDamage(const Pokemon& caster, const Pokemon& target) {
    double pow = power;
    double atk = caster.atk.current; double def = target.def.current;
    double lAtk = caster.level; double lDef = target.level;
    double avg = (lAtk + lDef)/2;
    return std::max(pow * (atk*lAtk - def*lDef) / (100.0*avg), 0.0)  + 1;
}
void Attack::execute(Pokemon& caster, Pokemon& target) {
    int dmg = 0;
    if (power > 0 && !target.protec) {
        dmg = getDamage(caster, target);
        target.hp.modify(-dmg);
    }
    if (target.protec) { target.protec = false; }
    specialEffect(caster, target, dmg);
    #ifdef FULL_LOG
    cout << "     -- " << caster.name << "." << name << " => " << target << ", " << caster << endl;
    #endif
}
void Attack::specialEffect(Pokemon& caster, Pokemon& target, int dmg) {
    (void)caster; (void)target; (void)dmg;
}

// Base attack moves
Ember::Ember(): Attack("Ember", 20) {}
Headbutt::Headbutt(): Attack("Headbutt", 25) {}
void Headbutt::specialEffect(Pokemon& caster, Pokemon& target, int dmg) {
    caster.hp.modify(-4);
    (void)target; (void)dmg;
}
Drain::Drain(): Attack("Drain", 15) {}
void Drain::specialEffect(Pokemon& caster, Pokemon& target, int dmg) {
    caster.hp.modify(0.5*dmg + 1);
    (void)target; (void)dmg;
}

// Moves modifying stats
Sleep::Sleep(): Attack("Sleep") {}
void Sleep::specialEffect(Pokemon& caster, Pokemon& target, int dmg) {
    caster.hp.modify(14); caster.asleep = true; (void)target; (void)dmg;
}
Snore::Snore(): Attack("Snore") {}
void Snore::specialEffect(Pokemon& caster, Pokemon& target, int dmg) {
    target.def.modify(-1); (void)caster; (void)dmg;
}
Reinforce::Reinforce(): Attack("Reinforce") {}
void Reinforce::specialEffect(Pokemon& caster, Pokemon& target, int dmg) {
    caster.def.modify(+1); (void)target; (void)dmg;
}
Roar::Roar(): Attack("Roar") {}
void Roar::specialEffect(Pokemon& caster, Pokemon& target, int dmg) {
    caster.atk.modify(+1); (void)target; (void)dmg;
}
SleepPowder::SleepPowder(): Attack("SleepPowder") {}
void SleepPowder::specialEffect(Pokemon& caster, Pokemon& target, int dmg) {
    target.asleep = true; (void)caster; (void)dmg;
}
Growl::Growl(): Attack("Growl") {}
void Growl::specialEffect(Pokemon& caster, Pokemon& target, int dmg) {
    target.atk.modify(-1); (void)caster; (void)dmg;
}

WaterCanon::WaterCanon(): Attack("WaterCanon", 15) {}
void WaterCanon::specialEffect(Pokemon& caster, Pokemon& target, int dmg) {
    target.def.modify(-1); (void)caster; (void)dmg;
}
Carapace::Carapace(): Attack("Carapace") {}
void Carapace::specialEffect(Pokemon& caster, Pokemon& target, int dmg) {
    caster.def.modify(+2); (void)target; (void)dmg;
}
Protect::Protect(): Attack("Protect") {}
void Protect::specialEffect(Pokemon& caster, Pokemon& target, int dmg) {
    caster.protec = true; (void)target; (void)dmg;
}
