#include "pokemon.hpp"
#include "error.hpp"
#include <stdexcept>

using std::cout, std::endl;

int Pokemon::number = 0;

Pokemon::Pokemon(const string& name, int level) : name(name), level(level), currentMove(0), asleep(false), affected(false), hp(Stat(true)), atk(Stat(false)), def(Stat(false)) 
{
    number++;
}

Pokemon::Pokemon(Pokemon &&other) : name(std::move(other.name)),
level(other.level),
moves(std::move(other.moves)),
strategy(std::move(other.strategy)),
currentMove(other.currentMove),
asleep(other.asleep),
affected(other.affected),
hp(std::move(other.hp)),
atk(std::move(other.atk)),
def(std::move(other.def))
{};
Pokemon& Pokemon::operator=(Pokemon &&other)
{
    if (this != &other) 
    {
        name = std::move(other.name);
        level = other.level;
        moves = std::move(other.moves);
        strategy = std::move(other.strategy);
        currentMove = other.currentMove;
        asleep = other.asleep;
        affected = other.affected;
        hp = std::move(other.hp);
        atk = std::move(other.atk);
        def = std::move(other.def);
    }
        
    return *this;
}

Pokemon::Pokemon(const Pokemon& other) 
{ 
    (void)other; 
    cout << "Cloning Pokemon is forbidden in this world !!!" << endl; 
}

Pokemon::~Pokemon() 
{
    number--;
}

bool Pokemon::isKO() const
{
    return this->hp.current <= 0;
}

void Pokemon::rest()
{
    this->hp.reset();
    this->atk.reset();
    this->def.reset();

    this->asleep = false;

    this->currentMove = 0;   
}

void Pokemon::recharge()
{
    this->atk.reset();
    this->def.reset();

    this->asleep = false;

    this->currentMove = 0;  
}

void Pokemon::levelUp()
{
    this->hp.operator++();
    this->atk.operator++();
    this->def.operator++();

    this->level++;
}

string Pokemon::toString() const
{
    return this->name + " (hp: " + this->hp.toString() + ", atk: " + this->atk.toString() + ", def: " + this->def.toString() + ", lvl: " + to_string(this->level) + ")";
}

bool Pokemon::attack(Pokemon& other)
{
    if (this->isKO() or other.isKO())
    {
        return false;
    }
    if (this->asleep)
    {
        this->asleep = false;
        return false;
    }
    
    moves[strategy[currentMove]]->execute(*this, other);

    currentMove++;
    currentMove = currentMove % 3;
    return true;   
}

bool Pokemon::fightWith(Pokemon& other)
{
    for (int i = 0; i < 200; i++)
    {
        this->attack(other);
        other.attack(*this);
        if (this->isKO() or other.isKO())
        {
            break;
        }
    }
    if (this->isKO())
    {
        return false;
    }
    return true;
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

void Pokemon::infos()
{
    cout << "Number of Pokemons in the area : " << number << endl;
}

ostream& operator<<(ostream& out, const Pokemon& pok)
{
    out << pok.toString();
    return out;
}

Ronflex::Ronflex(int level) : Pokemon("Ronflex", level) {}
    
void Ronflex::setup()
{
    this->hp.setBase(60);
    this->atk.setBase(45);
    this->def.setBase(30);

    this->hp.reset();
    this->atk.reset();
    this->def.reset();

    this->moves.push_back(new Headbutt);
    this->moves.push_back(new Sleep);
    this->moves.push_back(new Snore);
}


Dracofeu::Dracofeu(int level) : Pokemon("Dracofeu", level) {}

void Dracofeu::setup()
{
    this->hp.setBase(50);
    this->atk.setBase(55);
    this->def.setBase(35);

    this->hp.reset();
    this->atk.reset();
    this->def.reset();

    this->moves.push_back(new Ember);
    this->moves.push_back(new Reinforce);
    this->moves.push_back(new Roar);
}


Florizarre::Florizarre(int level) : Pokemon("Florizarre", level) {}
    
void Florizarre::setup()
{
    this->hp.setBase(45);
    this->atk.setBase(45);
    this->def.setBase(35);

    this->hp.reset();
    this->atk.reset();
    this->def.reset();

    this->moves.push_back(new Drain);
    this->moves.push_back(new SleepPowder);
    this->moves.push_back(new Growl);
}

Tortank::Tortank(int level) : Pokemon("Tortank", level) {}

void Tortank::setup()
{
    this->hp.setBase(45);
    this->atk.setBase(40);
    this->def.setBase(35);

    this->hp.reset();
    this->atk.reset();
    this->def.reset();

    this->moves.push_back(new WaterCanon);
    this->moves.push_back(new Carapace);
    this->moves.push_back(new Protect);
}