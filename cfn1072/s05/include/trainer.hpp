#include <vector>
#include <iostream>
#include <string>
#include <array>

#include <sstream>
#include <fstream>

using std::array, std::istream, std::string;

using std::getline, std::vector, std::stringstream, std::stoi;

#include "macros.h"
#include "pokemon.hpp"


class Trainer {
    array<Pokemon*, MAX_POKEBALL> pokemons;
public:
    Trainer() {
        for (int i=0; i<MAX_POKEBALL; i++) { 
            pokemons[i] = nullptr; 
        }
    }
    bool hasFullTeam() const {
        for (int i = 0; i < MAX_POKEBALL; i++) {
            if (pokemons[i] == nullptr) { return false; }
        }
        return true;
    }
    bool hasNone() const { return pokemons[0] == nullptr; }

    void capture(Pokemon* p) {
        for (int i = 0; i < MAX_POKEBALL; i++) {
            if (pokemons[i] == nullptr) { pokemons[i] =p; return; }
        }
    }

    void looseOne() {
        delete pokemons[0];
        for (int i = 1; i < MAX_POKEBALL; i++) {
            pokemons[i-1] = pokemons[i];
        }
        pokemons[MAX_POKEBALL-1] = nullptr;
    }

    bool encounter(istream& input) 
    {

        string line;
        getline(input, line);
        stringstream ss(line);
        string token;
        vector<string> tokens;
        while (getline(ss, token, ' '))
        {
            tokens.push_back(token);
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

            if (!hasFullTeam()) { 
                capture(p);
                cout << " -- captured : " << *p << endl;
                return true; 
            }

            #ifdef FULL_LOG
            cout << " -- encountered : " << *p << endl;
            #endif

            for (int i = 0; i < MAX_POKEBALL; i++) {
                Pokemon& main = *pokemons[0];
                main.rest();
                bool win = main.fightWith(*p);
                if (win) {
                    cout << " -- " << main << " won against " << *p << endl;
                    main.levelUp();
                    delete p;
                    return true;
                } else {
                    cout << " -- " << main << " lost against " << *p << endl;
                    looseOne();
                    p->reset();
                }
            }
            delete p;
            return true;
        }
        catch(const Error& e)
        {
            throw;
        }

    }
};