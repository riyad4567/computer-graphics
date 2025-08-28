#include <GL/freeglut.h>
#include <GL/glut.h>
#include <bits/stdc++.h>
#include "2005053_classes.hpp"
#include "bitmap_image.hpp"
#include "2005053_camera.cpp"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
using namespace std;

// g++ 2005053_main.cpp -o main.exe -lfreeglut -lopengl32 -lglu32
// main.exe

// g++ 2005053_main.cpp -o demo -lglut -lGLU -lGL
// ./demo
// Camera camera;
// Camera camera(100, 100, 50, 0, 0, 0, 0, 0, 1);

double step = 1;
double rotation_angle = 0.025;
int reflection_depth;
int image_width, image_height;
double view_angle = 80; // in degrees
double far_plane_distance = 500.0;
int captured_images;
string output_file;

unsigned char *textureData = nullptr;
int textureWidth = 0;
int textureHeight = 0;
int textureChannels = 3;
bool useTexture = false;

Camera camera(125, -125, 125, 0, 0, 0, 0, 0, 1);
vector<Object *> objects;
vector<LightSource *> light_sources;

void loadTexture(const string &filename)
{
    textureData = stbi_load(filename.c_str(), &textureWidth, &textureHeight, &textureChannels, 3);

    if (!textureData)
    {
        cerr << "Failed to load texture: " << filename << endl;
        cerr << "stb_image error: " << stbi_failure_reason() << endl;
        useTexture = false;
        return;
    }

    textureChannels = 3;

    cout << "Texture loaded successfully: " << filename << endl;
    cout << "Dimensions: " << textureWidth << "x" << textureHeight << endl;
}

Color sampleTexture(double u, double v)
{
    if (!textureData || textureWidth <= 0 || textureHeight <= 0)
    {
        return Color(0.5, 0.5, 0.5); // Gray fallback
    }

    // Clamp u and v to [0,1]
    u = max(0.0, min(1.0, u));
    v = max(0.0, min(1.0, v));

    // Normalized -> pixel coords
    int pixel_x = (int)(u * (textureWidth - 1));
    int pixel_y = (int)((1.0 - v) * (textureHeight - 1)); // Fixed syntax error here

    // Safety clamp
    pixel_x = max(0, min(textureWidth - 1, pixel_x));
    pixel_y = max(0, min(textureHeight - 1, pixel_y));

    // Compute array index
    int index = (pixel_y * textureWidth + pixel_x) * textureChannels;
    int max_index = textureWidth * textureHeight * textureChannels;
    if (index < 0 || index + 2 >= max_index)
    {
        return Color(1.0, 0.0, 1.0); // Magenta = error
    }

    Color color;
    color.r = textureData[index] / 255.0;

    if (textureChannels >= 2)
    {
        color.g = textureData[index + 1] / 255.0;
    }
    else
    {
        color.g = color.r; // Grayscale
    }

    if (textureChannels >= 3)
    {
        color.b = textureData[index + 2] / 255.0;
    }
    else
    {
        color.b = color.r; // Grayscale
    }

    return color;
}

void capture()
{
    bitmap_image image(image_width, image_height);
    image.set_all_channels(0, 0, 0);
    output_file = "Output_1" + to_string(++captured_images) + ".bmp";

    // plane_distance is the distance from the camera to the image plane
    double plane_distance = 1.0;
    double window_height = 2 * tan(view_angle * M_PI / 360.0) * plane_distance;
    double window_width = window_height;
    Vector look = camera.getLookUnitVector();
    Vector up = camera.getUpUnitVector();
    Vector right = camera.getRightUnitVector();

    Vector pos = Vector(camera.ex, camera.ey, camera.ez);
    Vector top_left = pos + look * plane_distance - right * (window_width / 2.0) + up * (window_height / 2.0);
    double du = window_width / image_width;
    double dv = window_height / image_height;

    top_left = top_left + right * (du / 2.0) - up * (dv / 2.0);

    for (int i = 0; i < image_width; i++)
    {
        for (int j = 0; j < image_height; j++)
        {
            // Calculate current pixel
            Vector cur_pixel = top_left + right * (i * du) - up * (j * dv);

            // Cast ray from eye to pixel
            Ray ray(cur_pixel, cur_pixel - pos);

            int nearest_idx = -1;
            double t_min = 1e15;
            for (int k = 0; k < objects.size(); k++)
            {
                Object *o = objects[k];
                double t = o->getMinT(ray);
                if (t > 0 && t < t_min)
                {
                    t_min = t;
                    nearest_idx = k;
                }
            }

            if (nearest_idx == -1)
                continue;
            double dist = look.getDotProduct(ray.dir * t_min);
            if (dist > far_plane_distance)
                continue;
            Color color(0, 0, 0);
            objects[nearest_idx]->intersect(ray, color, reflection_depth);
            color.clamp();

            image.set_pixel(i, j, 255 * color.r, 255 * color.g, 255 * color.b);
        }
    }
    image.save_image(output_file);
    cout << "Image has been saved " << output_file << endl;
}

