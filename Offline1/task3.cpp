#include "camera.cpp"
#include "vec.cpp"
#include <GL/glut.h>
#include <cmath>
#include <stdlib.h>
#include <time.h>
#include <iostream>
#define GRAVITY -9.8f
#define RESTITUTION 0.75f
#define VELOCITY_THRESHOLD 0.05f
#define BALL_RADIUS 0.25f
#define PI (2 * acos(0.0))

double step = 0.5;
double rotation_angle = 0.05;

Camera camera(10.0f, 8.0f, 10.0f, 0, 0, 0, 0, 1, 0);

const float BOX_WIDTH = 9.0f;  // X dimension (width)
const float BOX_HEIGHT = 6.5f; // Y dimension (height)
const float BOX_LENGTH = 9.0f; // Z dimension (length)
const float FLOOR_Y = -BOX_HEIGHT / 2;

Vec ballPos = {0.0f, 0.0f, 0.0f};
Vec ballVel = {0.0f, 0.0f, 0.0f};
Vec ballRotAxis = {0.0f, 0.0f, 0.0f};
float ballRotAngle = 0.0f;
float initialSpeed = 5.0f;
int simulating = 0;
int showVelocityArrow = 0;
int lastTimeMs = 0;

void init()
{
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60, 1.0, 1.0, 500.0);
    glMatrixMode(GL_MODELVIEW);
    lastTimeMs = glutGet(GLUT_ELAPSED_TIME);
    srand(time(NULL));
}

void drawCheckerboardFloor()
{
    bool colorToggle = true;
    float tileSize = BOX_WIDTH / 16.0f;

    float halfWidth = BOX_WIDTH / 2;
    float halfLength = BOX_LENGTH / 2;

    glBegin(GL_QUADS);
    for (float x = -halfWidth; x < halfWidth; x += tileSize)
    {
        for (float z = -halfLength; z < halfLength; z += tileSize)
        {
            if (colorToggle)
                glColor3f(0.9f, 0.9f, 0.9f); // White
            else
                glColor3f(0.2f, 0.2f, 0.2f); // Black

            glVertex3f(x, FLOOR_Y, z);
            glVertex3f(x + tileSize, FLOOR_Y, z);
            glVertex3f(x + tileSize, FLOOR_Y, z + tileSize);
            glVertex3f(x, FLOOR_Y, z + tileSize);

            colorToggle = !colorToggle;
        }
        colorToggle = !colorToggle;
    }
    glEnd();
}

