#ifndef CLASSES_HPP
#define CLASSES_HPP

#include <GL/glut.h>
#include <bits/stdc++.h>
#include "2005053_vec.cpp"

using namespace std;

class Color;
class LightSource;
class PointLight;
class SpotLight;
class Ray;
class Object;
class Sphere;
class Triangle;
class GeneralQuadraticSurface;
class Floor;

#define epsilon 0.0000001

extern vector<Object *> objects;
extern vector<LightSource *> light_sources;
// extern unsigned char *textureData;
// Add these forward declarations
Color sampleTexture(double u, double v);
extern bool useTexture;
class Color
{
public:
    double r, g, b;

    Color(double r = 0, double g = 0, double b = 0) : r(r), g(g), b(b) {}

    Color operator+(Color &c)
    {
        return Color(r + c.r, g + c.g, b + c.b);
    }

    Color operator+=(const Color &c)
    {
        r += c.r, g += c.g, b += c.b;
        return *this;
    }

    Color operator*(double d)
    {
        return Color(r * d, g * d, b * d);
    }

    Color operator*(Color &c)
    {
        Color ret(r * c.r, g * c.g, b * c.b);
        return ret;
    }

    Color operator*=(double &d)
    {
        r *= d, g *= d, b *= d;
        return *this;
    }

    void clamp()
    {
        r = min(1.0, max(0.0, r));
        g = min(1.0, max(0.0, g));
        b = min(1.0, max(0.0, b));
    }

    friend Color operator*(double &d, Color &c)
    {
        return Color(c.r * d, c.g * d, c.b * d);
    }
};
// Color sampleTexture(double u, double v)
// {
//     if (!textureData || textureWidth <= 0 || textureHeight <= 0)
//     {
//         return Color(0.5, 0.5, 0.5); // Gray fallback
//     }

//     // Clamp u and v to [0,1]
//     u = std::max(0.0, std::min(1.0, u));
//     v = std::max(0.0, std::min(1.0, v));

//     // Normalized -> pixel coords
//     int pixel_x = (int)(u * (textureWidth - 1));
//     int pixel_y = (int)((1.0 - v) * (textureHeight - 1)); // Fixed syntax error here

//     // Safety clamp
//     pixel_x = std::max(0, std::min(textureWidth - 1, pixel_x));
//     pixel_y = std::max(0, std::min(textureHeight - 1, pixel_y));

//     // Compute array index
//     int index = (pixel_y * textureWidth + pixel_x) * textureChannels;
//     int max_index = textureWidth * textureHeight * textureChannels;
//     if (index < 0 || index + 2 >= max_index)
//     {
//         return Color(1.0, 0.0, 1.0); // Magenta = error
//     }

//     Color color;
//     color.r = textureData[index] / 255.0;

//     if (textureChannels >= 2)
//     {
//         color.g = textureData[index + 1] / 255.0;
//     }
//     else
//     {
//         color.g = color.r; // Grayscale
//     }

//     if (textureChannels >= 3)
//     {
//         color.b = textureData[index + 2] / 255.0;
//     }
//     else
//     {
//         color.b = color.r; // Grayscale
//     }

//     return color;
// }

class LightSource
{
public:
    Color color;
    Vector light_position;
    enum LightType
    {
        POINT,
        SPOT
    } type;

    LightSource(Vector &pos, double r, double g, double b, LightType type)
        : light_position(pos), color(r, g, b), type(type) {}

    virtual void draw() = 0;
    virtual ~LightSource() {}
};

class PointLight : public LightSource
{
public:
    PointLight(Vector &pos, double r, double g, double b)
        : LightSource(pos, r, g, b, POINT) {}

    void draw() override
    {
        glColor3f(1, 1, 0);
        glPushMatrix();
        glTranslatef(light_position.x, light_position.y, light_position.z);
        glutSolidSphere(4, 50, 50);
        glPopMatrix();
    }
};

class SpotLight : public LightSource
{
public:
    Vector light_direction;
    double cutoff_angle; // in degrees

    SpotLight(Vector &pos, double r, double g, double b, Vector &dir, double angle)
        : LightSource(pos, r, g, b, SPOT), cutoff_angle(angle)
    {
        light_direction = dir.normalize();
    }

