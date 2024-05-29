#pragma once
#include <string>
using std::string, std::to_string;

class Stat 
{
    int base;
    int _current;
    bool limitToBase;
    
    public:
    const int& current;
    Stat(): limitToBase(false), current(_current) {}
    Stat(bool limitToBase): limitToBase(limitToBase), current(_current) {}

    void setBase(int value)
    {
        if (value <= 0)
        {
            this->base = 0;
            this->_current = 0;
        }
        else if (value >= 100)
        {
            this->base = 100;
            this->_current = 100;
        }
        else
        {
            this->base = value;
            this->_current = value;
        }
    }

    void operator++()
    {
        if (this->base + 2 <= 0)
        {
            this->base = 0;
        }
        else if (this->base + 2 >= 100)
        {
            this->base = 100;
        }
        else
        {
            this->base += 2;
        }
        
    }

    void reset()
    {
        this->_current = this->base;
    }

    void modify(int delta)
    {
        if (this->_current + delta <= 0)
        {
            this->_current = 0;
        }
        else if (this->limitToBase)
        {
            if (this->_current + delta >= this->base)
            {
                this->_current = this->base;  
            }
            else
            {
                this->_current += delta;
            }
        }
        else if (this->_current + delta >= 100)
        {
            this->_current = 100;
        }
        else 
        {
            this->_current += delta;
        }
    }

    string toString() const
    {
        return to_string(this->_current) + "/" + to_string(this->base);
    }
};
