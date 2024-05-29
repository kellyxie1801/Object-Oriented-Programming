#pragma once
#include "pokemon.hpp"
#include <iostream>
#include <fstream>
#include <macros.h>
using std::ifstream, std::array;
 
class Trainer
{
    array<Pokemon *, MAX_POKEBALL> pokeList;

    public:
    Trainer();
    bool encounter(ifstream& inputFile);
};