    void draw() override
    {
        glColor3f(0, 1, 1);
        glPushMatrix();
        glTranslatef(light_position.x, light_position.y, light_position.z);
        glutSolidSphere(2, 50, 50);
        glPopMatrix();
    }
};

class Ray
{
public:
    Vector origin, dir;
    Ray(Vector start, Vector dir)
    {
        this->origin = start;
        this->dir = dir.normalize();
    }
};

class Object
{
public:
    Vector reference_point;
    Color color;
    double coEfficients[4]; // ambient,diffuse,specular,reflection
    int shine;              // exponent term of specular component

    Object(const Vector &ref = Vector(0, 0, 0))
    {
        reference_point = ref;
    }

    int get_next_reflection_object(Ray reflected_ray)
    {
        // returns the index of the nearest object that the reflected ray intersects
        int nearest_idx = -1;
        double t_min_reflection = 1e15;

        for (int k = 0; k < objects.size(); k++)
        {
            Object *o = objects[k];
            double t = o->getMinT(reflected_ray);
            if (t > 0 && t < t_min_reflection)
            {
                t_min_reflection = t;
                nearest_idx = k;
            }
        }

        return nearest_idx;
    }

    virtual void draw() = 0;
    virtual Vector getNormal(Vector &point) = 0;
    virtual Color getColorAt(Vector &point)
    {
        return color;
    }
    void setColor(double r, double g, double b)
    {
        color = Color(r, g, b);
    }

    void setShine(int shine)
    {
        this->shine = shine;
    }

    void setCoefficients(double ambient, double diffuse, double specular, double reflection)
    {
        coEfficients[0] = ambient;
        coEfficients[1] = diffuse;
        coEfficients[2] = specular;
        coEfficients[3] = reflection;
    }

    virtual void intersect(Ray &ray, Color &color, int level)
    {
        double t_intersect = getMinT(ray);
        if (level == 0 || t_intersect < 0)
            return;

        Vector intersection_point = ray.origin + ray.dir * t_intersect;
        Color object_local_color = getColorAt(intersection_point);

        // Ambient Component
        color = object_local_color * coEfficients[0];
        // color = object_local_color.multiplication(coEfficients[0]);
        // Normal at intersection point
        Vector surface_normal = getNormal(intersection_point);
        if (ray.dir.getDotProduct(surface_normal) > 0)
            surface_normal = surface_normal * (-1);

        // Both types of light sources
        for (LightSource *ls : light_sources)
        {
            Ray light_ray(ls->light_position, intersection_point - ls->light_position);

            double beta; // for spot light intensity
            if (ls->type == LightSource::SPOT)
            {
                // Continue with spot light unless the ray cast from light_position
                // to intersection_point exceeds the cutoff angle
                SpotLight *sls = (SpotLight *)ls;
                double dot = light_ray.dir.getDotProduct(sls->light_direction);
                double angle = acos(dot / (light_ray.dir.getMagnitude() *
                                           sls->light_direction.getMagnitude())) *
                               180.0 / M_PI;
                beta = fabs(angle * M_PI / 180);
                if (fabs(angle) >= sls->cutoff_angle)
                    continue;
            }

            // Check if this ray is obscured by any other object
            // i.e. if this light ray reaches any other object before the current
            // one
            double t_cur = (intersection_point - ls->light_position).getMagnitude();
            if (t_cur < epsilon)
                continue; // light source is at the intersection point

            bool obscured = false;
            for (Object *obj : objects)
            {
                double t = obj->getMinT(light_ray);
                if (t > epsilon && t + epsilon < t_cur)
                {
                    obscured = true;
                    break;
                }
            }
            if (obscured)
                continue;

            double lambert_value = max(0.0, surface_normal.getDotProduct(light_ray.dir * (-1)));

            if (lambert_value < epsilon)
                continue;

            double eps = 2;
            double spot_intensity = (ls->type == LightSource::SPOT) ? pow(cos(beta), eps) : 1.0;
            color += ls->color * coEfficients[1] * lambert_value * object_local_color * spot_intensity;

            // Specular Component
            // Find reflected ray for the light ray
            Vector R = light_ray.dir - surface_normal * 2 * light_ray.dir.getDotProduct(surface_normal);
            Ray reflected_ray(intersection_point, R);
            // Calculate Phong value using the reflected ray and the view ray
            double phong_value = max(0.0, reflected_ray.dir.getDotProduct(ray.dir * (-1)));
            color += ls->color * coEfficients[2] * pow(phong_value, shine) * object_local_color * spot_intensity;
        }

        if (level == 0)
            return;

        // Recursive Reflection
        Vector recursive = ray.dir - surface_normal * 2 * ray.dir.getDotProduct(surface_normal);
        Ray reflected_ray(intersection_point, recursive);

        reflected_ray.origin = reflected_ray.origin + reflected_ray.dir * epsilon; // To avoid self-reflection

        int next_reflection_object_idx = get_next_reflection_object(reflected_ray);
        if (next_reflection_object_idx == -1)
            return;

        Color reflected_color(0, 0, 0);
        objects[next_reflection_object_idx]->intersect(reflected_ray, reflected_color, level - 1);
        color += reflected_color * coEfficients[3];
        // color = color.addition(reflected_color.multiplication(coEfficients[3]));
        return;
    }

