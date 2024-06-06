#pragma once
#include <string>
#include <vector>

using std::string, std::vector;

class Error
{
    public:
    virtual void message() const = 0;
};

class Warning
{
    public:
    virtual void message() const = 0;
};

class WrongNameError : public Error
{
    vector<string> tokens;

    public:
    WrongNameError(vector<string> tokens);
    void message() const;
};

class NegativeLevelError : public Error
{
    vector<string> tokens;

    public:
    NegativeLevelError(vector<string> tokens);
    void message() const;
};

class IncompleteStrategyError : public Error
{
    vector<string> tokens;

    public:
    IncompleteStrategyError(vector<string> tokens);
    void message() const;
};

class WrongStrategyError : public Error
{
    vector<string> tokens;
    int index;

    public:
    WrongStrategyError(vector<string> tokens, int index);
    void message() const;
};

class NoStrategyWarning : public Warning
{
    vector<string> tokens;

    public:
    NoStrategyWarning(vector<string> tokens);
    void message() const;
};

class TooMuchStrategyWarning : public Warning
{
    vector<string> tokens;

    public:
    TooMuchStrategyWarning(vector<string> tokens);
    void message() const;
};

class NoLevelNorStrategyWarning : public Warning
{
    vector<string> tokens;

    public:
    NoLevelNorStrategyWarning(vector<string> tokens);
    void message() const;
};