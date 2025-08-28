#include <iostream>
#include <fstream>
#include <random>
#include "vec.cpp"
#include "matrix.cpp"

class Color
{
public:
    int r, g, b;
    Color()
    {
        r = 0;
        g = 0;
        b = 0;
    }
};
class Triangle
{
public:
    Vec p1, p2, p3;
    Color color;
    Triangle() {}

    Triangle(Vec a, Vec b, Vec c)
    {
        this->p1 = a;
        this->p2 = b;
        this->p3 = c;
    }
    int get_random()
    {
        static std::random_device rd;
        static std::mt19937 gen(rd());
        static std::uniform_int_distribution<> dis(0, 255);
        return dis(gen);
    }

    void set_random_color()
    {
        this->color.r = get_random();
        this->color.g = get_random();
        this->color.b = get_random();
    }
    Triangle applyTransformation(Matrix &mat)
    {
        Triangle res;
        res.p1 = mat * p1;
        res.p2 = mat * p2;
        res.p3 = mat * p3;
        return res;
    }
};