    virtual double getMinT(Ray ray) = 0;

    virtual ~Object() {}
};

class Floor : public Object
{
public:
    double floor_width, tile_width;

    Floor(double floor_width, double tile_width)
        : Object(Vector(-floor_width / 2.0, -floor_width / 2.0, 0.0)),
          floor_width(floor_width),
          tile_width(tile_width) {}

    void draw() override
    {
        double cur_x = -floor_width / 2.0;
        double y_start = -floor_width / 2.0;
        int tile_count = floor_width / tile_width;

        glPushMatrix();
        {
            for (int i = 0; i < tile_count; i++)
            {
                double cur_y = y_start;
                for (int j = 0; j < tile_count; j++)
                {
                    if ((i + j) % 2 == 0)
                        glColor3f(0, 0, 0);
                    else
                        glColor3f(1, 1, 1);
                    glBegin(GL_QUADS);
                    {
                        glVertex3f(cur_x, cur_y, 0.0);
                        glVertex3f(cur_x + tile_width, cur_y, 0.0);
                        glVertex3f(cur_x + tile_width, cur_y + tile_width, 0.0);
                        glVertex3f(cur_x, cur_y + tile_width, 0.0);
                    }
                    glEnd();
                    cur_y += tile_width;
                }
                cur_x += tile_width;
            }
        }
        glPopMatrix();
    }

    Vector getNormal(Vector &point) override
    {
        return Vector(0, 0, 1);
    }

    Color getColorAt(Vector &pt) override
    {
        int i = (int)((pt.x - reference_point.x) / tile_width);
        int j = (int)((pt.y - reference_point.y) / tile_width);

        if (useTexture)
        {

            double tile_x = pt.x - reference_point.x - i * tile_width;
            double tile_y = pt.y - reference_point.y - j * tile_width;

            double u = tile_x / tile_width;
            double v = tile_y / tile_width;

            u = u - floor(u);
            v = v - floor(v);

            if (u < 0)
                u += 1.0;
            if (v < 0)
                v += 1.0;

            // Clamp to [0,1] just to be safe
            u = std::max(0.0, std::min(1.0, u));
            v = std::max(0.0, std::min(1.0, v));

            Color textureColor = sampleTexture(u, v);

            return textureColor;
        }
        else
        {
            // Original checkerboard pattern (no texture)
            if ((i + j) % 2 == 0)
                return Color(0, 0, 0); // Black tiles
            return Color(1, 1, 1);     // White tiles
        }
    }
    double getMinT(Ray ray) override
    {
        Vector normal = getNormal(reference_point);
        double denom = normal.getDotProduct(ray.dir);
        if (fabs(denom) < epsilon)
            return -1.0;
        double t = -(normal.getDotProduct(ray.origin) - normal.getDotProduct(reference_point)) / denom;

        Vector intersection_point = ray.origin + ray.dir * t;
        if (intersection_point.x < reference_point.x || intersection_point.x > reference_point.x + floor_width)
            return -1.0;
        if (intersection_point.y < reference_point.y || intersection_point.y > reference_point.y + floor_width)
            return -1.0;

        return t;
    }
};

