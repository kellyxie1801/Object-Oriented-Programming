#include "trainer.hpp"
using std::cout, std::endl;

Trainer::Trainer()
{
    for(int i = 0; i < MAX_POKEBALL; i++)
    {
        pokeList[i] = nullptr;
    }
}

bool Trainer::encounter(ifstream& inputFile)
{
    if (!inputFile.is_open()) 
    {
        cout << "ERROR : no world.txt file found, exiting encounter ..." << endl;
        return false;
    }

    Pokemon* p = nullptr;
    string name; 
    inputFile >> name;
    int level; 
    inputFile >> level;
    if (name == "Ronflex") 
    {
        p = new Ronflex(level);
    } 
    else if (name == "Dracofeu") 
    {
        p = new Dracofeu(level);
    } 
    else if (name == "Florizarre") 
    {
        p = new Florizarre(level);
    } 
    else if (name == "Tortank") 
    {
        p = new Tortank(level);
    } 
    else 
    {
        cout << "ERROR : no valid Pokemon found, exiting encounter ..." << endl;
        return false;
    }
    p->readStrategy(inputFile);
    p->setup();

    if (Pokemon::numPokemons - 1 < MAX_POKEBALL)
    {
        cout << " -- captured : " << *p << endl;

        pokeList[Pokemon::numPokemons - 1] = p;
        return true;   
    }
    

    int fightingPokemon = 0;
    bool wonFight = false;
    while (fightingPokemon < MAX_POKEBALL)
    {        
        pokeList[fightingPokemon]->rest();
        if (pokeList[fightingPokemon]->fightWith(*p))
        {
            cout << " -- " << *pokeList[fightingPokemon] << " won against " << *p << endl;

            pokeList[fightingPokemon]->levelUp();
            wonFight = true;
            break;
        }
        else
        {
            cout << " -- " << *pokeList[fightingPokemon] << " lost against " << *p << endl;

            delete pokeList[fightingPokemon];
            pokeList[fightingPokemon] = nullptr;
            p->recharge();
            fightingPokemon++;
        }
    }

    delete p;
    p = nullptr;

    int swap = 0;
    while (pokeList[swap] == nullptr && swap < MAX_POKEBALL - 1)
    {
        swap++;
    }
    for (int i = 0; i < MAX_POKEBALL; i++)
    {
        pokeList[i] = pokeList[swap];
        swap++;
        if (swap >= MAX_POKEBALL)
        {
            break;
        }
    }

    if (!wonFight)
    {
        this->encounter(inputFile);
    }

    return true;
    
}