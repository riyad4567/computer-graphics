#include <GL/glut.h>
#include <chrono>
#include <cmath>

const float PI = acos(-1.0);
const float CLOCK_RADIUS = 0.7f; // Change this value to any size you want (smaller than 1.0)

void drawHand(float angleDeg, float lengthFactor, float width, float r, float g, float b)
{
    glPushMatrix();
    glRotatef(-angleDeg, 0.0f, 0.0f, 1.0f);
    glColor3f(r, g, b);
    glLineWidth(width);
    glBegin(GL_LINES);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(0.0f, CLOCK_RADIUS * lengthFactor);
    glEnd();
    glPopMatrix();
}

void drawClockFace()
{
    // Draw outer circle (thicker border)
    glColor3f(0.8f, 0.8f, 0.8f); // Light gray outer circle
    glLineWidth(4.0f);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 100; ++i) {
        float angle = 2.0f * PI * i / 100;
        glVertex2f(CLOCK_RADIUS * sin(angle), CLOCK_RADIUS * cos(angle));
    }
    glEnd();

    // Draw inner clock face markers
    glColor3f(1.0, 1.0, 1.0);
    glLineWidth(2.0f);
    for (int i = 0; i < 60; ++i)
    {
        float angle = i * 6.0f * PI / 180.0f;
        float x1 = CLOCK_RADIUS * sin(angle);
        float y1 = CLOCK_RADIUS * cos(angle);
        float scale = (i % 5 == 0) ? 0.1f : 0.05f;
        float x2 = (CLOCK_RADIUS - scale) * sin(angle);
        float y2 = (CLOCK_RADIUS - scale) * cos(angle);

        glBegin(GL_LINES);
        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
        glEnd();
    }
}

void drawSquareMarker(float angleDeg, float size, float r, float g, float b)
{
    float angleRad = angleDeg * PI / 180.0f;
    // Position at the edge of the smaller clock face
    float x = CLOCK_RADIUS * sin(angleRad);
    float y = CLOCK_RADIUS * cos(angleRad);

    glColor3f(r, g, b);
    glBegin(GL_QUADS);
    // Offset the square so its center is at (x,y)
    glVertex2f(x - size, y - size);
    glVertex2f(x + size, y - size);
    glVertex2f(x + size, y + size);
    glVertex2f(x - size, y + size);
    glEnd();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    using namespace std::chrono;
    auto now = system_clock::now();
    auto time = system_clock::to_time_t(now);
    auto ms = duration_cast<milliseconds>(now.time_since_epoch()) % 1000;
    tm *local = localtime(&time);

    // Get discrete values (no fractional parts)
    int second = local->tm_sec;
    int minute = local->tm_min;  // Discrete minutes
    int hour = local->tm_hour % 12;  // Discrete hours

    // Calculate angles
    float angleSecond = 6.0f * (second + ms.count() / 1000.0f);  // Smooth seconds
    float angleMinute = 6.0f * minute;  // Discrete minutes (ticks every minute)
    float angleHour = 30.0f * hour + minute / 2.0f;  // Discrete hours but with slight minute adjustment

    drawClockFace();

    // Draw the hands
    drawHand(angleHour, 0.5f, 6.0f, 1.0f, 1.0f, 1.0f);    // Hour hand (discrete)
    drawHand(angleMinute, 0.75f, 4.0f, 1.0f, 1.0f, 1.0f); // Minute hand (discrete)
    drawHand(angleSecond, 0.9f, 2.0f, 1.0f, 0.0f, 0.0f);  // Second hand (smooth)

    // Draw floating square markers exactly on the clock perimeter
    float size = 0.03f;

    drawSquareMarker(angleHour, size, 1.0f, 1.0f, 1.0f);   // Hour
    drawSquareMarker(angleMinute, size, 1.0f, 1.0f, 1.0f); // Minute
    drawSquareMarker(angleSecond, size, 1.0f, 0.0f, 0.0f); // Second

    // Draw center point
    glColor3f(1.0f, 1.0f, 1.0f);
    glPointSize(6.0f);
    glBegin(GL_POINTS);
    glVertex2f(0.0f, 0.0f);
    glEnd();

    glutSwapBuffers();
}

void timer(int)
{
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0); // ~60 FPS for smooth second hand
}

void init()
{
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1.2, 1.2, -1.2, 1.2);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(600, 600);
    glutCreateWindow("Analog Clock with Smaller Radius");

    init();
    glutDisplayFunc(display);
    glutTimerFunc(0, timer, 0);
    glutMainLoop();
    return 0;
}