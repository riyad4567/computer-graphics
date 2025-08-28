#include <iostream>
#include <fstream>
#include <cmath>
#include <stack>
#include <vector>
#include <string>
#include "vec.cpp"
#include "matrix.cpp"
#include "triangle.cpp"
#include "bitmap_image.hpp"
#include <iomanip>

using namespace std;

// g++ main.cpp -o main.exe -std=c++11
// main.exe scene.txt config.txt

void printHelp(ofstream &fout, Vec vec)
{
    fout << fixed << setprecision(7);
    fout << vec.x << " " << vec.y << " " << vec.z << endl;
}
void z_buffer_print(vector<vector<double>> z_buffer, double z_max)
{
    ofstream fout;
    fout.open("z_buffer.txt");
    for (int i = 0; i < z_buffer.size(); i++)
    {
        for (int j = 0; j < z_buffer[i].size(); j++)
        {
            if (z_buffer[i][j] < z_max)
            {
                // cout << z_buffer[i][j] << "\t";
                fout << z_buffer[i][j] << "\t";
            }
        }
        // cout << endl;
        fout << endl;
    }
    fout.close();
}

void stage2(vector<Triangle> &triangles, Vec look, Vec eye, Vec up)
{
    Matrix V = Matrix().viewMatrix(look, eye, up);
    ofstream fout;
    fout.open("stage2.txt");
    for (Triangle &tri : triangles)
    {
        tri = tri.applyTransformation(V);
        printHelp(fout, tri.p1);
        printHelp(fout, tri.p2);
        printHelp(fout, tri.p3);
        fout << endl;
    }
    fout.close();
}

void stage3(vector<Triangle> &triangles, double fovY, double aspectRatio, double near, double far)
{
    Matrix P = Matrix().projectionMatrix(fovY, aspectRatio, near, far);
    ofstream fout;
    fout.open("stage3.txt");
    for (Triangle &tri : triangles)
    {
        tri = tri.applyTransformation(P);
        tri.p1.reset_w();
        tri.p2.reset_w();
        tri.p3.reset_w();

        printHelp(fout, tri.p1);
        printHelp(fout, tri.p2);
        printHelp(fout, tri.p3);
        fout << endl;
    }
    fout.close();
}

void z_buffer_algorithm(ifstream &fin, vector<Triangle> &triangles)
{
    int screen_width, screen_height;
    fin >> screen_width >> screen_height;
    double left_limit, right_limit, bottom_limit, top_limit, z_min, z_max;
    fin >> left_limit;
    right_limit = -left_limit;
    fin >> bottom_limit;
    top_limit = -bottom_limit;
    fin >> z_min >> z_max;
    double dx = (right_limit - left_limit) / screen_width;
    double dy = (top_limit - bottom_limit) / screen_height;
    double top_y = top_limit - dy / 2;
    double left_x = left_limit + dx / 2;

    vector<vector<double>> z_buffer(screen_height, vector<double>(screen_width, z_max));

    bitmap_image image(screen_width, screen_height);
    image.set_all_channels(0, 0, 0);

    for (Triangle &tri : triangles)
    {
        tri.set_random_color();
        // Find top_scanline and bottom_scanline after necessary clipping
        double max_y = max(max(tri.p1.y, tri.p2.y), tri.p3.y);
        double min_y = min(min(tri.p1.y, tri.p2.y), tri.p3.y);

        min_y = max(min_y, bottom_limit);
        max_y = min(max_y, top_limit);

        int top_scanline = (int)((top_y - max_y) / dy);
        int bottom_scanline = (int)((top_y - min_y) / dy);

        // for row_no from top_scanline to bottom_scanline
        for (int row_no = top_scanline; row_no <= bottom_scanline; row_no++)
        {
            double scanline_y = top_y - row_no * dy;

            // Find left_intersecting_column and right_intersecting_column after necessary clipping
            Vec vertices[3] = {tri.p1, tri.p2, tri.p3};
            vector<pair<double, double>> intersecting_points;

            for (int i = 0; i < 3; i++)
            {
                Vec v1 = vertices[i];
                Vec v2 = vertices[(i + 1) % 3];

                if (v1.y == v2.y)
                {
                    if (v1.y == scanline_y)
                    {
                        intersecting_points.push_back(make_pair(v1.x, v1.z));
                        intersecting_points.push_back(make_pair(v2.x, v2.z));
                        break;
                    }
                    continue;
                }

                if ((v1.y < scanline_y && v2.y < scanline_y) || (v1.y > scanline_y && v2.y > scanline_y))
                {
                    continue;
                }

                double x = v1.x + (scanline_y - v1.y) * (v2.x - v1.x) / (v2.y - v1.y);
                double z = v1.z + (scanline_y - v1.y) * (v2.z - v1.z) / (v2.y - v1.y);
                intersecting_points.push_back(make_pair(x, z));
            }

            if (intersecting_points.size() < 2)
                continue;

            sort(intersecting_points.begin(), intersecting_points.end());

            double min_x = max(intersecting_points[0].first, left_limit);
            double max_x = min(intersecting_points[1].first, right_limit);

            int left_intersecting_column = (int)((min_x - left_x) / dx);
            int right_intersecting_column = (int)((max_x - left_x) / dx);

            double start_z = intersecting_points[0].second;
            double end_z = intersecting_points[1].second;

            // for col_no from left_intersecting_column to right_intersecting_column
            for (int col_no = left_intersecting_column; col_no <= right_intersecting_column; col_no++)
            {
                double scanline_x = left_x + col_no * dx;

                double z = start_z + (scanline_x - min_x) * (end_z - start_z) / (max_x - min_x);

                if (z >= z_min and z <= z_max)
                {
                    if (z < z_buffer[row_no][col_no])
                    {
                        z_buffer[row_no][col_no] = z;
                        image.set_pixel(col_no, row_no, tri.color.r, tri.color.g, tri.color.b);
                    }
                }
            }
        }
    }
    image.save_image("out.bmp");
    z_buffer_print(z_buffer, z_max);
}

