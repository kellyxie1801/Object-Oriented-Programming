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
    Stat(Stat&& other): base(std::move(other.base)), _current(std::move(other._current)), limitToBase(std::move(other.limitToBase)), current(std::move(other.current)){};
    Stat& operator=(Stat&& other)
    {
        if (this == &other) {return *this;}
        this->base = std::move(other.base);
        this->_current = std::move(other._current);
        this->limitToBase = std::move(other.limitToBase);
        const_cast<int&>(this->current) = other.current;
        return *this;
    };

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