void drawBoxWalls()
{
    float halfWidth = BOX_WIDTH / 2;
    float halfHeight = BOX_HEIGHT / 2;
    float halfLength = BOX_LENGTH / 2;
    float offset = 0.2f;

    // Left wall (red)
    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex3f(-halfWidth, FLOOR_Y, -halfLength);
    glVertex3f(-halfWidth, halfHeight, -halfLength);
    glVertex3f(-halfWidth, halfHeight, halfLength);
    glVertex3f(-halfWidth, FLOOR_Y, halfLength);
    glEnd();

    // Right wall (green)
    glColor3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex3f(halfWidth, FLOOR_Y, -halfLength);
    glVertex3f(halfWidth, halfHeight, -halfLength);
    glVertex3f(halfWidth, halfHeight, halfLength);
    glVertex3f(halfWidth, FLOOR_Y, halfLength);
    glEnd();

    // Back wall (yellow)
    glColor3f(1.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex3f(-halfWidth, FLOOR_Y, -halfLength);
    glVertex3f(-halfWidth, halfHeight, -halfLength);
    glVertex3f(halfWidth, halfHeight, -halfLength);
    glVertex3f(halfWidth, FLOOR_Y, -halfLength);
    glEnd();

    // Front wall (cyan) - shifted right
    glColor3f(0.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex3f(-halfWidth + offset, FLOOR_Y, halfLength);
    glVertex3f(-halfWidth + offset, halfHeight, halfLength);
    glVertex3f(halfWidth, halfHeight, halfLength);
    glVertex3f(halfWidth, FLOOR_Y, halfLength);
    glEnd();

    // Ceiling (purple-Blue)
    glColor3f(0.6f, 0.6f, 1.0f);
    glBegin(GL_QUADS);
    glVertex3f(-halfWidth, halfHeight, -halfLength);
    glVertex3f(-halfWidth, halfHeight, halfLength);
    glVertex3f(halfWidth, halfHeight, halfLength);
    glVertex3f(halfWidth, halfHeight, -halfLength);
    glEnd();
}

void drawStripedBall()
{
    //  ---------------------//
    GLUquadric *quad = gluNewQuadric();
    glPushMatrix();
    glTranslatef(ballPos.x, ballPos.y, ballPos.z);
    glRotatef(ballRotAngle, ballRotAxis.x, ballRotAxis.y, ballRotAxis.z);
    //  ------------------//
    int slices = 40, stacks = 16;
    glShadeModel(GL_FLAT);
    for (int i = 0; i < stacks; ++i)
    {
        float lat0 = PI * (-0.5 + (float)i / stacks);
        float lat1 = PI * (-0.5 + (float)(i + 1) / stacks);
        float z0 = sin(lat0), zr0 = cos(lat0);
        float z1 = sin(lat1), zr1 = cos(lat1);

        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= slices; ++j)
        {
            float lng = 2 * PI * (float)(j) / slices;
            float x = cos(lng), y = sin(lng);

            // Hemisphere-based flipping of colors per stripe
            bool topHalf = (i < stacks / 2);
            bool isEvenSlice = (j % 2 == 0);

            if ((topHalf && isEvenSlice) || (!topHalf && !isEvenSlice))
                glColor3f(1.0, 0.0, 0.0); // red
            else
                glColor3f(0.0, 1.0, 0.0); // green

            glVertex3f(x * zr0 * BALL_RADIUS, y * zr0 * BALL_RADIUS, z0 * BALL_RADIUS);
            glVertex3f(x * zr1 * BALL_RADIUS, y * zr1 * BALL_RADIUS, z1 * BALL_RADIUS);
        }
        glEnd();
    }
    glShadeModel(GL_SMOOTH);
    gluDeleteQuadric(quad);
    glPopMatrix();
}

void drawVelocityArrow()
{
    // Calculate direction and length
    Vec dir = {ballVel.x, ballVel.y, ballVel.z};
    float length = sqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);

    // Only draw if velocity is non-zero
    if (length < 0.001f)
        return;

    // Use fixed reference vectors for stability
    Vec refUp = {0.0f, 1.0f, 0.0f};
    Vec mainDir = dir;
    // normalize(&mainDir);
    mainDir = mainDir.getNormalizedResult();

    // Scale for better visibility - fixed length arrow
    float arrowLength = 2.0f;
    Vec endPoint = {
        ballPos.x + mainDir.x * arrowLength,
        ballPos.y + mainDir.y * arrowLength,
        ballPos.z + mainDir.z * arrowLength};

    // Draw the line
    glColor3f(1.0f, 1.0f, 0.0f); // Yellow
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glVertex3f(ballPos.x, ballPos.y, ballPos.z);
    glVertex3f(endPoint.x, endPoint.y, endPoint.z);
    glEnd();
    glLineWidth(1.0f);

    // Calculate perpendicular vectors for arrowhead
    Vec perpA;

    // Handle the case when direction is nearly vertical
    if (fabs(mainDir.x) < 0.001f && fabs(mainDir.z) < 0.001f)
    {
        perpA.x = 1.0f;
        perpA.y = 0.0f;
        perpA.z = 0.0f;
    }
    else
    {
        // Use cross product with up vector to get consistent perpendicular
        perpA = mainDir.getCrossProduct(refUp);
        perpA = perpA.getNormalizedResult();
    }

    Vec perpB = mainDir.getCrossProduct(perpA);
    perpB = perpB.getNormalizedResult();

    // Scale for arrowhead size - fixed size
    float headSize = 0.2f;

    // Draw simple triangular arrowhead
    glBegin(GL_TRIANGLES);
    // First triangle
    glVertex3f(endPoint.x, endPoint.y, endPoint.z);
    glVertex3f(endPoint.x - mainDir.x * headSize + perpA.x * headSize,
               endPoint.y - mainDir.y * headSize + perpA.y * headSize,
               endPoint.z - mainDir.z * headSize + perpA.z * headSize);
    glVertex3f(endPoint.x - mainDir.x * headSize - perpA.x * headSize,
               endPoint.y - mainDir.y * headSize - perpA.y * headSize,
               endPoint.z - mainDir.z * headSize - perpA.z * headSize);

    glEnd();
}

void resetBall()
{
    // compute “safe” half‐extents for the *center* of the ball
    float halfWidth = BOX_WIDTH / 2.0f - BALL_RADIUS;
    float halfHeight = BOX_HEIGHT / 2.0f - BALL_RADIUS;
    float halfLength = BOX_LENGTH / 2.0f - BALL_RADIUS;

    // uniform [0,1)
    float rx = rand() / (float)RAND_MAX;
    float ry = rand() / (float)RAND_MAX;
    float rz = rand() / (float)RAND_MAX;

    // map to [–half…+half] for X and Z
    ballPos.x = -halfWidth + rx * (2.0f * halfWidth);
    ballPos.z = -halfLength + rz * (2.0f * halfLength);

    // for Y, clamp between floor+radius and ceiling−radius
    float minY = FLOOR_Y + BALL_RADIUS;
    float maxY = halfHeight;
    ballPos.y = minY + ry * (maxY - minY);

    // velocities stay the same:
    ballVel.x = (rand() % 100 / 100.0f) * 2.0f - 1.0f;
    ballVel.y = 1.0f + (rand() % 100 / 100.0f);
    ballVel.z = (rand() % 100 / 100.0f) * 2.0f - 1.0f;
    // normalize(&ballVel);
    ballVel = ballVel.getNormalizedResult();
    std::cout << initialSpeed << std::endl;
    ballVel.x *= initialSpeed;
    ballVel.y *= initialSpeed;
    ballVel.z *= initialSpeed;

    ballRotAngle = 0.0f;
    ballRotAxis = {0.0f, 0.0f, 0.0f};
}

