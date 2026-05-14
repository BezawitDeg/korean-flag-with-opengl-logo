#include <GL/glut.h>
#include <math.h>

void drawCircle(float x, float y, float radius, float startAngle, float endAngle, int segments, bool outline) {
    if (outline) glBegin(GL_LINE_LOOP);
    else glBegin(GL_TRIANGLE_FAN);
    if (!outline) glVertex2f(x, y);
    for (int i = 0; i <= segments; i++) {
        float angle = startAngle + (i * (endAngle - startAngle) / segments);
        glVertex2f(x + cos(angle) * radius, y + sin(angle) * radius);
    }
    glEnd();
}

void drawTrigram(int type) {
    float w = 0.03f, h = 0.22f, g = 0.015f;
    for (int i = 0; i < 3; i++) {
        float xOff = (i - 1) * (w + g);
        bool split = (type == 2 && i != 1) || (type == 3 && i == 1) || (type == 4);
        if (!split && type != 4) {
            glBegin(GL_QUADS);
            glVertex2f(xOff - w / 2, -h / 2); glVertex2f(xOff + w / 2, -h / 2);
            glVertex2f(xOff + w / 2, h / 2); glVertex2f(xOff - w / 2, h / 2);
            glEnd();
        } else {
            glBegin(GL_QUADS);
            glVertex2f(xOff - w / 2, -h / 2); glVertex2f(xOff + w / 2, -h / 2);
            glVertex2f(xOff + w / 2, -0.015); glVertex2f(xOff - w / 2, -0.015);
            glVertex2f(xOff - w / 2, 0.015); glVertex2f(xOff + w / 2, 0.015);
            glVertex2f(xOff + w / 2, h / 2); glVertex2f(xOff - w / 2, h / 2);
            glEnd();
        }
    }
}

void drawText(const char* text, float x, float y, void* font) {
    glRasterPos2f(x, y);
    for (const char* c = text; *c != '\0'; c++) {
        glutBitmapCharacter(font, *c);
    }
}

void drawOpenGLLogo() {
    glPushMatrix();
    glTranslatef(0.40f, 0.0f, 0.0f);
    glScalef(0.55f, 0.55f, 1.0f);

    glColor3ub(0, 0, 0);
    drawCircle(0, 0, 0.6, 0, 2 * M_PI, 100, false);

    glColor3ub(255, 255, 255);
    glBegin(GL_TRIANGLE_FAN);
    for (int i = 0; i <= 100; i++) {
        float a = (i / 100.0) * 2 * M_PI;
        glVertex2f(0.55 + cos(a) * 0.95, sin(a) * 0.75);
    }
    glEnd();

    glColor3ub(0, 0, 0);
    drawText("O", -0.34f, -0.09f, GLUT_BITMAP_TIMES_ROMAN_24);
    drawText("pen", -0.28f, -0.08f, GLUT_BITMAP_8_BY_13);
    drawText("GL", -0.2f, -0.08f, GLUT_BITMAP_TIMES_ROMAN_24);

    drawCircle(0.0018, -0.05, 0.04, 0, 2 * M_PI, 10, true);


    drawText("R", 0.00165, -0.065, GLUT_BITMAP_HELVETICA_10);

    glPopMatrix();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    glPushMatrix();
    glTranslatef(-0.55f, 0.0f, 0.0f);
    glScalef(0.45f, 0.45f, 1.0f);

    glColor3ub(255, 255, 255);
    glBegin(GL_QUADS);
    glVertex2f(-0.7, 0.45); glVertex2f(0.7, 0.45);
    glVertex2f(0.7, -0.45); glVertex2f(-0.7, -0.45);
    glEnd();

    glColor3ub(205, 44, 58);
    drawCircle(0, 0, 0.22, 0, M_PI, 100, false);
    drawCircle(-0.11, 0, 0.11, 0, 2 * M_PI, 100, false);
    glColor3ub(0, 71, 160);
    drawCircle(0, 0, 0.22, M_PI, 2 * M_PI, 100, false);
    drawCircle(0.11, 0, 0.11, 0, 2 * M_PI, 100, false);

    glColor3ub(0, 0, 0);
    float pos = 0.42f, ang = 33.7f;
    struct { float x, y, a; int t; } tgs[] = { {-pos,pos,-ang,1}, {pos,-pos,-ang,4}, {pos,pos,ang,3}, {-pos,-pos,ang,2} };
    for (int i = 0; i < 4; i++) {
        glPushMatrix();
        glTranslatef(tgs[i].x, tgs[i].y, 0);
        glRotatef(tgs[i].a, 0, 0, 1);
        drawTrigram(tgs[i].t);
        glPopMatrix();
    }
    glPopMatrix();

    drawOpenGLLogo();

    glFlush();
}

void init() {
    glClearColor(1.0, 1.0, 1.0, 1.0);
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(-1.2, 1.2, -1.0, 1.0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitWindowSize(1200, 600);
    glutCreateWindow("Computer Graphics Project Final Logo");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
