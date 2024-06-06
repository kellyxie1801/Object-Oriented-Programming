#pragma once

#include <string>
using std::string;

class Stat {
    int base;
    int _current;
    bool limitToBase;
public:
    const int& current;
    Stat(): limitToBase(false), current(_current) {}
    Stat(bool limitToBase): limitToBase(limitToBase), current(_current) {}
    void setBase(int value) { 
        base = value;
        _current = value; 
    }
    void operator++(){ base += 2; }
    void reset() { _current = base; }
    void modify(int delta) {
        _current += delta;
        if (limitToBase and _current > base) {_current = base; }
        if (_current > 100) { _current = 100; }
        if (_current < 0) { _current = 0; }
    }
    string toString() const {
        string res;
        res += std::to_string(current) + "/" + std::to_string(base);
        return res;
    }
};