void free_memory()
{
    for (Object *object : objects)
        delete object;
    objects.clear();

    for (LightSource *light : light_sources)
        delete light;
    light_sources.clear();

    if (textureData)
    {
        stbi_image_free(textureData); // Use stb_image's free function
        textureData = nullptr;
    }
}
void load_data()
{
    ifstream file;
    file.open("scene.txt");
    if (!file.is_open())
    {
        cerr << "Error: File not found" << endl;
        return;
    }

    int pixel, num_objects;
    file >> reflection_depth >> pixel >> num_objects;
    image_width = image_height = pixel;

    for (int i = 0; i < num_objects; i++)
    {
        string type;
        file >> type;
        Object *temp;
        if (type == "sphere")
        {
            double x, y, z, radius;
            file >> x >> y >> z >> radius;
            Vector center(x, y, z);
            temp = new Sphere(center, radius);
        }
        else if (type == "triangle")
        {
            double x1, y1, z1, x2, y2, z2, x3, y3, z3;
            file >> x1 >> y1 >> z1 >> x2 >> y2 >> z2 >> x3 >> y3 >> z3;
            Vector p1(x1, y1, z1), p2(x2, y2, z2), p3(x3, y3, z3);
            temp = new Triangle(p1, p2, p3);
        }
        else if (type == "general")
        {
            double A, B, C, D, E, F, G, H, I, J;
            file >> A >> B >> C >> D >> E >> F >> G >> H >> I >> J;
            double x, y, z;
            file >> x >> y >> z;
            double length, width, height;
            file >> length >> width >> height;
            BoundingBox boundingBox;
            Vector reference_point(x, y, z);
            boundingBox = BoundingBox(reference_point, length, width, height);
            temp = new GeneralQuadraticSurface(A, B, C, D, E, F, G, H, I, J, reference_point, boundingBox);
        }
        else
        {
            cerr << "Error reading file: Unknown object type" << endl;
            return;
        }
        double r, g, b;
        file >> r >> g >> b;
        double ambient, diffuse, specular, reflection;
        file >> ambient >> diffuse >> specular >> reflection;
        int shine;
        file >> shine;
        temp->setColor(r, g, b);
        temp->setCoefficients(ambient, diffuse, specular, reflection);
        temp->setShine(shine);
        objects.push_back(temp);
    }

    Object *floor = new Floor(1000, 20);
    floor->setCoefficients(0.4, 0.2, 0.2, 0.2);
    floor->setShine(1);
    objects.push_back(floor);
    loadTexture("texture1.jpg");

    int num_point_lights;
    file >> num_point_lights;
    for (int i = 0; i < num_point_lights; i++)
    {
        double x, y, z;
        file >> x >> y >> z;
        double r, g, b;
        file >> r >> g >> b;
        Vector position(x, y, z);
        LightSource *pl = new PointLight(position, r, g, b);
        light_sources.push_back(pl);
    }

    // Spot Light Sources
    int num_spot_lights;
    file >> num_spot_lights;
    for (int i = 0; i < num_spot_lights; i++)
    {
        double x, y, z;
        file >> x >> y >> z;
        double r, g, b;
        file >> r >> g >> b;
        Vector position(x, y, z);
        double direction_x, direction_y, direction_z;
        file >> direction_x >> direction_y >> direction_z;
        double angle;
        file >> angle;
        Vector direction(direction_x, direction_y, direction_z);
        LightSource *sl = new SpotLight(position, r, g, b, direction, angle);
        light_sources.push_back(sl);
    }

    file.close();
}
void init()
{
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    load_data();

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(view_angle, 1.0, 1.0, far_plane_distance);
}
void display()
{
    glEnable(GL_DEPTH_TEST);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(camera.ex, camera.ey, camera.ez, camera.lx, camera.ly, camera.lz,
              camera.ux, camera.uy, camera.uz);

    for (Object *obj : objects)
        obj->draw();
    // for (LightSource *light : light_sources) light->draw();
    glutSwapBuffers();
}

void idle() { glutPostRedisplay(); }

void keyboardListener(unsigned char key, int x, int y)
{
    switch (key)
    {
    case '1':
        camera.lookLeftOrRight(rotation_angle, true);
        break;
    case '2':
        camera.lookLeftOrRight(rotation_angle, false);
        break;
    case '3':
        camera.lookUpOrDown(rotation_angle, true);
        break;
    case '4':
        camera.lookUpOrDown(rotation_angle, false);
        break;
    case '5':
        camera.tiltClockwiseOrAntiClockwise(rotation_angle, true);
        break;
    case '6':
        camera.tiltClockwiseOrAntiClockwise(rotation_angle, false);
        break;
    case '0':
        capture();
        break;
    case 't':
    case 'T':
        useTexture = !useTexture;
        cout << "Texture mode: " << (useTexture ? "ON" : "OFF") << endl;
        break;
    case ' ':
        exit(0);
        break;
    default:
        break;
    }
}

void keyboardSpecialListener(int key, int x, int y)
{
    switch (key)
    {
    case GLUT_KEY_UP:
        camera.moveForwardOrBackward(step, true);
        break;
    case GLUT_KEY_DOWN:
        camera.moveForwardOrBackward(step, false);
        break;
    case GLUT_KEY_LEFT:
        camera.moveLeftOrRight(step, true);
        break;
    case GLUT_KEY_RIGHT:
        camera.moveLeftOrRight(step, false);
        break;
    case GLUT_KEY_PAGE_UP:
        camera.moveUpOrDown(step, true);
        break;
    case GLUT_KEY_PAGE_DOWN:
        camera.moveUpOrDown(step, false);
        break;
    default:
        break;
    }
}

int main(int argc, char **argv)
{

    glutInit(&argc, argv);
    glutInitWindowSize(800, 800);
    glutInitWindowPosition(300, 10);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH | GLUT_MULTISAMPLE);
    glutCreateWindow("Ray Tracing");
    glutDisplayFunc(display);
    glutSpecialFunc(keyboardSpecialListener);
    glutKeyboardFunc(keyboardListener);
    glutIdleFunc(idle);
    init();
    glutCloseFunc(free_memory);

    glutMainLoop();

    return 0;
}