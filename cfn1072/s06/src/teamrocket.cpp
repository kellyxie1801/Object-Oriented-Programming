#include "teamrocket.hpp"

using std::cout, std::endl;

Pokemon* TeamRocket::pokemon = nullptr;
void TeamRocket::infos()
{
    cout << "Pokemon stolen by TeamRocket :" << endl;
    if (pokemon != nullptr)
    {
        cout  << "- " << *pokemon << endl;  
    }
}