// analog_clock_fixed_with_numbers_clockwise.cpp
// Pink Theme + Thin Border + Pendulum from Center + Clockwise Second Hand + Numbers (clockwise order)

#include <GL/glut.h>
#include <cmath>
#include <chrono>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <string>

using namespace std::chrono;

int winW = 800, winH = 800;
const double PI = 3.14159265358979323846;

// Animation timing
high_resolution_clock::time_point startTime;

// Pendulum physics
const double PENDULUM_PERIOD = 2.0;
const double OMEGA = 2.0 * PI / PENDULUM_PERIOD;
const double PEND_AMPLITUDE_DEG = 18.0;
const double PEND_AMPLITUDE = PEND_AMPLITUDE_DEG * PI / 180.0;

// Appearance params
float clockRadius = 0.8f;
float rimWidth = 0.02f;   // thinner rim
float centerDotRadius = 0.025f;

double getElapsedSeconds() {
    auto now = high_resolution_clock::now();
    duration<double> dt = now - startTime;
    return dt.count();
}

void drawCircle(float cx, float cy, float r, int segments = 80) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= segments; ++i) {
        float a = (float)i / (float)segments * 2.0f * PI;
        glVertex2f(cx + cos(a) * r, cy + sin(a) * r);
    }
    glEnd();
}

void drawRadialGradient(float cx, float cy, float r) {
    int rings = 40;
    for (int i = rings; i >= 1; --i) {
        float t = (float)i / (float)rings;
        float rcol = 1.0f - 0.15f * t;
        float gcol = 0.90f - 0.3f * t;
        float bcol = 0.95f - 0.25f * t;
        glColor3f(rcol, gcol, bcol);
        drawCircle(cx, cy, r * t, 64);
    }
}

void drawTicks() {
    for (int i = 0; i < 60; ++i) {
        double angle = (i / 60.0) * 2.0 * PI - PI / 2.0;
        double sinA = sin(angle), cosA = cos(angle);
        float inner = clockRadius - rimWidth * 0.8f;
        float outer = clockRadius - 0.005f;
        if (i % 5 == 0) {
            inner = clockRadius - rimWidth - 0.04f;
            glLineWidth(3.0f);
        }
        else {
            glLineWidth(1.5f);
        }
        glBegin(GL_LINES);
        glVertex2f(cosA * inner, sinA * inner);
        glVertex2f(cosA * outer, sinA * outer);
        glEnd();
    }
}

void drawHand(double angle_deg, float lengthFactor, float handWidth, float r, float g, float b) {
    glPushMatrix();
    glRotatef((float)(90.0 - angle_deg), 0, 0, 1);
    glColor3f(r, g, b);
    glBegin(GL_POLYGON);
    glVertex2f(-handWidth * 0.5f, 0.02f);
    glVertex2f(-handWidth * 0.4f, 0.02f);
    glVertex2f(-handWidth * 0.15f, clockRadius * lengthFactor * 0.05f);
    glVertex2f(clockRadius * lengthFactor, 0.0f);
    glVertex2f(-handWidth * 0.15f, -clockRadius * lengthFactor * 0.05f);
    glVertex2f(-handWidth * 0.4f, -0.02f);
    glVertex2f(-handWidth * 0.5f, -0.02f);
    glEnd();
    drawCircle(0.0f, 0.0f, handWidth * 0.8f, 20);
    glPopMatrix();
}