class Sphere : public Object
{
public:
    double radius;

    Sphere(Vector &center, double radius)
        : Object(center), radius(radius) {}

    void draw() override
    {
        glColor3f(color.r, color.g, color.b);
        glPushMatrix();
        glTranslatef(reference_point.x, reference_point.y, reference_point.z);
        glutSolidSphere(radius, 50, 50);
        glPopMatrix();
    }

    Vector getNormal(Vector &point) override
    {
        Vector normal = (point - reference_point).normalize();
        return normal;
    }

    double getMinT(Ray ray) override
    {
        Vector center_to_ray_origin = ray.origin - reference_point;

        // ray : the ray from eye/light source to the object
        double a = 1.0;
        double b = 2 * ray.dir.getDotProduct(center_to_ray_origin);
        double c = center_to_ray_origin.getDotProduct(center_to_ray_origin) - radius * radius;

        double discriminant = b * b - 4 * a * c;
        if (discriminant < 0)
            return -1.0;

        double t_minus = (-b - sqrt(discriminant)) / (2 * a);
        double t_plus = (-b + sqrt(discriminant)) / (2 * a);

        if (t_minus < 0 && t_plus < 0)
            return -1.0;
        if (t_minus < 0)
            return t_plus;
        if (t_plus < 0)
            return t_minus;
        return min(t_minus, t_plus);
    }
};
double determinant(double a[3][3])
{
    double ans = 0;
    for (int i = 0; i < 3; i++)
    {
        ans += a[0][i] * (a[1][(i + 1) % 3] * a[2][(i + 2) % 3] - a[1][(i + 2) % 3] * a[2][(i + 1) % 3]);
    }
    return ans;
}
class Triangle : public Object
{
public:
    Vector a, b, c;
    Triangle(Vector a, Vector b, Vector c)
        : a(a), b(b), c(c) {}

    void draw() override
    {
        glColor3f(color.r, color.g, color.b);
        glBegin(GL_TRIANGLES);
        {
            glVertex3f(a.x, a.y, a.z);
            glVertex3f(b.x, b.y, b.z);
            glVertex3f(c.x, c.y, c.z);
        }
        glEnd();
    }

    Vector getNormal(Vector &point) override
    {
        Vector normal = (b - a).getCrossProduct(c - a);
        normal = normal.normalize();
        return normal;
    }

    double getMinT(Ray ray) override
    {
        double beta_matrix[3][3] = {{a.x - ray.origin.x, a.x - c.x, ray.dir.x},
                                    {a.y - ray.origin.y, a.y - c.y, ray.dir.y},
                                    {a.z - ray.origin.z, a.z - c.z, ray.dir.z}};

        double gamma_matrix[3][3] = {{a.x - b.x, a.x - ray.origin.x, ray.dir.x},
                                     {a.y - b.y, a.y - ray.origin.y, ray.dir.y},
                                     {a.z - b.z, a.z - ray.origin.z, ray.dir.z}};

        double t_matrix[3][3] = {{a.x - b.x, a.x - c.x, a.x - ray.origin.x},
                                 {a.y - b.y, a.y - c.y, a.y - ray.origin.y},
                                 {a.z - b.z, a.z - c.z, a.z - ray.origin.z}};

        double A_matrix[3][3] = {{a.x - b.x, a.x - c.x, ray.dir.x},
                                 {a.y - b.y, a.y - c.y, ray.dir.y},
                                 {a.z - b.z, a.z - c.z, ray.dir.z}};

        double A_det = determinant(A_matrix);
        double beta = determinant(beta_matrix) / A_det;
        double gamma = determinant(gamma_matrix) / A_det;
        double t = determinant(t_matrix) / A_det;

        if (beta + gamma < 1 && beta > 0 && gamma > 0 && t > 0)
            return t;
        return -1.0;
    }
};
class BoundingBox
{
public:
    Vector cubeReferencePoint;
    double cubeHeight, cubeWidth, cubeLength;
    BoundingBox(Vector &ref, double l, double w, double h)
        : cubeReferencePoint(ref), cubeHeight(h), cubeWidth(w), cubeLength(l) {}

