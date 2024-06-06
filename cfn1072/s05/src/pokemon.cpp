#include "pokemon.hpp"

#include "error.hpp"
using std::cout, std::endl;


int Pokemon::number = 0;
void Pokemon::infos() {
    cout << "Number of Pokemons in the area : " << Pokemon::number << endl;
}

Pokemon::Pokemon(const string& name, int level): 
    name(name), level(level), currentMove(0),
    hp(true), asleep(false), protec(false) {
        ++number;
    }
ostream& operator<<(ostream& out, const Pokemon& p) {
    out << p.name;
    out << " (hp: "  << p.hp.toString()
        << ", atk: " << p.atk.toString()
        << ", def: " << p.def.toString()
        << ", lvl: " << std::to_string(p.level)
        << ")";
    return out;
}

bool Pokemon::isKO() const { return hp.current == 0; }
void Pokemon::rest() {
    hp.reset(); reset();
}
void Pokemon::reset() {
    atk.reset(); def.reset(); currentMove = 0;
    asleep = false; protec = false;
}
void Pokemon::levelUp() {
    ++hp; ++def; ++atk; ++level;
}

bool Pokemon::attack(Pokemon& other) {
    // Check if pokemon can attack
    if (isKO() or other.isKO()) {
        #ifdef FULL_LOG
        cout << "     -- " << name << " is KO" << endl;
        #endif
        return false; 
    }
    if (asleep) {
        #ifdef FULL_LOG
        cout << "     -- " << name << " wake up" << endl;
        #endif
        asleep = false; return false; 
    }

    // Execute attack
    moves.at(strategy.at(currentMove))->execute(*this, other);

    // Increment attack
    currentMove++;
    currentMove = currentMove % 3;
    return true;  
}
bool Pokemon::fightWith(Pokemon& other) {
    int nRound = 0;
    while (!isKO() and !other.isKO() and nRound < 200) {
        #ifdef FULL_LOG
        cout << "    Round " << nRound+1 << endl;
        #endif
        attack(other); other.attack(*this);
        ++nRound;
    }
    return !isKO();
}

void Pokemon::readStrategy(vector<string> tokens) 
{
    try
    {
        if (tokens.size() == 1)
        {
            for (int i = 0; i < 3; i++)
            {
                strategy.push_back(i);
            }
        }

        if (tokens.size() == 2)
        {
            for (int i = 0; i < 3; i++)
            {
                strategy.push_back(i);
            }

            throw NoStrategyWarning(tokens);
        }
        
        if(tokens.size() > 2 && tokens.size() < 5)
        {
            throw IncompleteStrategyError(tokens);
        }

        
        if (tokens.size() > 5)
        {
            int str = 2;
            for (int i = 0; i < 3; i++)
            {
                int var = stoi(tokens[str]);
                if (var > 2)
                {
                    throw WrongStrategyError(tokens, str);
                }
                strategy.push_back(var);
                str++;
            }
            throw TooMuchStrategyWarning(tokens);
        }

        if (tokens.size() == 5)
        {
            int str = 2;
            for (int i = 0; i < 3; i++)
            {
                int var = stoi(tokens[str]);
                if (var > 2)
                {
                    throw WrongStrategyError(tokens, str);
                }
                strategy.push_back(var);
                str++;
            }
        }    
    }
    catch(const std::invalid_argument& e)
    {
        int size = strategy.size();
        int index = size + 2;
        throw WrongStrategyError(tokens, index);
    }
    catch (Error& e)
    {
        throw;
    }
    catch(Warning& w)
    {
        w.message();
    }
}

// Specialized Pokemon classes
Ronflex::Ronflex(int level): Pokemon("Ronflex", level){}
void Ronflex::setup() {
    hp.setBase(60); atk.setBase(45); def.setBase(30);
    moves.push_back(new Headbutt());
    moves.push_back(new Sleep());
    moves.push_back(new Snore());
}

Dracofeu::Dracofeu(int level): Pokemon("Dracofeu", level){}
void Dracofeu::setup() {
    hp.setBase(50); atk.setBase(55); def.setBase(35);
    moves.push_back(new Ember());
    moves.push_back(new Reinforce());
    moves.push_back(new Roar());
}

Florizarre::Florizarre(int level): Pokemon("Florizarre", level){}
void Florizarre::setup() {
    hp.setBase(45); atk.setBase(45); def.setBase(35);
    moves.push_back(new Drain());
    moves.push_back(new SleepPowder());
    moves.push_back(new Growl());
}

Tortank::Tortank(int level): Pokemon("Tortank", level){}
void Tortank::setup() {
    hp.setBase(45); atk.setBase(40); def.setBase(35);
    moves.push_back(new WaterCanon());
    moves.push_back(new Carapace());
    moves.push_back(new Protect());
}

