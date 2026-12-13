#include <GL/freeglut.h>

float X_Position = -6.0;   // مكان المركب على المحور X
int state = 1;        // 1 = بيمشي يمين ، -1 = بيمشي شمال

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    // 1) السما والميه في بلوك واحد (تغيير لون في النص)
    glBegin(GL_QUADS);
    glColor3f(0.53f, 0.81f, 0.98f);
    glVertex2f(-10, -7.5);
    glVertex2f(10, -7.5);
    glVertex2f(10, 7.5);
    glVertex2f(-10, 7.5);
    glColor3f(0.10f, 0.45f, 0.85f);
    glVertex2f(-10, -7.5);
    glVertex2f(10, -7.5);
    glVertex2f(10, -2.5);
    glVertex2f(-10, -2.5);
    glEnd();

    // 2) الشمس
    glColor3f(1.0f, 0.85f, 0.1f);
    glBegin(GL_POLYGON);
    glVertex2f(8.3f, 5.6f);
    glVertex2f(7.98f, 6.38f);
    glVertex2f(7.2f, 6.7f);
    glVertex2f(6.42f, 6.38f);
    glVertex2f(6.1f, 5.6f);
    glVertex2f(6.42f, 4.82f);
    glVertex2f(7.2f, 4.5f);
    glVertex2f(7.98f, 4.82f);
    glEnd();

    // 3) المركب: ننقله لمكانه وبعدين نرسمه
    glPushMatrix();
    glTranslatef(X_Position, -2.2f, 0.0f);

    // 3أ) الجسم
    glColor3f(0.55f, 0.27f, 0.07f);
    glBegin(GL_POLYGON);
    glVertex2f(-1.6f, 0.0f);
    glVertex2f(1.6f, 0.0f);
    glVertex2f(1.0f, -1.2f);
    glVertex2f(-1.0f, -1.2f);
    glEnd();

    // 3ب) الصاري
    glColor3f(0.2f, 0.2f, 0.2f);
    glBegin(GL_LINES);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(0.0f, 3.0f);
    glEnd();

    // 3ج) الشراع
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_TRIANGLES);
    glVertex2f(0.0f, 3.0f);
    glVertex2f(0.0f, 0.4f);
    glVertex2f(1.5f, 0.4f);
    glEnd();

    glPopMatrix();
    glutSwapBuffers();
}

void TimerFunction(int value)
{
    if (state == 1)
    {
        X_Position += 0.08;
        if (X_Position > 8.0) { state = -1; }
    }
    else
    {
        X_Position -= 0.08;
        if (X_Position < -8.0) { state = 1; }
    }
    glutPostRedisplay();
    glutTimerFunc(1000 / 60, TimerFunction, 0);
}

void init()
{
    glClearColor(0.53f, 0.81f, 0.98f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-10, 10, -7.5, 7.5);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char* argv[])
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Boat");
    init();
    glutDisplayFunc(display);
    glutTimerFunc(60, TimerFunction, 0);
    glutMainLoop();
    return 0;
}