    BoundingBox()
    {
        cubeReferencePoint = Vector(0, 0, 0);
        cubeHeight = 0;
        cubeWidth = 0;
        cubeLength = 0;
    }

    bool isInside(Vector point)
    {
        if (cubeLength != 0 && (point.x < cubeReferencePoint.x || point.x > cubeReferencePoint.x + cubeLength))
        {
            return false;
        }
        if (cubeWidth != 0 && (point.y < cubeReferencePoint.y || point.y > cubeReferencePoint.y + cubeWidth))
        {
            return false;
        }
        if (cubeHeight != 0 && (point.z < cubeReferencePoint.z || point.z > cubeReferencePoint.z + cubeHeight))
        {
            return false;
        }

        return true;
    }
};

class GeneralQuadraticSurface : public Object
{
    // Ax^2 + By^2 + Cz^2 + Dxy + Eyz + Fzx + Gx + Hy + Iz + J = 0
public:
    double A, B, C, D, E, F, G, H, I, J;
    BoundingBox boundingBox;
    // double length, width, height;

    GeneralQuadraticSurface(double A, double B, double C, double D, double E,
                            double F, double G, double H, double I, double J,
                            Vector &ref, BoundingBox &boundingBox)
        : Object(ref),
          A(A), B(B), C(C), D(D), E(E), F(F), G(G), H(H), I(I), J(J), boundingBox(boundingBox) {}

    void draw() override {}

    Vector getNormal(Vector &intersectionPoint) override
    {
        double dx = 2 * A * intersectionPoint.x + D * intersectionPoint.y + F * intersectionPoint.z + G;
        double dy = 2 * B * intersectionPoint.y + D * intersectionPoint.x + E * intersectionPoint.z + H;
        double dz = 2 * C * intersectionPoint.z + E * intersectionPoint.y + F * intersectionPoint.x + I;
        Vector normal = Vector(dx, dy, dz).normalize();
        return normal;
    }

    double getMinT(Ray ray) override
    {

        double a = A * ray.dir.x * ray.dir.x + B * ray.dir.y * ray.dir.y +
                   C * ray.dir.z * ray.dir.z + D * ray.dir.x * ray.dir.y +
                   E * ray.dir.y * ray.dir.z + F * ray.dir.z * ray.dir.x;
        double b = 2 * A * ray.origin.x * ray.dir.x +
                   2 * B * ray.origin.y * ray.dir.y +
                   2 * C * ray.origin.z * ray.dir.z +
                   D * (ray.origin.x * ray.dir.y + ray.origin.y * ray.dir.x) +
                   E * (ray.origin.y * ray.dir.z + ray.origin.z * ray.dir.y) +
                   F * (ray.origin.z * ray.dir.x + ray.origin.x * ray.dir.z) +
                   G * ray.dir.x + H * ray.dir.y + I * ray.dir.z;
        double c =
            A * ray.origin.x * ray.origin.x + B * ray.origin.y * ray.origin.y +
            C * ray.origin.z * ray.origin.z + D * ray.origin.x * ray.origin.y +
            E * ray.origin.y * ray.origin.z + F * ray.origin.z * ray.origin.x +
            G * ray.origin.x + H * ray.origin.y + I * ray.origin.z + J;

        double discriminant = b * b - 4 * a * c;
        if (discriminant < 0)
            return -1.0;
        double t1 = (-b - sqrt(discriminant)) / (2 * a);
        double t2 = (-b + sqrt(discriminant)) / (2 * a);
        if (t1 < 0 && t2 < 0)
            return -1;
        if (t1 > t2)
        {
            double temp = t1;
            t1 = t2;
            t2 = temp;
        }

        Vector intersectionPoint1 = ray.origin + ray.dir * t1;
        Vector intersectionPoint2 = ray.origin + ray.dir * t2;

        // Check the closer intersection first (smaller t)
        if (t1 > 0 && boundingBox.isInside(intersectionPoint1))
            return t1;
        if (t2 > 0 && boundingBox.isInside(intersectionPoint2))
            return t2;

        return -1;
    }
};

#endif