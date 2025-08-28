#include "2005053_vec.cpp"
#pragma once
class Camera
{
public:
  double ex, ey, ez;
  double lx, ly, lz;
  double ux, uy, uz;
  Camera()
  {
    ex = 200;
    ey = 200;
    ez = 100;
    lx = 0;
    ly = 0;
    lz = 0;
    ux = -1;
    uy = -1;
    uz = 1;

    Vector temp(ux, uy, uz);
    temp = temp.normalize();
    setUpVector(temp);
  }
  Camera(double ex, double ey, double ez, double lx, double ly, double lz, double ux, double uy, double uz)
  {
    this->ex = ex;
    this->ey = ey;
    this->ez = ez;
    this->lx = lx;
    this->ly = ly;
    this->lz = lz;
    this->ux = ux;
    this->uy = uy;
    this->uz = uz;
    Vector temp(ux, uy, uz);
    temp = temp.normalize();
    setUpVector(temp);
  }
  Vector getLookVector()
  {
    Vector look;
    look.x = lx - ex;
    look.y = ly - ey;
    look.z = lz - ez;
    return look;
  }
  void setUpVector(Vector up)
  {
    ux = up.x;
    uy = up.y;
    uz = up.z;
  }
  Vector getLookUnitVector()
  {
    Vector look = getLookVector();
    look = look.normalize();
    return look;
  }

  Vector getRightUnitVector()
  {
    Vector look = getLookUnitVector();
    Vector up(ux, uy, uz);
    Vector right = look.getCrossProduct(up);

    right = right.normalize();
    return right;
  }

  Vector getUpUnitVector()
  {
    Vector up = Vector(ux, uy, uz);
    up = up.normalize();
    return up;
  }

  void moveCameraPositionAlongVector(Vector look, double distance)
  {
    ex += look.x * distance;
    ey += look.y * distance;
    ez += look.z * distance;
  }

  void moveLookPositionAlongVector(Vector look, double distance)
  {
    lx += look.x * distance;
    ly += look.y * distance;
    lz += look.z * distance;
  }

  void moveForwardOrBackward(double distance, bool forward = true)
  {
    Vector lookUnit = getLookUnitVector();

    if (forward)
    {
      moveCameraPositionAlongVector(lookUnit, distance);
      moveLookPositionAlongVector(lookUnit, distance);
    }
    else
    {
      moveCameraPositionAlongVector(lookUnit, -distance);
      moveLookPositionAlongVector(lookUnit, -distance);
    }
  }

  void moveLeftOrRight(double distance, bool left = true)
  {
    Vector right = getRightUnitVector();

    if (left)
    {
      moveCameraPositionAlongVector(right, -distance);
      moveLookPositionAlongVector(right, -distance);
    }
    else
    {
      moveCameraPositionAlongVector(right, distance);
      moveLookPositionAlongVector(right, distance);
    }
  }

  void moveUpOrDown(double distance, bool upDir = true)
  {
    Vector up = getUpUnitVector();

    if (upDir)
    {
      moveCameraPositionAlongVector(up, distance);
      moveLookPositionAlongVector(up, distance);
    }
    else
    {
      moveCameraPositionAlongVector(up, -distance);
      moveLookPositionAlongVector(up, -distance);
    }
  }

  void lookLeftOrRight(double angle, bool left = true)
  {
    Vector look = getLookVector();
    Vector up = Vector(ux, uy, uz);

    if (left)
    {
      look = look.rotateAroundAxis(up, angle);
    }
    else
    {
      look = look.rotateAroundAxis(up, -angle);
    }

    lx = ex + look.x;
    ly = ey + look.y;
    lz = ez + look.z;
  }

  void lookUpOrDown(double angle, bool upDir = true)
  {
    Vector look = getLookVector();
    Vector up = Vector(ux, uy, uz);
    Vector right = look.getCrossProduct(up);

    if (upDir)
    {
      look = look.rotateAroundAxis(right, angle);
      up = up.rotateAroundAxis(right, angle);
    }
    else
    {
      look = look.rotateAroundAxis(right, -angle);
      up = up.rotateAroundAxis(right, -angle);
    }

    lx = ex + look.x;
    ly = ey + look.y;
    lz = ez + look.z;

    setUpVector(up);
  }

  void tiltClockwiseOrAntiClockwise(double angle, bool clockwise = true)
  {
    Vector look = getLookVector();
    Vector up = Vector(ux, uy, uz);

    if (clockwise)
    {
      up = up.rotateAroundAxis(look, angle);
    }
    else
    {
      up = up.rotateAroundAxis(look, -angle);
    }

    setUpVector(up);
  }
  void moveUpDownSameReference(bool flag)
  {
    Vector look = getLookVector();
    double prev_dist = look.getMagnitude();

    // Move camera up along world z-axis
    float speed = 0.25;
    if (flag)
      ey += speed;
    else
      ey -= speed;
    Vector new_look = getLookVector();
    double cur_dist = new_look.getMagnitude();

    // Calculate rotation angle using cosine law (radians)
    double angle = acos(
        (prev_dist * prev_dist + cur_dist * cur_dist - speed * speed) /
        (2 * prev_dist * cur_dist));

    // Get right vector for rotation axis
    if (!flag)
    {
      angle = angle * -1;
    }
    Vector right = getRightUnitVector();

    // Rotate original look vector
    Vector rotated_look = look.rotateAroundAxis(right, -angle);
    Vector rotated_up = Vector(ux, uy, uz).rotateAroundAxis(right, -angle);

    // Update look-at point to maintain reference
    lx = ex + rotated_look.x;
    ly = ey + rotated_look.y;
    lz = ez + rotated_look.z;

    setUpVector(rotated_up);
  }
};
