#include <iostream>
#include <string>
#include <vector>
using std::cout, std::endl, std::string, std::vector;

class Wizard 
{
    string name;    // name of the wizard
    int hitPoints;  // number of hitPoints (HP), wizard is alive when HP > 0

    public:
        Wizard(string n) 
        {
            name = n;
            hitPoints = 23;
        }

        void print()
        {
            cout << name << " (" << hitPoints << " HP)" << endl;
        }

        bool isAlive()
        {
            return hitPoints > 0;
        }

        void fireball(Wizard& target)
        {
            if (isAlive() && target.isAlive())
            {
                target.hitPoints -= 6;  
            }
        }

        void drain(Wizard& target)
        {
            if (isAlive() && target.isAlive())
            {
                target.hitPoints -= 3;
                hitPoints +=2;  
            }
        }
};

int main() 
{
    Wizard w1("medivh"); Wizard w2("gul'dan");

    cout << "Fight begin :" << endl;
    w1.print(); w2.print();
    cout << endl;

    string input;
    while (true) 
    {
        std::getline(std::cin, input);
        if (input == "fireball") 
        {
            w1.fireball(w2);
        } 
        else if ( input == "drain" ) 
        {
            w1.drain(w2);
        } 
        else 
        { 
            break; 
        }
        std::swap(w1, w2);  // swap wizard's positions so the other can attack
    }
    cout << "End of fight :" << endl;
    w1.print(); w2.print();
}

