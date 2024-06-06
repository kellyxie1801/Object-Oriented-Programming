#include "error.hpp"
#include <iostream>

using std::cout, std::endl;

WrongNameError::WrongNameError(vector<string> tokens) : tokens(tokens) {};
void WrongNameError::message() const
{
   cout << "ERROR : encountered unknown Pokemon (" << tokens[0] << "), exiting ..." << endl;
}

NegativeLevelError::NegativeLevelError(vector<string> tokens) : tokens(tokens) {};
void NegativeLevelError::message() const
{
    cout << "ERROR : negative level for "<< tokens[0] <<", exiting ..." << endl;
}

IncompleteStrategyError::IncompleteStrategyError(vector<string> tokens) : tokens(tokens) {};
void IncompleteStrategyError::message() const
{
    if (tokens.size() == 4)
    {
        cout << "ERROR : incomplete strategy for " << tokens[0] << " (" << tokens[2] << " " << tokens[3] << "), exiting ..." << endl;
    }
    else
    {
        cout << "ERROR : incomplete strategy for " << tokens[0] << " (" << tokens[2] << "), exiting ..." << endl;
    }
}

WrongStrategyError::WrongStrategyError(vector<string> tokens, int index) : tokens(tokens), index(index) {};
void WrongStrategyError::message() const
{
    cout << "ERROR : wrong strategy input for " << tokens[0] << " (" << tokens[index] << "), exiting ..." << endl;
}

NoStrategyWarning::NoStrategyWarning(vector<string> tokens) : tokens(tokens) {};
void NoStrategyWarning::message() const
{
    cout << "WARNING : no strategy given for " << tokens[0] << " in input file, using 0 1 2 as default strategy" << endl;
}

TooMuchStrategyWarning::TooMuchStrategyWarning(vector<string> tokens) : tokens(tokens) {};
void TooMuchStrategyWarning::message() const
{
    int size = tokens.size();

    cout << "WARNING : ignoring additional strategy inputs for " << tokens[0] << " (" << tokens[5];
    for(int i = 6; i < size; i++)
    {
        cout << " " << tokens[i];
    }
    
    cout << ")" << endl;
}

NoLevelNorStrategyWarning::NoLevelNorStrategyWarning(vector<string> tokens) : tokens(tokens) {};
void NoLevelNorStrategyWarning::message() const
{
    cout << "WARNING : no level nor strategy given for " << tokens[0] << " in input file, using level=1 and 0 1 2 as default strategy" << endl;
}