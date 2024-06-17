#include "teamrocket.hpp"

using std::cout, std::endl;

vector<Pokemon> TeamRocket::pokemon;
void TeamRocket::infos()
{
    cout << "Pokemon stolen by TeamRocket :" << endl;

    for (auto &poke: pokemon)
    {
        cout  << "- " << poke << endl;
    }
    
    
}