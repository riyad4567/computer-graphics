#include <iostream>
#include <cmath>
#include <fstream>
#pragma once
using namespace std;

class Vec
{
public:
  double x, y, z, w;
  Vec()
  {
    x = 0;
    y = 0;
    z = 0;
    w = 1;
  }

  Vec(double x, double y, double z, double w = 1)
  {
    this->x = x;
    this->y = y;
    this->z = z;
    this->w = w;
  }
  Vec operator+(Vec v)
  {
    Vec result;
    result.x = x + v.x;
    result.y = y + v.y;
    result.z = z + v.z;

    return result;
  }

  Vec operator-(Vec v)
  {
    Vec result;
    result.x = x - v.x;
    result.y = y - v.y;
    result.z = z - v.z;

    return result;
  }

  Vec operator*(double scalar)
  {
    Vec result;
    result.x = x * scalar;
    result.y = y * scalar;
    result.z = z * scalar;

    return result;
  }

  Vec operator/(double scalar)
  {
    Vec result;
    result.x = x / scalar;
    result.y = y / scalar;
    result.z = z / scalar;

    return result;
  }

  double getMagnitude()
  {
    return sqrt(x * x + y * y + z * z);
  }

  Vec getCrossProduct(Vec v)
  {
    Vec result;
    result.x = y * v.z - z * v.y;
    result.y = z * v.x - x * v.z;
    result.z = x * v.y - y * v.x;

    return result;
  }

  double getDotProduct(Vec v)
  {
    return x * v.x + y * v.y + z * v.z;
  }

  void normalize()
  {
    double length = getMagnitude();
    x /= length;
    y /= length;
    z /= length;
  }

  void rotateAroundAxis(Vec a, double theta)
  {
    a.normalize();

    Vec x = *this;
    Vec v1 = x * cos(theta);
    Vec v2 = (a.getCrossProduct(x) * sin(theta));
    Vec v3 = a * ((a.getDotProduct(x)) * (1 - cos(theta)));
    *this = v1 + v2 + v3;
  }
  void reset_w()
  {
    x /= w;
    y /= w;
    z /= w;
    w = 1;
  }
  Vec readVec(ifstream &fin)
  {
    double x, y, z;
    fin >> x >> y >> z;
    return Vec(x, y, z);
  }
};