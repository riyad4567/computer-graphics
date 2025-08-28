#include "camera.cpp"
#include <GL/glut.h>
#include <cstdio>

// Movement parameters
double step = 0.5;
double rotation_angle = 0.05;

// Camera instance (provided by task1.cpp)
Camera camera(2, 2, 2, 0, 0, 0, 0, 0, 1);

void init()
{
    glClearColor(0, 0, 0, 1);
    glEnable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60, 1.0, 1.0, 500.0);
    glMatrixMode(GL_MODELVIEW);
}

void idle()
{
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
    case 27:
        exit(0); // ESC to quit
    }
}

// Draw simple 3D axes at the origin
void drawAxes()
{
    glBegin(GL_LINES);
    // X axis (red)
    glColor3f(1, 0, 0);
    glVertex3f(0, 0, 0);
    glVertex3f(2, 0, 0);
    // Y axis (green)
    glColor3f(0, 1, 0);
    glVertex3f(0, 0, 0);
    glVertex3f(0, 2, 0);
    // Z axis (blue)
    glColor3f(0, 0, 1);
    glVertex3f(0, 0, 0);
    glVertex3f(0, 0, 2);
    glEnd();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    gluLookAt(camera.ex, camera.ey, camera.ez,
              camera.lx, camera.ly, camera.lz,
              camera.ux, camera.uy, camera.uz);
    drawAxes();
    glutSwapBuffers();
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(600, 600);
    glutCreateWindow("3D Axes with Camera");

    init();
    glutDisplayFunc(display);
    glutIdleFunc(idle);
    glutSpecialFunc(keyboardSpecialListener);
    glutKeyboardFunc(keyboardListener);

    glutMainLoop();
    return 0;
}