void updatePhysics(float deltaTime)
{
    if (!simulating)
        return;

    // Apply gravity
    ballVel.y += GRAVITY * deltaTime;

    // Update position
    ballPos.x += ballVel.x * deltaTime;
    ballPos.y += ballVel.y * deltaTime;
    ballPos.z += ballVel.z * deltaTime;

    float halfWidth = BOX_WIDTH / 2;
    float halfHeight = BOX_HEIGHT / 2;
    float halfLength = BOX_LENGTH / 2;
    float offset = 0.2f;

    // Collisions
    // Bottom face
    if (ballPos.y - BALL_RADIUS < FLOOR_Y)
    {
        ballPos.y = FLOOR_Y + BALL_RADIUS;
        ballVel.y = -ballVel.y * RESTITUTION;
        if (fabs(ballVel.y) < VELOCITY_THRESHOLD)
        {
            ballVel.y = 0.0f;
            if (fabs(ballVel.x) < VELOCITY_THRESHOLD)
                ballVel.x = 0.0f;
            if (fabs(ballVel.z) < VELOCITY_THRESHOLD)
                ballVel.z = 0.0f;
        }
    }
    // Top face
    if (ballPos.y + BALL_RADIUS > halfHeight)
    {
        ballPos.y = halfHeight - BALL_RADIUS;
        ballVel.y = -ballVel.y * RESTITUTION;
    }
    // Left face
    if (ballPos.x - BALL_RADIUS < -halfWidth)
    {
        ballPos.x = -halfWidth + BALL_RADIUS;
        ballVel.x = -ballVel.x * RESTITUTION;
    }
    // Right face
    if (ballPos.x + BALL_RADIUS > halfWidth)
    {
        ballPos.x = halfWidth - BALL_RADIUS;
        ballVel.x = -ballVel.x * RESTITUTION;
    }
    // Back face
    if (ballPos.z - BALL_RADIUS < -halfLength)
    {
        ballPos.z = -halfLength + BALL_RADIUS;
        ballVel.z = -ballVel.z * RESTITUTION;
    }
    // Front face (shifted)
    if (ballPos.z + BALL_RADIUS > halfLength)
    {
        if (ballPos.x > -halfWidth + offset)
        { // Only collide if beyond offset
            ballPos.z = halfLength - BALL_RADIUS;
            ballVel.z = -ballVel.z * RESTITUTION;
        }
    }

    // Update rotation
    Vec velocity = ballVel;
    float speed = sqrt(velocity.x * velocity.x + velocity.z * velocity.z);
    if (speed > 0.001f)
    {

        Vec axis = velocity.getCrossProduct((Vec){0.0f, 1.0f, 0.0f});
        axis = axis.getNormalizedResult();
        ballRotAxis = axis;
        float distance = speed * deltaTime;
        float angularDisplacement = (distance / BALL_RADIUS) * (180.0f / M_PI);
        ballRotAngle -= angularDisplacement;
    }
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    gluLookAt(camera.ex, camera.ey, camera.ez,
              camera.lx, camera.ly, camera.lz,
              camera.ux, camera.uy, camera.uz);

    glPushMatrix();
    // glRotatef(-1.0f, 0, 1, 0);

    drawCheckerboardFloor();
    drawBoxWalls();
    drawStripedBall();
    if (showVelocityArrow)
        drawVelocityArrow();

    glPopMatrix();

    glutSwapBuffers();
}

void update()
{
    int currentTimeMs = glutGet(GLUT_ELAPSED_TIME);
    float deltaTime = (currentTimeMs - lastTimeMs) / 1000.0f;
    lastTimeMs = currentTimeMs;

    updatePhysics(deltaTime);
    glutPostRedisplay();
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
    }
    glutPostRedisplay();
}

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
    case 'w':
        camera.moveUpDownSameReference(true);
        break;
    case 's':
        camera.moveUpDownSameReference(false);
        break;
    case ' ':
        simulating = !simulating;
        break;
    case 'r':
        if (!simulating)
            resetBall();
        break;
    case '+':
        initialSpeed += 0.5f;
        break;
    case '-':
        if (initialSpeed > 0.5f)
            initialSpeed -= 0.5f;
        break;
    case 'v':
        showVelocityArrow = !showVelocityArrow;
        break;
    case 27:
        exit(0);
    }
    glutPostRedisplay();
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1000, 800);
    glutInitWindowPosition(250, 0);
    glutCreateWindow("3D Rectangular Box");

    init();
    resetBall();
    glutDisplayFunc(display);
    glutIdleFunc(update);
    glutSpecialFunc(keyboardSpecialListener);
    glutKeyboardFunc(keyboardListener);

    glutMainLoop();
    return 0;
}