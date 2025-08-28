#include <iostream>
#include <fstream>
#include <cmath>
#include "vec.cpp"
#pragma once

class Matrix
{
private:
    double mat[4][4] = {0.0};

public:
    Matrix() {};

    Matrix(double mat[4][4])
    {
        for (int i = 0; i < 4; i++)
        {
            for (int j = 0; j < 4; j++)
            {
                this->mat[i][j] = mat[i][j];
            }
        }
    }
    Matrix identity()
    {
        Matrix res;
        for (int i = 0; i < 4; i++)
        {
            res.mat[i][i] = 1;
        }
        return res;
    }

    Matrix matrixMultiplication(Matrix m)
    {
        Matrix res;
        for (int i = 0; i < 4; i++)
        {
            for (int k = 0; k < 4; k++)
            {
                for (int j = 0; j < 4; j++)
                {
                    res.mat[i][j] += mat[i][k] * m.mat[k][j];
                }
            }
        }
        return res;
    }

    Vec operator*(Vec &vec)
    {
        double res[4] = {0.0};
        double v[4] = {vec.x, vec.y, vec.z, vec.w};

        for (int i = 0; i < 4; i++)
        {
            for (int j = 0; j < 4; j++)
            {
                res[i] += mat[i][j] * v[j];
            }
        }

        return Vec(res[0], res[1], res[2], res[3]);
    }

    Matrix translate(double tx, double ty, double tz)
    {
        Matrix res = identity();
        res.mat[0][3] = tx;
        res.mat[1][3] = ty;
        res.mat[2][3] = tz;
        return res;
    }

    Matrix scale(double sx, double sy, double sz)
    {
        Matrix result = identity();
        result.mat[0][0] = sx;
        result.mat[1][1] = sy;
        result.mat[2][2] = sz;
        return result;
    }

    Matrix rotate(Vec axis, double angle)
    {
        axis.normalize();

        angle = angle * M_PI / 180.0;

        Vec i(1, 0, 0);
        Vec j(0, 1, 0);
        Vec k(0, 0, 1);

        i.rotateAroundAxis(axis, angle);
        j.rotateAroundAxis(axis, angle);
        k.rotateAroundAxis(axis, angle);

        Matrix result;
        result.mat[0][0] = i.x;
        result.mat[1][0] = i.y;
        result.mat[2][0] = i.z;

        result.mat[0][1] = j.x;
        result.mat[1][1] = j.y;
        result.mat[2][1] = j.z;

        result.mat[0][2] = k.x;
        result.mat[1][2] = k.y;
        result.mat[2][2] = k.z;

        result.mat[3][3] = 1;
        return result;
    }
    Matrix viewMatrix(Vec look, Vec eye, Vec up)
    {
        Vec l = look - eye;
        l.normalize();
        Vec r = l.getCrossProduct(up);
        r.normalize();
        Vec u = r.getCrossProduct(l);

        Matrix T = translate(-eye.x, -eye.y, -eye.z);
        Matrix R;

        R.mat[0][0] = r.x;
        R.mat[0][1] = r.y;
        R.mat[0][2] = r.z;

        R.mat[1][0] = u.x;
        R.mat[1][1] = u.y;
        R.mat[1][2] = u.z;

        R.mat[2][0] = -l.x;
        R.mat[2][1] = -l.y;
        R.mat[2][2] = -l.z;

        R.mat[3][3] = 1;
        
        Matrix V = R.matrixMultiplication(T);
        return V;
    }
    Matrix projectionMatrix(double fovY, double aspectRatio, double near, double far)
    {
        double fovX = fovY * aspectRatio;
        double t = near * tan(fovY / 2 * M_PI / 180);
        double r = near * tan(fovX / 2 * M_PI / 180);
        Matrix result;

        result.mat[0][0] = near / r;
        result.mat[1][1] = near / t;
        result.mat[2][2] = -(far + near) / (far - near);
        result.mat[2][3] = -(2 * far * near) / (far - near);
        result.mat[3][2] = -1;

        return result;
    }
};