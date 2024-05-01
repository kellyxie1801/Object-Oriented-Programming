#include <array>
#include <iostream>
#include <string>
#include <fstream>
using std::array;
using std::cout, std::cin, std::endl;
using std::string;
using std::ostream, std::istream, std::ifstream;

class Matrix 
{
    array<array<double, 2>, 2> values;
public:
    Matrix(double a11, double a12, double a21, double a22) :
        values({ {{a11, a12}, {a21, a22}} })
    {

    }
    Matrix(): Matrix(0,0,0,0) 
    {

    }

    const double& coeff(int i, int j) const
    {
        return values.at(i).at(j);
    }

    double& coeff(int i, int j) 
    {
        return values.at(i).at(j);
    }

    string toString() const 
    {
        return std::to_string(static_cast<int>(coeff(0,0))) + " " + std::to_string(static_cast<int>(coeff(0,1))) + "\n" + std::to_string(static_cast<int>(coeff(1,0))) + " " + std::to_string(static_cast<int>(coeff(1,1)));
    }

    bool load(const char& name)
    {
        ifstream inputFile;
        string fileName = string() + name + ".mat";
        
        inputFile.open(fileName);
        if (not inputFile.is_open())
        {
            cout << "ERROR : could not open " << fileName << endl;
            return false;  
        }

        inputFile >> coeff(0,0) >> coeff(0,1) >> coeff(1,0) >> coeff(1,1);

        return true;
    }

    void operator+=(const Matrix& other)
    {
        this->coeff(0,0) += other.coeff(0,0);
        this->coeff(0,1) += other.coeff(0,1);
        this->coeff(1,0) += other.coeff(1,0);
        this->coeff(1,1) += other.coeff(1,1);
    }

    void operator-=(const Matrix& other)
    {
        this->coeff(0,0) -= other.coeff(0,0);
        this->coeff(0,1) -= other.coeff(0,1);
        this->coeff(1,0) -= other.coeff(1,0);
        this->coeff(1,1) -= other.coeff(1,1);
    }

    void operator*=(const Matrix& b)
    {
        double coeff00, coeff01, coeff10, coeff11;

        coeff00 = this->coeff(0, 0) * b.coeff(0, 0) + this->coeff(0,1) * b.coeff(1, 0);
        coeff01 = this->coeff(0, 0) * b.coeff(0, 1) + this->coeff(0,1) * b.coeff(1, 1);
        coeff10 = this->coeff(1, 0) * b.coeff(0, 0) + this->coeff(1,1) * b.coeff(1, 0);
        coeff11 = this->coeff(1, 0) * b.coeff(0, 1) + this->coeff(1,1) * b.coeff(1, 1);

        this->coeff(0, 0) = coeff00;
        this->coeff(0, 1) = coeff01;
        this->coeff(1, 0) = coeff10;
        this->coeff(1, 1) = coeff11;
    }
};

ostream& operator<<(ostream& out, Matrix const& mat)
{
    out << mat.toString();
    return out;
}

istream& operator>>(istream& input, Matrix& mat)
{
    input >> mat.coeff(0,0) >> mat.coeff(0,1) >>  mat.coeff(1,0) >> mat.coeff(1,1);
    return input;
}

int main(int argc, char* argv[]) 
{

    if (argc != 2) 
    {
        cout << "ERROR : program must be run with one formula in arguments (only)" << endl;
        return 1;
    }
    string formula = argv[1];
    cout << "Formula : " << formula << endl;

    Matrix res;
    if (not res.load(formula[0])) { return 1; }
    
    string op;
    Matrix mat;
    for (const char& c: formula.substr(1)) 
    {
        if (c == '+') { op = c; } 
        else if (c == '-') { op = c; } 
        else if (c == '*') { op = c; } 
        else 
        { 
            if (not mat.load(c)) { return 1; } 
            if (op == "+") { res += mat; }
            if (op == "-") { res -= mat; }
            if (op == "*") { res *= mat; }
        }
    }
    cout << "Result :" << endl 
         << res << endl;
}