void drawSecondHand(double angle_deg) {
    glPushMatrix();
    glRotatef((float)(90.0 - angle_deg), 0, 0, 1);
    glColor3f(0.95f, 0.3f, 0.5f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(clockRadius * 0.92f, 0.0f);
    glEnd();
    drawCircle(-clockRadius * 0.12f, 0.0f, 0.025f, 20);
    glPopMatrix();
}

void drawString(float x, float y, const std::string& s) {
    glRasterPos2f(x, y);
    for (char c : s) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
}

void drawNumberAt(int num, float x, float y) {
    std::string s = std::to_string(num);
    float xAdj = (s.size() == 2) ? 0.03f : 0.015f;
    float yAdj = 0.01f;
    glRasterPos2f(x - xAdj, y - yAdj);
    for (char c : s) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
}

void drawNumbers() {
    float numRadius = clockRadius - rimWidth - 0.08f;
    for (int i = 1; i <= 12; ++i) {
        // clockwise arrangement
        double angle = -(i / 12.0) * 2.0 * PI + PI / 2.0;
        float x = (float)cos(angle) * numRadius;
        float y = (float)sin(angle) * numRadius;
        drawNumberAt(i, x, y);
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    drawRadialGradient(0.0f, 0.1f, clockRadius + 0.1f);

    glColor3f(1.0f, 0.8f, 0.9f);
    drawCircle(0.0f, 0.1f, clockRadius + rimWidth);

    glColor3f(1.0f, 0.92f, 0.95f);
    drawCircle(0.0f, 0.1f, clockRadius);

    glPushMatrix();
    glTranslatef(0.0f, 0.1f, 0.0f);
    glColor3f(0.5f, 0.2f, 0.3f);
    drawTicks();

    glColor3f(0.45f, 0.18f, 0.26f);
    drawNumbers();
    glPopMatrix();

    auto now = system_clock::now();
    long long ms = duration_cast<milliseconds>(now.time_since_epoch()).count() % 1000LL;
    time_t tnow = system_clock::to_time_t(now);
    tm local_tm;
#ifdef _WIN32
    localtime_s(&local_tm, &tnow);
#else
    localtime_r(&tnow, &local_tm);
#endif
    int hour = local_tm.tm_hour;
    int minute = local_tm.tm_min;
    int second = local_tm.tm_sec;
    double usec = ms / 1000.0;

    double second_f = second + usec;
    double minute_f = minute + second_f / 60.0;
    double hour_f = (hour % 12) + minute_f / 60.0;

    double hour_angle = hour_f * 30.0;
    double minute_angle = minute_f * 6.0;
    double second_angle = second_f * 6.0;

    glPushMatrix();
    glTranslatef(0.0f, 0.1f, 0.0f);
    drawHand(hour_angle, 0.5f, 0.05f, 0.6f, 0.2f, 0.3f);
    drawHand(minute_angle, 0.75f, 0.04f, 0.8f, 0.3f, 0.5f);
    drawSecondHand(second_angle);
    glPopMatrix();

    glColor3f(0.7f, 0.2f, 0.4f);
    drawCircle(0.0f, 0.1f, centerDotRadius, 32);

    double elapsed = getElapsedSeconds();
    double theta = PEND_AMPLITUDE * cos(OMEGA * elapsed);
    float pivotX = 0.0f;
    float pivotY = 0.1f;
    float pendVisualLength = 1.0f;
    float bobX = pivotX + (float)(pendVisualLength * sin(theta));
    float bobY = pivotY - (float)(pendVisualLength * cos(theta));

    glLineWidth(3.0f);
    glColor3f(0.7f, 0.3f, 0.5f);
    glBegin(GL_LINES);
    glVertex2f(pivotX, pivotY);
    glVertex2f(bobX, bobY);
    glEnd();

    glColor3f(1.0f, 0.75f, 0.85f);
    drawCircle(bobX, bobY, 0.07f, 48);
    glColor3f(1.0f, 0.9f, 0.95f);
    drawCircle(bobX - 0.02f, bobY + 0.02f, 0.02f, 16);

    glColor3f(0.6f, 0.2f, 0.3f);
    drawCircle(pivotX, pivotY, 0.02f, 16);

    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << hour << ":"
        << std::setw(2) << minute << ":" << std::setw(2) << second;
    glColor3f(0.3f, 0.1f, 0.2f);
    drawString(-0.12f, -0.9f, oss.str());

    glutSwapBuffers();
}

void reshape(int w, int h) {
    winW = w; winH = h;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    if (w <= h) {
        float ar = (float)h / (float)w;
        glOrtho(-1.0, 1.0, -ar, ar, -1.0, 1.0);
    }
    else {
        float ar = (float)w / (float)h;
        glOrtho(-ar, ar, -1.0, 1.0, -1.0, 1.0);
    }
    glMatrixMode(GL_MODELVIEW);
}

void timer(int v) {
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

int main(int argc, char** argv) {
    startTime = high_resolution_clock::now();
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitWindowSize(winW, winH);
    glutCreateWindow("Baby Pink Analog Clock with Pendulum (Clockwise Numbers)");

    glClearColor(1.0f, 0.95f, 0.97f, 1.0f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(0, timer, 0);

    glutMainLoop();
    return 0;
}
