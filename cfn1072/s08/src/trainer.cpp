#include "trainer.hpp"
#include "error.hpp"
#include "teamrocket.hpp"

#include <fstream>
#include <iostream>
#include <string>
#include <sstream>
#include <vector>

using std::cout, std::endl, std::string, std::getline, std::vector, std::stringstream, std::stoi;

Trainer::Trainer()
{
    for(int i = 0; i < MAX_POKEBALL; i++)
    {
        pokeList[i] = nullptr;
    }
}

bool Trainer::encounter(ifstream& inputFile)
{
    string line;
    getline(inputFile, line);
    stringstream ss(line);
    string token;
    vector<string> tokens;
    while (getline(ss, token, ' '))
    {
        tokens.push_back(token);
    }

    // for (const auto& t : tokens)
    // {
    //     cout << t << endl;
    // }

    bool stolen = false;
    if(tokens[0] == "TeamRocket")
    {
        delete TeamRocket::pokemon;
        TeamRocket::pokemon = nullptr;
        TeamRocket::pokemon = pokeList[0];
        pokeList[0] = nullptr;

        string newline;
        getline(inputFile, newline);
        stringstream newss(newline);
        string newtoken;
        tokens.clear();
        while (getline(newss, newtoken, ' '))
        {
            tokens.push_back(newtoken);
        }

        stolen = true;
        if (TeamRocket::pokemon != nullptr)
        {
            Pokemon::number--;
        }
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
    }

    try
    {
        Pokemon* p = nullptr;

        string name; 
        name = tokens[0];

        int level;
        if (tokens.size() == 1)
        {
            level = 1;
            NoLevelNorStrategyWarning warning = NoLevelNorStrategyWarning(tokens);
            warning.message();
        }
        else
        {
            level = stoi(tokens[1]);
        }

        if(name != "Ronflex" && name != "Dracofeu" && name != "Florizarre" && name != "Tortank")
        {
            throw  WrongNameError(tokens);
        }
        if (level < 0)
        {
            throw  NegativeLevelError(tokens);
        }
        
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

        p->readStrategy(tokens);
        
        p->setup();


        if (Pokemon::number - 1 < MAX_POKEBALL || stolen)
        {
            cout << " -- captured : " << *p << endl;

            pokeList[Pokemon::number - 1] = p;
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
    catch(const Error& e)
    {
       throw;
    }

}