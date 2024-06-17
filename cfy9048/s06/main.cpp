#include "error.hpp"
#include <cassert>
#include <type_traits>

#include <iostream>
#include <fstream>
using std::cout, std::endl, std::ifstream;

#include "trainer.hpp"
#include "teamrocket.hpp"

int main() 
{
    // static_assert(std::is_abstract_v<Pokemon>);
    // static_assert(!std::is_copy_constructible_v<Dracofeu>);

    // assert(Pokemon::number == 0);
    // Dracofeu d1(1);
    // Tortank t1(2);
    // Ronflex r1(1);
    // assert(Pokemon::number == 3);
    // Pokemon* p = new Tortank(1);
    // assert(Pokemon::number == 4);
    // delete p;
    // assert(Pokemon::number == 3);
    
    Trainer sacha;

    ifstream inputFile("world.txt");
    if (!inputFile.is_open()) {
        cout << "ERROR : no world.txt file found, exiting ..." << endl;
        return 1;
    }

    try
    {
        cout << "Wandering in the high grass ..." << endl;
        bool cont = true;
        while (!inputFile.eof() && cont) {
            cont = sacha.encounter(inputFile); 
        }
        Pokemon::infos();
        TeamRocket::infos();
    }
    catch(const Error& e)
    {
       e.message();
    }

}