int main(int argc, char *argv[])
{
    string scene_file = "scene.txt";
    string config_file = "config.txt";
    ifstream fin;
    ofstream fout;
    // ------------------ Stage 1 ------------------
    fin.open(scene_file);
    fout.open("stage1.txt");

    double fovY, aspectRatio, near, far;
    Vec look, eye, up, a, b, c;
    eye = Vec().readVec(fin);
    look = Vec().readVec(fin);
    up = Vec().readVec(fin);
    fin >> fovY >> aspectRatio >> near >> far;

    stack<Matrix> S;
    vector<Triangle> triangles;
    Matrix identityMat = Matrix().identity();
    S.push(identityMat);
    string command;
    while (fin >> command)
    {
        if (command == "triangle")
        {
            a = Vec().readVec(fin);
            b = Vec().readVec(fin);
            c = Vec().readVec(fin);
            Triangle tri(a, b, c);
            tri = tri.applyTransformation(S.top());
            triangles.push_back(tri);
            printHelp(fout, tri.p1);
            printHelp(fout, tri.p2);
            printHelp(fout, tri.p3);
            fout << endl;
        }
        else if (command == "rotate")
        {
            double angle;
            Vec axis;
            fin >> angle;
            axis = Vec().readVec(fin);
            Matrix m = Matrix().rotate(axis, angle);
            S.top() = S.top().matrixMultiplication(m);
            // S.push(S.top().matrixMultiplication(m));
        }
        else if (command == "scale")
        {
            double sx, sy, sz;
            fin >> sx >> sy >> sz;
            Matrix m = Matrix().scale(sx, sy, sz);
            S.top() = S.top().matrixMultiplication(m);
            // S.push(S.top().matrixMultiplication(m));
        }
        else if (command == "translate")
        {
            double tx, ty, tz;
            fin >> tx >> ty >> tz;
            Matrix m = Matrix().translate(tx, ty, tz);
            S.top() = S.top().matrixMultiplication(m);
            // S.push(S.top().matrixMultiplication(m));
        }
        else if (command == "push")
        {
            S.push(S.top());
        }
        else if (command == "pop")
        {
            S.pop();
        }
        else if (command == "end")
        {
            break;
        }
    }

    fin.close();
    fout.close();

    stage2(triangles, look, eye, up);
    stage3(triangles, fovY, aspectRatio, near, far);
    // ------------------ Stage 4 ------------------
    fin.open(config_file);
    z_buffer_algorithm(fin, triangles);
    fin.close();

    return 0;
}