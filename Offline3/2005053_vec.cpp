#include <cmath>
// #include <bits/stdc++.h>
#pragma once
class Vector
{
public:
  double x, y, z;

  Vector()
  {
    x = 0;
    y = 0;
    z = 0;
  }

  Vector(double x, double y, double z)
  {
    this->x = x;
    this->y = y;
    this->z = z;
  }

  // overloaded operators
  Vector operator+(Vector v)
  {
    Vector result;
    result.x = x + v.x;
    result.y = y + v.y;
    result.z = z + v.z;

    return result;
  }

  Vector operator-(Vector v)
  {
    Vector result;
    result.x = x - v.x;
    result.y = y - v.y;
    result.z = z - v.z;

    return result;
  }

  Vector operator*(double scalar)
  {
    Vector result;
    result.x = x * scalar;
    result.y = y * scalar;
    result.z = z * scalar;

    return result;
  }

  Vector operator/(double scalar)
  {
    Vector result;
    result.x = x / scalar;
    result.y = y / scalar;
    result.z = z / scalar;

    return result;
  }

  // methods
  double getMagnitude()
  {
    return sqrt(x * x + y * y + z * z);
  }

  Vector getCrossProduct(Vector v)
  {
    Vector result;
    result.x = y * v.z - z * v.y;
    result.y = z * v.x - x * v.z;
    result.z = x * v.y - y * v.x;

    return result;
  }

  double getDotProduct(Vector v)
  {
    return x * v.x + y * v.y + z * v.z;
  }

  Vector normalize()
  {
    double magnitude = sqrt(x * x + y * y + z * z);
    Vector result;
    result.x = x / magnitude;
    result.y = y / magnitude;
    result.z = z / magnitude;
    return result;
  }

  Vector rotateAroundAxis(Vector axis, double theta)
  {
    axis = axis.normalize();

    Vector x = *this;
    Vector v1 = x * cos(theta);                                      // xcos(theta)
    Vector v2 = (axis.getCrossProduct(x) * sin(theta));              // (a x x)sin(theta)
    Vector v3 = axis * ((axis.getDotProduct(x)) * (1 - cos(theta))); // a(a . x)(1 - cos(theta))

    return v1 + v2 + v3;
  }
  double distance(Vector p)
  {
    return sqrt((x - p.x) * (x - p.x) + (y - p.y) * (y - p.y) + (z - p.y) * (z - p.y));
  }
};