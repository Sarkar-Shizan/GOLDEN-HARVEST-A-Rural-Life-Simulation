#include<windows.h>
#include<GL/glut.h>
#include <math.h>
#define PI 3.1416
#include <iostream>

using namespace std;

float cloudX = -20.0f;
float cloud2X = -0.5f;
float windTime = 0.0f;
float bird1X = -15.0f;
float bird2X = -10.0f;
float bird3X = 6.0f;
float bird4X = 12.0f;
float birdWave = 0.0f;

float boatMove1=0.0;
float boatMove2x=0.0;
float speed=0.02;

int currentScene = 1;
void initGL()
{
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-15.0, 15.0, -10.0, 10.0);

    glMatrixMode(GL_MODELVIEW);
}


        // Function to handle special key presses (right, left)
    void handleSpecialKeypress(int key, int x, int y) {
        switch (key) {
            case GLUT_KEY_RIGHT:  // Right arrow key to switch to Scene 2
                currentScene = 2;
                glutPostRedisplay();  // Request to redraw the screen
                break;
            case GLUT_KEY_LEFT:   // Left arrow key to switch to Scene 1
                currentScene = 1;
                glutPostRedisplay();  // Request to redraw the screen
                break;
        }
    }

    // Function to handle normal key presses (like ESC)
    void handleKeypress(unsigned char key, int x, int y) {
        switch (key) {
            case 27:  // ESC key to exit the program
                exit(0);
                break;
        }
    }


    // Helper function to draw filled circle
    void drawCircle(float x, float y, float radius) {
        int triangleAmount = 100;
        GLfloat twicePi = 2.0f * PI;

        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y);
        for(int i = 0; i <= triangleAmount; i++) {
            glVertex2f(x + (radius * cos(i * twicePi / triangleAmount)),
                       y + (radius * sin(i * twicePi / triangleAmount)));
        }
        glEnd();
    }

    ///===============BIRDS==============
    void drawBird(float x, float y) {
        glLineWidth(2.2f);

        // left wing
        glBegin(GL_LINE_STRIP);
        glVertex2f(x - 0.35f, y);//left point
        glVertex2f(x - 0.18f, y + 0.18f);//left mid point
        glVertex2f(x, y + 0.05f);//mid point
        glEnd();

        // right wing
        glBegin(GL_LINE_STRIP);
        glVertex2f(x, y + 0.05f);//mid point
        glVertex2f(x + 0.18f, y + 0.18f);//right mid
        glVertex2f(x + 0.35f, y);//right point
        glEnd();
    }

    ///==================UPDATE===============
    void update(int value) {

        //  Cloud3
        cloudX += 0.02f;
        if(cloudX > 20.0f) {
            cloudX = -20.0f;
        }

        //  Cloud2
        cloud2X += 0.015f;
        if(cloud2X > 20.0f) {
            cloud2X = -20.0f;
        }


        //  Wind
        windTime += 0.03f;

        // Birds moving
        bird1X += 0.06f;
        bird2X += 0.04f;
        bird3X -= 0.045f;
        bird4X -= 0.055f;

        birdWave += 0.04f;


        // reset birds when they leave screen
        if(bird1X > 15) bird1X = -15;
        if(bird2X > 15) bird2X = -15;
        if(bird3X < -15) bird3X = 15;
        if(bird4X < -15) bird4X = 15;

        //boat move
        if(boatMove1 > 9)
        {
            boatMove1=0;
        }


        boatMove1 += speed;

        boatMove2x += 0.01f;

        glutPostRedisplay();
        glutTimerFunc(30, update, 0);
    }

    float wind(float base) {
        return base + sin(windTime) * 0.1f;
    }

    float wave(float base) {
        return base + sin(birdWave) * 0.2f;
    }


    void handleMouse(int button, int state, int x, int y)
    {
        if (button == GLUT_LEFT_BUTTON)
        {
            speed+=0.01;
        }
        if (button == GLUT_RIGHT_BUTTON)
        {
             // Prevent speed from going below 0
            if (speed > 0.01)
            {
                speed -= 0.01;
            }
        }
        glutPostRedisplay();
    }

    //river
    void river()
    {
        //river
        glBegin(GL_POLYGON);
        glColor3f(0.4f, 0.7f, 1.0f);
        glVertex2f(13.26, 3.17);
        glVertex2f(11.25, 2.96);
        glVertex2f(9.05, 2.55);
        glVertex2f(7.38, 2.06);
        glVertex2f(5.83, 1.43);
        glVertex2f(4.83, 0.67);

        glColor3f(0.2f, 0.5f, 0.9f);
        glVertex2f(4.80, 0.32);
        glVertex2f(5.05, -0.17);
        glVertex2f(5.84, -0.53);
        glVertex2f(6.97, -0.87);
        glVertex2f(7.78, -1.34);
        glVertex2f(8.00, -2.00);

        glColor3f(0.0f, 0.2f, 0.6f);
        glVertex2f(7.65, -2.70);
        glVertex2f(5.16, -4.32);
        glVertex2f(4.50, -5.50);
        glVertex2f(5.74, -6.87);
        glVertex2f(7.02, -7.92);
        glVertex2f(9.24, -9.73);
        glVertex2f(11.02, -9.72);
        glVertex2f(13.31, -9.75);

        glEnd();


        //land
        glBegin(GL_POLYGON);
        glColor3ub(154, 188, 84);

        glVertex2f(13.34, -1.74);
        glVertex2f(12.62, -1.27);
        glVertex2f(11.92, -0.90);
        glVertex2f(11.37, -0.39);
        glVertex2f(11.46, 0.26);
        glVertex2f(12.23, 0.93);
        glVertex2f(13.25, 1.43);

        glEnd();
    }


    //boat
    void boat()
    {

        //boat er nicher part
        glColor3ub(102, 51, 0);
        glLineWidth(3.0);
        glBegin(GL_POLYGON);
        glVertex2f(50.22, -31.05);
        glVertex2f(53.06, -34.577);
        glVertex2f(54.41, -32.74);
        glEnd();

        glColor3ub(102, 51, 0);
        glLineWidth(3.0);
        glBegin(GL_POLYGON);
        glVertex2f(53.06, -34.577);
        glVertex2f(54.41, -32.74);
        glVertex2f(64.51, -32.77);
        glVertex2f(65.95, -34.48);
        glEnd();

        glColor3ub(102, 51, 0);
        glLineWidth(3.0);
        glBegin(GL_POLYGON);
        glVertex2f(64.51, -32.77);
        glVertex2f(65.95, -34.48);
        glVertex2f(68.61, -31.02);
        glEnd();

        //chauni hould
        glColor3ub(255, 178, 102);
        glLineWidth(3.0);
        glBegin(GL_POLYGON);
        glVertex2f(64.51, -32.77);
        glVertex2f(63.01, -30.07);
        glVertex2f(56, -30);
        glVertex2f(57.29, -32.64);
        glEnd();

        //chauni vitore kalo
        glColor3ub(0, 0, 0);
        glLineWidth(3.0);
        glBegin(GL_POLYGON);
        glVertex2f(56, -30);
        glVertex2f(57.29, -32.64);
        glVertex2f(54.41, -32.74);
        glEnd();
    }

    //sitting human
    void human(int lungiR, int lungiG, int lungiB)
    {
        //hat
        glColor3f(0.9f, 0.7f, 0.2f);
        glBegin(GL_POLYGON);
        glVertex2f(-8.82, -3.15);
        glVertex2f(-9.26, -3.69);
        glVertex2f(-8.87, -3.68);
        glVertex2f(-8.50, -3.51);
        glVertex2f(-8.14, -3.24);
        glEnd();

        //hat line
        glColor3f(0.5f, 0.5f, 0.5f);
        glBegin(GL_LINES);
        glVertex2f(-8.82, -3.15);
        glVertex2f(-9.26, -3.69);

        glVertex2f(-9.26, -3.69);
        glVertex2f(-8.87, -3.68);

        glVertex2f(-8.87, -3.68);
        glVertex2f(-8.50, -3.51);

        glVertex2f(-8.50, -3.51);
        glVertex2f(-8.14, -3.24);

        glVertex2f(-8.14, -3.24);
        glVertex2f(-8.82, -3.15);
        glEnd();


        //face
        glColor3ub(163, 136, 127);
        glBegin(GL_POLYGON);
        glVertex2f(-8.87, -3.68);
        glVertex2f(-8.50, -3.51);
        glVertex2f(-8.62, -3.76);
        glEnd();


        //lungi
        glColor3ub(lungiR, lungiG, lungiB);
        glBegin(GL_POLYGON);
        glVertex2f(-9.49, -4.84);
        glVertex2f(-9.19, -4.88);
        glVertex2f(-8.90, -4.63);
        glVertex2f(-8.55, -4.82);
        glVertex2f(-8.49, -5.29);
        glVertex2f(-8.64, -5.46);
        glVertex2f(-9.32, -5.43);
        glEnd();


        //lungi line
        glColor3f(0.2f, 0.2f, 0.2f);
        glLineWidth(0.2);
        glBegin(GL_LINES);
        glVertex2f(-9.49, -4.84);
        glVertex2f(-9.19, -4.88);

        glVertex2f(-9.19, -4.88);
        glVertex2f(-8.90, -4.63);

        glVertex2f(-8.90, -4.63);
        glVertex2f(-8.55, -4.82);

        glVertex2f(-8.55, -4.82);
        glVertex2f(-8.49, -5.29);

        glVertex2f(-8.49, -5.29);
        glVertex2f(-8.64, -5.46);

        glVertex2f(-8.64, -5.46);
        glVertex2f(-9.32, -5.43);

        glVertex2f(-9.32, -5.43);
        glVertex2f(-9.49, -4.84);
        glEnd();


        //body
        glColor3ub(197, 161, 153);
        glBegin(GL_POLYGON);
        glVertex2f(-9.10, -3.72);
        glVertex2f(-9.49, -4.84);
        glVertex2f(-9.19, -4.88);
        glVertex2f(-8.90, -4.63);
        glVertex2f(-8.60, -4.40);
        glVertex2f(-8.62, -3.76);
        glVertex2f(-8.87, -3.68);
        glEnd();


        //body line
        glColor3f(0.2f, 0.2f, 0.2f);
        glLineWidth(0.2);
        glBegin(GL_LINES);
        glVertex2f(-9.10, -3.72);
        glVertex2f(-9.49, -4.84);

        glVertex2f(-9.49, -4.84);
        glVertex2f(-9.19, -4.88);

        glVertex2f(-9.19, -4.88);
        glVertex2f(-8.90, -4.63);

        glVertex2f(-8.90, -4.63);
        glVertex2f(-8.60, -4.40);

        glVertex2f(-8.60, -4.40);
        glVertex2f(-8.62, -3.76);

        glVertex2f(-8.62, -3.76);

        glVertex2f(-8.62, -3.76);
        glVertex2f(-8.87, -3.68);

        glVertex2f(-8.87, -3.68);
        glVertex2f(-9.10, -3.72);
        glEnd();


        //gamcha
        glColor3ub(83, 120, 141);
        glBegin(GL_POLYGON);
        glVertex2f(-8.62, -3.76);
        glVertex2f(-9.00, -4.20);
        glVertex2f(-8.83, -4.31);
        glVertex2f(-8.34, -3.87);
        glEnd();


        //gamcha line
        glColor3f(0.2f, 0.2f, 0.2f);
        glLineWidth(0.2);
        glBegin(GL_LINES);
        glVertex2f(-8.62, -3.76);
        glVertex2f(-9.00, -4.20);

        glVertex2f(-9.00, -4.20);
        glVertex2f(-8.83, -4.31);

        glVertex2f(-8.83, -4.31);
        glVertex2f(-8.34, -3.87);

        glVertex2f(-8.34, -3.87);
        glVertex2f(-8.62, -3.76);
        glEnd();


        //leg
        glColor3ub(151, 115, 107);
        glBegin(GL_POLYGON);
        glVertex2f(-8.90, -4.63);
        glVertex2f(-8.60, -4.40);
        glVertex2f(-8.10, -4.06);
        glVertex2f(-8.00, -4.20);
        glVertex2f(-8.06, -4.58);
        glVertex2f(-8.13, -4.76);
        glVertex2f(-8.49, -5.29);
        glVertex2f(-8.55, -4.82);
        glEnd();


        //leg line
        glColor3f(0.2f, 0.2f, 0.2f);
        glLineWidth(0.2);
        glBegin(GL_LINES);
        glVertex2f(-8.90, -4.63);
        glVertex2f(-8.60, -4.40);

        glVertex2f(-8.60, -4.40);
        glVertex2f(-8.10, -4.06);

        glVertex2f(-8.10, -4.06);
        glVertex2f(-8.00, -4.20);

        glVertex2f(-8.00, -4.20);
        glVertex2f(-8.06, -4.58);

        glVertex2f(-8.06, -4.58);
        glVertex2f(-8.13, -4.76);

        glVertex2f(-8.13, -4.76);
        glVertex2f(-8.49, -5.29);

        glVertex2f(-8.49, -5.29);
        glVertex2f(-8.55, -4.82);

        glVertex2f(-8.55, -4.82);
        glVertex2f(-8.90, -4.63);

        glVertex2f(-8.55, -4.82);
        glVertex2f(-8.48, -4.66);
        glEnd();


        //payer pata
        glColor3ub(151, 115, 107);
        glBegin(GL_POLYGON);
        glVertex2f(-8.64, -5.46);
        glVertex2f(-8.49, -5.29);
        glVertex2f(-8.35, -5.45);
        glEnd();


        //payer pata line
        glColor3f(0.2f, 0.2f, 0.2f);
        glLineWidth(0.2);
        glBegin(GL_LINES);
        glVertex2f(-8.64, -5.46);
        glVertex2f(-8.49, -5.29);

        glVertex2f(-8.49, -5.29);
        glVertex2f(-8.35, -5.45);

        glVertex2f(-8.35, -5.45);
        glVertex2f(-8.64, -5.46);
        glEnd();

        //hand
        glColor3ub(197, 161, 153);
        glBegin(GL_POLYGON);
        glVertex2f(-8.34, -3.87);
        glVertex2f(-8.60, -4.12);
        glVertex2f(-8.48, -4.66);
        glVertex2f(-8.30, -4.50);
        glEnd();

        glColor3ub(197, 161, 153);
        glBegin(GL_POLYGON);
        glVertex2f(-8.48, -4.66);
        glVertex2f(-7.80, -4.80);
        glVertex2f(-7.87, -4.69);
        glVertex2f(-8.30, -4.50);
        glEnd();

        glColor3ub(197, 161, 153);
        glBegin(GL_POLYGON);
        glVertex2f(-7.80, -4.80);
        glVertex2f(-7.69, -4.80);
        glVertex2f(-7.62, -4.84);
        glVertex2f(-7.70, -4.67);
        glVertex2f(-7.87, -4.69);
        glEnd();

        glColor3f(0.2f, 0.2f, 0.2f);
        glLineWidth(0.2);
        glBegin(GL_LINES);
        glVertex2f(-8.30, -4.50);
        glVertex2f(-8.34, -3.87);

        glVertex2f(-8.34, -3.87);
        glVertex2f(-8.60, -4.12);

        glVertex2f(-8.60, -4.12);
        glVertex2f(-8.48, -4.66);

        glVertex2f(-8.48, -4.66);
        glVertex2f(-7.80, -4.80);

        glVertex2f(-7.80, -4.80);
        glVertex2f(-7.87, -4.69);

        glVertex2f(-7.87, -4.69);
        glVertex2f(-8.30, -4.50);

        glVertex2f(-7.80, -4.80);
        glVertex2f(-7.69, -4.80);

        glVertex2f(-7.69, -4.80);
        glVertex2f(-7.62, -4.84);

        glVertex2f(-7.62, -4.84);
        glVertex2f(-7.70, -4.67);

        glVertex2f(-7.70, -4.67);
        glVertex2f(-7.87, -4.69);
        glEnd();


        //kaste
        glColor3ub(130, 118, 116);
        glBegin(GL_POLYGON);
        glVertex2f(-7.77, -4.80);
        glVertex2f(-7.76, -4.92);
        glVertex2f(-7.70, -4.92);
        glVertex2f(-7.70, -4.80);
        glEnd();

        glColor3ub(130, 118, 116);
        glBegin(GL_POLYGON);
        glVertex2f(-7.73, -4.69);
        glVertex2f(-7.65, -4.70);
        glVertex2f(-7.63, -4.28);
        glVertex2f(-7.72, -4.34);
        glEnd();

        glColor3ub(130, 118, 116);
        glBegin(GL_POLYGON);
        glVertex2f(-7.72, -4.34);
        glVertex2f(-7.80, -4.36);
        glVertex2f(-7.74, -4.23);
        glVertex2f(-7.69, -4.22);
        glVertex2f(-7.65, -4.23);
        glVertex2f(-7.63, -4.28);
        glEnd();


    }

    //standing human
    void human2()
    {
        //body
        glColor3ub(197, 161, 153);
        glBegin(GL_POLYGON);
        glVertex2f(1.8887f, 0.6897f);
        glVertex2f(1.6466f, 0.5250f);
        glVertex2f(1.6078f, -0.3467f);
        glVertex2f(1.699f, -0.4685f);
        glVertex2f(1.9565f, -0.4339f);
        glVertex2f(2.5f, 0.5f);
        glVertex2f(2.2277f, 0.7187f);
        glEnd();

        //body line
        glColor3f(0.2f, 0.2f, 0.2f);
        glLineWidth(0.2);
        glBegin(GL_LINES);
        glVertex2f(1.8887f, 0.6897f);
        glVertex2f(1.6466f, 0.5250f);

        glVertex2f(1.6466f, 0.5250f);
        glVertex2f(1.6078f, -0.3467f);

        glVertex2f(1.6078f, -0.3467f);
        glVertex2f(1.699f, -0.4685f);

        glVertex2f(1.699f, -0.4685f);
        glVertex2f(1.9565f, -0.4339f);

        glVertex2f(1.9565f, -0.4339f);
        glVertex2f(2.5f, 0.5f);

        glVertex2f(2.5f, 0.5f);
        glVertex2f(2.2277f, 0.7187f);

        glVertex2f(2.2277f, 0.7187f);
        glVertex2f(1.8887f, 0.6897f);
        glEnd();


        //lungi1
        glColor3ub(0, 102, 204);
        glBegin(GL_POLYGON);
        glVertex2f(1.6078f, -0.3467f);
        glVertex2f(1.3076f, -0.8019f);
        glVertex2f(1.4019f, -1.2779f);
        glVertex2f(1.7531f, -1.1216f);
        glVertex2f(1.69f, -0.46f);
        glEnd();


        //lungi1 line
        glColor3f(0.2f, 0.2f, 0.2f);
        glLineWidth(0.2);
        glBegin(GL_LINES);
        glVertex2f(1.6078f, -0.3467f);
        glVertex2f(1.3076f, -0.8019f);

        glVertex2f(1.3076f, -0.8019f);
        glVertex2f(1.4019f, -1.2779f);

        glVertex2f(1.4019f, -1.2779f);
        glVertex2f(1.7531f, -1.1216f);

        glVertex2f(1.7531f, -1.1216f);
        glVertex2f(1.69f, -0.46f);

        glVertex2f(1.69f, -0.46f);
        glVertex2f(1.6078f, -0.3467f);
        glEnd();

        //lungi2
        glColor3ub(0, 102, 204);
        glBegin(GL_POLYGON);
        glVertex2f(1.7531f, -1.1216f);
        glVertex2f(1.9565f, -1.2862f);
        glVertex2f(2.3246f, -0.9666f);
        glVertex2f(1.9565f, -0.4339f);
        glVertex2f(1.69f, -0.46f);
        glEnd();


        //lungi2 line
        glColor3f(0.2f, 0.2f, 0.2f);
        glLineWidth(0.2);
        glBegin(GL_LINES);
        glVertex2f(1.7531f, -1.1216f);
        glVertex2f(1.9565f, -1.2862f);

        glVertex2f(1.9565f, -1.2862f);
        glVertex2f(2.3246f, -0.9666f);

        glVertex2f(2.3246f, -0.9666f);
        glVertex2f(1.9565f, -0.4339f);

        glVertex2f(1.9565f, -0.4339f);
        glVertex2f(1.69f, -0.46f);

        glVertex2f(1.69f, -0.46f);
        glVertex2f(1.7531f, -1.1216f);
        glEnd();



        //left leg
        glColor3ub(197, 161, 153);
        glBegin(GL_POLYGON);
        glVertex2f(1.4019f, -1.2779f);
        glVertex2f(1.7531f, -1.1216f);
        glVertex2f(1.9565f, -1.2862f);
        glVertex2f(2.01f, -1.73f);
        glVertex2f(1.68f, -1.77f);
        glEnd();

        glColor3ub(197, 161, 153);
        glBegin(GL_POLYGON);
        glVertex2f(1.68f, -1.77f);
        glVertex2f(2.01f, -1.73f);
        glVertex2f(1.44f, -2.77f);
        glVertex2f(1.26f, -2.78f);
        glEnd();

        glColor3ub(197, 161, 153);
        glBegin(GL_POLYGON);
        glVertex2f(1.44f, -2.77f);
        glVertex2f(1.26f, -2.78f);
        glVertex2f(1.46f, -3.04f);
        glVertex2f(1.54f, -3.02f);
        glEnd();

        //left leg line
        glColor3f(0.2f, 0.2f, 0.2f);
        glLineWidth(0.2);
        glBegin(GL_LINES);
        glVertex2f(1.4019f, -1.2779f);
        glVertex2f(1.7531f, -1.1216f);

        glVertex2f(1.7531f, -1.1216f);
        glVertex2f(1.9565f, -1.2862f);

        glVertex2f(1.9565f, -1.2862f);
        glVertex2f(2.01f, -1.73f);

        glVertex2f(1.68f, -1.77f);
        glVertex2f(1.4019f, -1.2779f);


        glVertex2f(2.01f, -1.73f);
        glVertex2f(1.44f, -2.77f);

        glVertex2f(1.26f, -2.78f);
        glVertex2f(1.68f, -1.77f);

        glVertex2f(1.44f, -2.77f);
        glVertex2f(1.26f, -2.78f);

        glVertex2f(1.26f, -2.78f);
        glVertex2f(1.46f, -3.04f);

        glVertex2f(1.46f, -3.04f);
        glVertex2f(1.54f, -3.02f);

        glVertex2f(1.54f, -3.02f);
        glVertex2f(1.44f, -2.77f);
        glEnd();


        //right leg
        glColor3ub(197, 161, 153);
        glBegin(GL_POLYGON);
        glVertex2f(1.96f, -1.29f);
        glVertex2f(2.32f, -0.97f);
        glVertex2f(2.63f, -1.34f);
        glVertex2f(2.23f, -1.56f);
        glEnd();

        glColor3ub(197, 161, 153);
        glBegin(GL_POLYGON);
        glVertex2f(2.63f, -1.34f);
        glVertex2f(2.23f, -1.56f);
        glVertex2f(2.22f, -2.45f);
        glVertex2f(2.39f, -2.44f);
        glEnd();

        glColor3ub(197, 161, 153);
        glBegin(GL_POLYGON);
        glVertex2f(2.22f, -2.45f);
        glVertex2f(2.39f, -2.44f);
        glVertex2f(2.54f, -2.68f);
        glVertex2f(2.47f, -2.73f);
        glVertex2f(2.16f, -2.55f);
        glEnd();


        //right leg line
        glColor3f(0.2f, 0.2f, 0.2f);
        glLineWidth(0.2);
        glBegin(GL_LINES);
        glVertex2f(1.96f, -1.29f);
        glVertex2f(2.32f, -0.97f);

        glVertex2f(2.32f, -0.97f);
        glVertex2f(2.63f, -1.34f);

        glVertex2f(2.23f, -1.56f);
        glVertex2f(1.96f, -1.29f);

        glVertex2f(2.23f, -1.56f);
        glVertex2f(2.22f, -2.45f);

        glVertex2f(2.22f, -2.45f);
        glVertex2f(2.39f, -2.44f);

        glVertex2f(2.39f, -2.44f);
        glVertex2f(2.63f, -1.34f);

        glVertex2f(2.22f, -2.45f);
        glVertex2f(2.39f, -2.44f);

        glVertex2f(2.39f, -2.44f);
        glVertex2f(2.54f, -2.68f);

        glVertex2f(2.54f, -2.68f);
        glVertex2f(2.47f, -2.73f);

        glVertex2f(2.47f, -2.73f);
        glVertex2f(2.16f, -2.55f);

        glVertex2f(2.16f, -2.55f);
        glVertex2f(2.22f, -2.45f);
        glEnd();

        glColor3f(0.85f, 0.70f, 0.25f);


        //paddy in head
        glBegin(GL_POLYGON);
        glVertex2f(1.35f, 1.00f);
        glVertex2f(1.72f, 1.14f);
        glVertex2f(1.81f, 1.23f); // H4
        glVertex2f(2.42f, 1.52f); // K4
        glVertex2f(2.72f, 1.63f); // L4
        glVertex2f(2.54f, 1.45f); // M4
        glVertex2f(2.66f, 1.51f); // N4
        glVertex2f(2.51f, 1.38f); // O4
        glVertex2f(2.66f, 1.44f); // P4
        glVertex2f(2.57f, 1.34f); // Q4
        glVertex2f(2.73f, 1.38f); // R4
        glVertex2f(2.63f, 1.23f); // S4
        glVertex2f(2.82f, 1.30f); // T4

        glVertex2f(2.20f, 0.71f); // I4
        glVertex2f(1.89f, 0.69f); // O

        glVertex2f(1.50f, 0.13f); // F4
        glVertex2f(1.37f, 0.05f); // E4
        glVertex2f(1.22f, 0.04f); // D4
        glVertex2f(1.14f, 0.13f); // C4
        glVertex2f(1.06f, 0.25f); // B4
        glVertex2f(1.03f, 0.37f); // A4
        glVertex2f(0.92f, 0.49f); // Z3
        glEnd();

        //paddy middle line
        glColor3f(0.75f, 0.60f, 0.20f);
        glLineWidth(2.0f);
        glBegin(GL_LINES);
        glVertex2f(1.13f, 0.66f);
        glVertex2f(1.56f, 0.99f);
        glVertex2f(1.18f, 0.51f);
        glVertex2f(1.50f, 0.80f);
        glVertex2f(1.50f, 0.67f);
        glVertex2f(2.00f, 1.10f);
        glVertex2f(1.30f, 0.40f);
        glVertex2f(1.67f, 0.72f);
        glVertex2f(1.38f, 0.33f);
        glVertex2f(1.74f, 0.70f);
        glVertex2f(1.73f, 0.84f);
        glVertex2f(2.07f, 1.01f);
        glVertex2f(1.62f, 0.88f);
        glVertex2f(2.04f, 1.29f);
        glVertex2f(1.97f, 0.82f);
        glVertex2f(2.27f, 1.07f);
        glVertex2f(1.91f, 0.97f);
        glVertex2f(2.22f, 1.23f);
        glVertex2f(2.24f, 1.16f);
        glVertex2f(2.59f, 1.46f);
        glVertex2f(2.20f, 1.30f);
        glVertex2f(2.50f, 1.50f);
        glVertex2f(2.21f, 0.98f);
        glEnd();


        //hand
        glColor3ub(197, 161, 153);
        glBegin(GL_POLYGON);
        glVertex2f(2.50f, 0.50f);
        glVertex2f(2.29f, 0.6445f);
        glVertex2f(2.50f, 1.00f);
        glVertex2f(2.68f, 0.98f);
        glEnd();


        glColor3ub(197, 161, 153);
        glBegin(GL_POLYGON);
        glVertex2f(2.50f, 1.00f);
        glVertex2f(2.68f, 0.98f);
        glVertex2f(2.27f, 1.55f);
        glVertex2f(2.27f, 1.36f);
        glEnd();


        //hand line
        glColor3f(0.2f, 0.2f, 0.2f);
        glLineWidth(0.2);
        glBegin(GL_LINES);

        glVertex2f(2.29f, 0.6445f);
        glVertex2f(2.50f, 1.00f);

        glVertex2f(2.68f, 0.98f);
        glVertex2f(2.50f, 0.50f);

        glVertex2f(2.68f, 0.98f);
        glVertex2f(2.27f, 1.55f);

        glVertex2f(2.27f, 1.55f);
        glVertex2f(2.27f, 1.36f);

        glVertex2f(2.27f, 1.36f);
        glVertex2f(2.50f, 1.00f);
        glEnd();
    }

    // ================== RICE FIELD ==================
    void drawRiceField()
    {
        // Ground
        glColor3ub(90,180,70);
        glBegin(GL_QUADS);
        glVertex2f(-15,0);
        glVertex2f(15,0);
        glVertex2f(15,-10);
        glVertex2f(-15,-10);
        glEnd();

        for(float x = -15.0f; x < 15.0f; x += 0.26f)
        {
            for(float y = -9.5f; y < 0.0f; y += 0.90f)
            {
                float offset = ((int)(y * 10) % 2 == 0) ? 0.0f : 0.13f;//every other row shifted 0.13f horizontally
                float px = x + offset;

                float sway = sin(windTime+px ) * 0.16f;

                // =================  crops done cutting (bottom rows) =================
                if(y < -5.4f)
                {
                    glColor3ub(210,180,90);
                    glLineWidth(1.2f);

                    glBegin(GL_LINES);

                    glVertex2f(px,y);
                    glVertex2f(px + 0.75f,y + 0.28f);

                    glVertex2f(px + 0.03f,y + 0.04f);
                    glVertex2f(px + 0.68f,y + 0.36f);

                    glVertex2f(px + 0.08f,y + 0.08f);
                    glVertex2f(px + 0.58f,y + 0.42f);

                    glEnd();
                }

                // ================= STANDING RICE =================
                else
                {
                    glColor3ub(230,200,90);
                    glLineWidth(0.55f);

                    glBegin(GL_LINES);

                    // main stem
                    glVertex2f(px,y);
                    glVertex2f(px + sway,y + 0.8f);

                    // grain branches
                    glVertex2f(px,y + 0.18f);
                    glVertex2f(px - 0.07f + sway,y + 0.42f);

                    glVertex2f(px,y + 0.28f);
                    glVertex2f(px + 0.07f + sway,y + 0.48f);

                    glVertex2f(px,y + 0.40f);
                    glVertex2f(px - 0.06f + sway,y + 0.60f);

                    glVertex2f(px,y + 0.52f);
                    glVertex2f(px + 0.06f + sway,y + 0.70f);

                    glEnd();

                    // leaves
                    glColor3ub(20,130,20);
                    glBegin(GL_LINES);

                    glVertex2f(px,y);
                    glVertex2f(px - 0.05f + sway,y + 0.38f);

                    glVertex2f(px,y);
                    glVertex2f(px + 0.05f + sway,y + 0.34f);

                    glEnd();
                }
            }
        }
    }

     // ================== RICE FIELD ==================
    void drawCuttingRiceField()
    {
        // Ground
        glColor3ub(114, 188, 84);
        glBegin(GL_QUADS);
        glVertex2f(-15,0);
        glVertex2f(15,0);
        glVertex2f(15,-10);
        glVertex2f(-15,-10);
        glEnd();

        for(float x = -15.0f; x < 15.0f; x += 0.22f)
        {
            for(float y = -9.5f; y < 0.0f; y += 0.80f)
            {
                float offset = ((int)(y * 10) % 2 == 0) ? 0.0f : 0.11f;
                float px = x + offset;

                // =================ONLY RICE HEAD =================
                if(y > -2.4f)
                {
                  glColor3ub(210, 180, 80);
                        glLineWidth(1.5f);

                        glBegin(GL_LINES);

                        glVertex2f(px,y);
                        glVertex2f(px + 0.75f,y + 0.28f);

                        glVertex2f(px + 0.03f,y + 0.04f);
                        glVertex2f(px + 0.68f,y + 0.36f);

                        glVertex2f(px + 0.08f,y + 0.08f);
                        glVertex2f(px + 0.58f,y + 0.42f);

                        glEnd();
                }

                // ================= SHORT STUBBLE =================
                else
                {
                    glColor3ub(200,200,20);
                    glLineWidth(0.95f);

                    glBegin(GL_LINES);

                    // short thick stems (dense)
                    glVertex2f(px,y);
                    glVertex2f(px + 0.02f,y + 0.22f);

                    glVertex2f(px + 0.05f,y);
                    glVertex2f(px + 0.07f,y + 0.20f);



                    glEnd();
                }
            }
        }
    }

    void drawPaddyBundle(float x, float y, float s)
    {
        glPushMatrix();
        glTranslatef(x, y, 0.0f);
        glScalef(s, s, 1.0f);

        // paddy body
        glColor3f(0.85f, 0.70f, 0.25f);
        glBegin(GL_POLYGON);
        glVertex2f(1.35f, 1.00f);
        glVertex2f(1.72f, 1.14f);
        glVertex2f(1.81f, 1.23f);
        glVertex2f(2.42f, 1.52f);
        glVertex2f(2.72f, 1.63f);
        glVertex2f(2.54f, 1.45f);
        glVertex2f(2.66f, 1.51f);
        glVertex2f(2.51f, 1.38f);
        glVertex2f(2.66f, 1.44f);
        glVertex2f(2.57f, 1.34f);
        glVertex2f(2.73f, 1.38f);
        glVertex2f(2.63f, 1.23f);
        glVertex2f(2.82f, 1.30f);

        glVertex2f(2.20f, 0.71f);
        glVertex2f(1.89f, 0.69f);

        glVertex2f(1.50f, 0.13f);
        glVertex2f(1.37f, 0.05f);
        glVertex2f(1.22f, 0.04f);
        glVertex2f(1.14f, 0.13f);
        glVertex2f(1.06f, 0.25f);
        glVertex2f(1.03f, 0.37f);
        glVertex2f(0.92f, 0.49f);
        glEnd();

        // paddy middle lines
        glColor3f(0.75f, 0.60f, 0.20f);
        glLineWidth(2.0f);
        glBegin(GL_LINES);
        glVertex2f(1.13f, 0.66f);
        glVertex2f(1.56f, 0.99f);
        glVertex2f(1.18f, 0.51f);
        glVertex2f(1.50f, 0.80f);
        glVertex2f(1.50f, 0.67f);
        glVertex2f(2.00f, 1.10f);
        glVertex2f(1.30f, 0.40f);
        glVertex2f(1.67f, 0.72f);
        glVertex2f(1.38f, 0.33f);
        glVertex2f(1.74f, 0.70f);
        glVertex2f(1.73f, 0.84f);
        glVertex2f(2.07f, 1.01f);
        glVertex2f(1.62f, 0.88f);
        glVertex2f(2.04f, 1.29f);
        glVertex2f(1.97f, 0.82f);
        glVertex2f(2.27f, 1.07f);
        glVertex2f(1.91f, 0.97f);
        glVertex2f(2.22f, 1.23f);
        glVertex2f(2.24f, 1.16f);
        glVertex2f(2.59f, 1.46f);
        glVertex2f(2.20f, 1.30f);
        glVertex2f(2.50f, 1.50f);
        glVertex2f(2.21f, 0.98f);
        glEnd();

        glPopMatrix();
    }

// ================== REUSABLE BACKGROUND / OBJECT FUNCTIONS ==================
void drawSky()
{
    ///========= SUNNY SKY =========

        glBegin(GL_QUADS);

        // top deep blue
        glColor3ub(120, 200, 255);
        glVertex2f(-15, 10);
        glVertex2f(15, 10);

        // mid sky
        glColor3ub(170, 235, 255);
        glVertex2f(15, 3.8f);
        glVertex2f(-15, 3.5f);

        glEnd();


}

void drawFarHills()
{
    ///========= FAR TERRAIN HILLS==========
        glColor3ub(105, 160, 85);
        drawCircle(-14.5f, 3.5f, 0.8f);
        drawCircle(-12.5f, 3.7f, 1.3f);
        drawCircle(-10.0f, 3.6f, 1.1f);
        drawCircle(-7.5f, 3.8f, 1.3f);
        drawCircle(-5.0f, 3.5f, 1.1f);
        drawCircle(-2.5f, 3.7f, 1.2f);
        drawCircle(0.0f, 3.6f, 1.2f);
        drawCircle(2.5f, 3.8f, 1.3f);
        drawCircle(5.0f, 3.5f, 1.4f);
        drawCircle(7.5f, 3.7f, 1.3f);
        drawCircle(10.0f, 3.6f, 1.5f);
        drawCircle(12.5f, 3.8f, 1.3f);
        drawCircle(15.0f, 3.5f, 1.1f);

        drawCircle(-13.5f, 3.4f, 1.1f);
        drawCircle(-11.0f, 3.5f, 1.2f);
        drawCircle(-8.5f, 3.4f, 1.1f);
        drawCircle(-6.0f, 3.6f, 1.3f);
        drawCircle(-3.5f, 3.4f, 1.0f);
        drawCircle(-1.0f, 3.5f, 1.2f);
        drawCircle(1.5f, 3.4f, 1.1f);
        drawCircle(4.0f, 3.6f, 1.1f);
        drawCircle(6.5f, 3.4f, 1.1f);
        drawCircle(9.0f, 3.5f, 1.2f);
        drawCircle(11.5f, 3.4f, 1.3f);
        drawCircle(14.0f, 3.6f, 1.1f);



}

void drawGround()
{
    ///========= GROUND =========
        glBegin(GL_QUADS);

        // grass just below sky
        glColor3ub(154, 188, 84 );
        glVertex2f(-15, 3.5f);
        glVertex2f(15, 3.8f);

        //  mix zone
        glColor3ub(154, 188, 84);
        glVertex2f(15, 0.0f);
        glVertex2f(-15, 0.0f);


        glEnd();



}

void drawSun()
{
    /// ==========SUN========
         glColor3ub(255, 223, 0);
         drawCircle(9.0f, 8.5f, 0.7f);




}

void drawClouds()
{
    /// ===================== CLOUD 1  ==============
        glColor3ub(255, 255, 255);

        drawCircle(-8.0f, 8.0f, 0.45f);
        drawCircle(-7.6f, 8.1f, 0.55f);
        drawCircle(-7.1f, 8.0f, 0.45f);
        drawCircle(-8.5f, 7.95f, 0.30f);
        drawCircle(-6.7f, 7.95f, 0.30f);

        /// ===================== CLOUD 2  =====
        drawCircle(0.0f+cloud2X, 7.8f, 0.65f);     // left
        drawCircle(0.6f+cloud2X, 7.95f, 0.75f);    // middle
        drawCircle(1.2f+cloud2X, 7.8f, 0.65f);     // right
        drawCircle(-0.5f+cloud2X, 7.7f, 0.35f);    // extreme left
        drawCircle(1.8f+cloud2X, 7.75f, 0.35f);    // extreme right


        ///=============CLOUD 3 ==========

        drawCircle(6.5f + cloudX, 8.3f, 0.8f);
        drawCircle(7.3f + cloudX, 8.5f, 0.9f);
        drawCircle(8.1f + cloudX, 8.3f, 0.8f);
        drawCircle(5.7f + cloudX, 8.2f, 0.5f);
        drawCircle(8.9f + cloudX, 8.2f, 0.5f);

        /// =============== CLOUD 4=========

        drawCircle(11.5f, 8.0f, 0.45f);
        drawCircle(12.0f, 8.15f, 0.55f);
        drawCircle(12.5f, 8.0f, 0.45f);
        drawCircle(11.1f, 7.95f, 0.30f);
        drawCircle(12.9f, 7.95f, 0.30f);


}

void drawMovingBirds()
{
    /// ================= BIRDS =================

        glColor3ub(30,30,30);

        drawBird(bird1X, wave(9.0f));
        drawBird(bird2X, wave(8.5f));
        drawBird(bird3X, wave(7.8f));
        drawBird(bird4X, wave(9.3f));



}

void drawCenterTree()
{
    /// ===================== CENTER TREE =====================

        // tree trunk (slightly more left between houses)
        glColor3ub(150, 75, 30);
        glBegin(GL_POLYGON);
        glVertex2f(-4.6f, 1.8f);   // bottom-left
        glVertex2f(-4.0f, 1.8f);   // bottom-right
        glVertex2f(-4.15f, 4.8f);  // top-right
        glVertex2f(-4.45f, 4.8f);  // top-left
        glEnd();

        //  leaves
        glColor3ub(34, 139, 34);
        //  center base
        drawCircle(wind(-4.25f), 5.1f, 1.2f);
        //  top
        drawCircle(wind(-4.25f), 6.3f, 0.9f);
        //  left top
        drawCircle(wind(-5.0f), 5.8f, 1.0f);
        //  right top
        drawCircle(wind(-3.5f), 5.8f, 1.0f);
        //  left bottom
        drawCircle(wind(-5.1f), 4.9f, 0.9f);
        //  right bottom
        drawCircle(wind(-3.4f), 4.9f, 0.9f);



}

void drawLeftTree()
{
    /// ===================== TREE (LEFT )=====================

        // main trunk
        glColor3ub(150, 75, 30);
        glBegin(GL_POLYGON);
        glVertex2f(-10.6f, 1.8f);
        glVertex2f(-10.0f, 1.8f);
        glVertex2f(-10.2f, 4.6f);
        glVertex2f(-10.5f, 4.6f);
        glEnd();

        /// leaves
        glColor3ub(34, 139, 34);
        // main big center
        drawCircle(wind(-10.35f), 5.6f, 1.75f);
        //  top
        drawCircle(wind(-10.35f), 6.7f, 1.2f);
        //  left
        drawCircle(wind(-11.3f), 5.8f, 1.2f);
        //  right
        drawCircle(wind(-9.4f), 5.8f, 1.2f);
        //  bottom left fill
        drawCircle(wind(-11.1f), 4.9f, 1.1f);
        //  bottom right fill
        drawCircle(wind(-9.6f), 4.9f, 1.1f);



}

void drawHouse1()
{
    /// ===================== HOUSE 1 =====================


        // ---------------- BODY ----------------
        glColor3ub(205, 170, 125); // mud wall
        glBegin(GL_POLYGON);
        glVertex2f(-10.46f, 1.92f);
        glVertex2f(-7.81f, 1.56f);
        glVertex2f(-7.78f, 2.95f);
        glVertex2f(-10.34f, 2.95f);
        glEnd();

        glBegin(GL_POLYGON);
        glVertex2f(-7.98f, 2.95f);
        glVertex2f(-7.81f, 1.56f);
        glVertex2f(-4.30f, 2.02f);
        glVertex2f(-4.35f, 3.04f);
        glVertex2f(-6.21f, 4.89f);
        glEnd();

         // ---------------- ROOF ----------------
        glColor3ub(160, 110, 60); // straw roof
        glBegin(GL_TRIANGLES);
        glVertex2f(-6.21f, 4.89f);
        glVertex2f(-3.71f, 3.07f);
        glVertex2f(-4.35f, 3.04f);
        glEnd();

        glBegin(GL_POLYGON);
        glVertex2f(-10.72f, 2.95f);
        glVertex2f(-9.75f, 4.01f);
        glVertex2f(-8.76f, 4.84f);
        glVertex2f(-6.21f, 4.89f);
        glVertex2f(-7.57f, 2.95f);
        glEnd();


        // ---------------- DOOR ----------------
        glColor3ub(90, 60, 40); // wood
        glBegin(GL_POLYGON);
        glVertex2f(-9.40f, 2.39f);
        glVertex2f(-9.02f, 2.39f);
        glVertex2f(-9.07f, 1.69f);
        glVertex2f(-9.44f, 1.69f);
        glEnd();

        // ---------------- WINDOWS ----------------
        glColor3ub(50, 50, 50); // dark window
        glBegin(GL_POLYGON);
        glVertex2f(-6.69f, 2.45f);
        glVertex2f(-6.69f, 2.10f);
        glVertex2f(-6.29f, 2.12f);
        glVertex2f(-6.29f, 2.48f);
        glEnd();

        glBegin(GL_POLYGON);
        glVertex2f(-5.63f, 2.51f);
        glVertex2f(-5.63f, 2.19f);
        glVertex2f(-5.20f, 2.23f);
        glVertex2f(-5.20f, 2.55f);
        glEnd();


        // ---------------- BASE ----------------
        glColor3ub(120, 90, 60);
        glBegin(GL_POLYGON);
        glVertex2f(-10.72f, 1.95f);
        glVertex2f(-10.74f, 1.70f);
        glVertex2f(-7.80f, 1.25f);
        glVertex2f(-7.81f, 1.56f);
        glEnd();

        glBegin(GL_POLYGON);
        glVertex2f(-7.80f, 1.25f);
        glVertex2f(-7.81f, 1.56f);
        glVertex2f(-4.07f, 2.13f);
        glVertex2f(-4.04f, 1.79f);
        glEnd();



}

void drawHaystackLeft()
{
    ///=============Haystack=============
        glColor3ub(210, 180, 80);
        glBegin(GL_POLYGON);
        glVertex2f(1.3f, 2.55f);
        glVertex2f(3.1f, 2.55f);
        glVertex2f(3.5f, 3.0f);
        glVertex2f(3.9f, 3.9f);
        glVertex2f(2.8f, 5.2f);
        glVertex2f(2.1f, 4.7f);
        glVertex2f(1.6f, 3.8f);
        glVertex2f(1.4f, 3.0f);

        glEnd();

        ///outline
        glColor3ub(120, 90, 40);
        glLineWidth(2.0f);
        glBegin(GL_LINE_STRIP);
        glVertex2f(1.3f, 2.55f);
        glVertex2f(3.1f, 2.55f);
        glVertex2f(3.5f, 3.0f);
        glVertex2f(3.9f, 3.9f);
        glVertex2f(2.8f, 5.2f);
        glVertex2f(2.1f, 4.7f);
        glVertex2f(1.6f, 3.8f);
        glVertex2f(1.4f, 3.0f);
        glEnd();

        /// ===stack details====
        glColor3ub(170, 130, 60);
        glBegin(GL_LINE_STRIP);
        glVertex2f(2.80f, 5.20f);
        glVertex2f(2.21f, 4.62f);
        glVertex2f(1.86f, 3.87f);
        glVertex2f(1.51f, 2.57f);
        glVertex2f(1.65f, 2.57f);
        glVertex2f(1.98f, 3.84f);
        glVertex2f(2.30f, 4.61f);
        glVertex2f(2.80f, 5.20f);

        glEnd();


}

void drawHouse2()
{
    /// ===================== HOUSE 2 =====================

        // ---------------- BODY ----------------
        glColor3ub(205, 170, 125); // mud wall
        glBegin(GL_POLYGON);
        glVertex2f(-2.56f, 5.10f);
        glVertex2f(-3.87f, 3.33f);
        glVertex2f(-3.85f, 2.45f);
        glVertex2f(-0.57f, 1.89f);
        glVertex2f(-0.55f, 3.37f);
        glVertex2f(-0.63f, 3.37f);
        glEnd();

        glBegin(GL_POLYGON);
        glVertex2f(-0.63f, 3.37f);
        glVertex2f(-0.57f, 1.89f);
        glVertex2f(2.07f, 2.67f);
        glVertex2f(2.09f, 3.48f);
        glEnd();

            // ---------------- ROOF ----------------
        glColor3ub(160, 110, 60); // straw roof
        glBegin(GL_TRIANGLES);
        glVertex2f(-3.87f, 3.33f);
        glVertex2f(-4.39f, 3.31f);
        glVertex2f(-2.56f, 5.10f);
        glEnd();

        glBegin(GL_POLYGON);
        glVertex2f(-2.56f, 5.10f);
        glVertex2f(-0.63f, 3.37f);
        glVertex2f(2.35f, 3.50f);
        glVertex2f(0.13f, 5.12f);
        glEnd();


        // ---------------- DOOR ----------------
        glColor3ub(90, 60, 40); // wood
        glBegin(GL_POLYGON);
        glVertex2f(0.51f, 2.22f);
        glVertex2f(0.52f, 2.83f);
        glVertex2f(0.85f, 2.83f);
        glVertex2f(0.85f, 2.22f);
        glEnd();

        // ---------------- WINDOWS ----------------
        glColor3ub(50, 50, 50);
        glBegin(GL_POLYGON);
        glVertex2f(-3.03f, 2.92f);
        glVertex2f(-3.03f, 2.58f);
        glVertex2f(-2.65f, 2.55f);
        glVertex2f(-2.65f, 2.88f);
        glEnd();

        glBegin(GL_POLYGON);
        glVertex2f(-2.22f, 2.86f);
        glVertex2f(-2.22f, 2.56f);
        glVertex2f(-1.80f, 2.48f);
        glVertex2f(-1.80f, 2.81f);
        glEnd();

         // ---------------- BASE ----------------
        glColor3ub(120, 90, 60); // soil base
        glBegin(GL_POLYGON);
        glVertex2f(-0.57f, 1.89f);
        glVertex2f(-3.85f, 2.45f);
        glVertex2f(-4.08f, 2.44f);
        glVertex2f(-4.07f, 2.13f);
        glVertex2f(-0.50f, 1.50f);
        glEnd();

        glBegin(GL_POLYGON);
        glVertex2f(-0.57f, 1.89f);
        glVertex2f(-0.50f, 1.50f);
        glVertex2f(2.29f, 2.44f);
        glVertex2f(2.25f, 2.73f);
        glVertex2f(2.07f, 2.67f);
        glEnd();



}

void drawHaystackRight()
{
    /// ===================== HAYSTACK =====================
        glColor3ub(210, 180, 80);
        glBegin(GL_POLYGON);

        glVertex2f(3.92f, 5.21f);
        glVertex2f(4.61f, 4.73f);
        glVertex2f(5.26f, 3.74f);
        glVertex2f(5.61f, 2.36f);
        glVertex2f(2.21f, 2.37f);
        glVertex2f(2.55f, 3.82f);
        glVertex2f(3.25f, 4.72f);

        glEnd();

        ///OUTLINE
        glColor3ub(120, 90, 40); // darker outline
        glLineWidth(2.0f);

        glBegin(GL_LINE_STRIP);

        glVertex2f(3.92f, 5.21f);
        glVertex2f(4.61f, 4.73f);
        glVertex2f(5.26f, 3.74f);
        glVertex2f(5.61f, 2.36f);
        glVertex2f(2.21f, 2.37f);
        glVertex2f(2.55f, 3.82f);
        glVertex2f(3.25f, 4.72f);
        glVertex2f(3.92f, 5.21f);
        glEnd();

        ///====stack detail lines=====

        glColor3ub(170, 130, 60);
        glBegin(GL_LINE_STRIP);
        glVertex2f(3.92f, 5.21f);
        glVertex2f(3.35f, 4.59f);
        glVertex2f(2.81f, 3.79f);
        glVertex2f(2.49f, 2.37f);
        glVertex2f(2.36f, 2.37f);
        glVertex2f(2.68f, 3.80f);
        glVertex2f(3.31f, 4.69f);
        glVertex2f(3.92f, 5.21f);
        glVertex2f(3.45f, 4.58f);
        glVertex2f(2.96f, 3.80f);
        glVertex2f(2.63f, 2.37f);
        glVertex2f(2.75f, 2.40f);
        glVertex2f(3.09f, 3.75f);
        glVertex2f(3.52f, 4.56f);
        glVertex2f(3.92f, 5.21f);
        glEnd();



}

void drawHouse4()
{
    /// ===================== HOUSE 4 =====================

        // ---------------- ROOF ----------------
        glColor3ub(160, 110, 60);

        glBegin(GL_TRIANGLES);
        glVertex2f(9.03f, 3.95f);
        glVertex2f(8.74f, 3.94f);
        glVertex2f(9.75f, 4.91f);
        glEnd();

        glBegin(GL_POLYGON);
        glVertex2f(9.75f, 4.91f);
        glVertex2f(10.50f, 4.11f);
        glVertex2f(11.60f, 4.20f);
        glVertex2f(11.01f, 4.85f);
        glEnd();

        // ---------------- BODY ----------------
        glColor3ub(205, 170, 125);

        glBegin(GL_POLYGON);
        glVertex2f(9.75f, 4.91f);
        glVertex2f(9.03f, 3.95f);
        glVertex2f(9.03f, 3.38f);
        glVertex2f(10.48f, 3.37f);
        glVertex2f(10.50f, 4.11f);
        glEnd();

        glBegin(GL_POLYGON);
        glVertex2f(10.50f, 4.11f);
        glVertex2f(10.48f, 3.37f);
        glVertex2f(11.45f, 3.79f);
        glVertex2f(11.46f, 4.19f);
        glEnd();

        // ---------------- BASE ----------------
        glColor3ub(120, 90, 60);

        glBegin(GL_POLYGON);
        glVertex2f(9.03f, 3.38f);
        glVertex2f(8.96f, 3.38f);
        glVertex2f(8.96f, 3.29f);
        glVertex2f(10.48f, 3.27f);
        glVertex2f(10.48f, 3.37f);
        glEnd();

        glBegin(GL_POLYGON);
        glVertex2f(10.48f, 3.27f);
        glVertex2f(10.48f, 3.37f);
        glVertex2f(11.45f, 3.79f);
        glVertex2f(11.52f, 3.81f);
        glVertex2f(11.52f, 3.72f);
        glEnd();

        // ---------------- DOOR ----------------
        glColor3ub(90, 60, 40);

        glBegin(GL_POLYGON);
        glVertex2f(11.03f, 3.87f);
        glVertex2f(11.03f, 3.61f);
        glVertex2f(10.87f, 3.54f);
        glVertex2f(10.87f, 3.84f);
        glEnd();

        // ---------------- WINDOWS ----------------
        glColor3ub(50, 50, 50);

        glBegin(GL_POLYGON);
        glVertex2f(9.40f, 3.80f);
        glVertex2f(9.60f, 3.80f);
        glVertex2f(9.60f, 3.60f);
        glVertex2f(9.40f, 3.60f);
        glEnd();

        glBegin(GL_POLYGON);
        glVertex2f(9.77f, 3.80f);
        glVertex2f(9.77f, 3.61f);
        glVertex2f(9.97f, 3.62f);
        glVertex2f(9.97f, 3.80f);
        glEnd();



}

void drawHouse3()
{
    /// ===================== HOUSE 3 =====================

        // ---------------- ROOF ----------------
        glColor3ub(160, 110, 60);

        glBegin(GL_TRIANGLES);
        glVertex2f(8.20f, 4.76f);
        glVertex2f(8.79f, 3.74f);
        glVertex2f(9.15f, 3.72f);
        glEnd();

        glBegin(GL_POLYGON);
        glVertex2f(8.20f, 4.76f);
        glVertex2f(6.53f, 4.71f);
        glVertex2f(5.58f, 3.59f);
        glVertex2f(6.97f, 3.66f);
        glEnd();

        // ---------------- BODY ----------------
        glColor3ub(205, 170, 125);

        glBegin(GL_POLYGON);
        glVertex2f(8.20f, 4.76f);
        glVertex2f(8.79f, 3.74f);
        glVertex2f(8.77f, 3.29f);
        glVertex2f(6.97f, 2.82f);
        glVertex2f(6.97f, 3.66f);
        glEnd();

        glBegin(GL_POLYGON);
        glVertex2f(6.97f, 3.66f);
        glVertex2f(5.72f, 3.61f);
        glVertex2f(5.71f, 3.04f);
        glVertex2f(6.97f, 2.82f);
        glEnd();

        // ---------------- BASE ----------------
        glColor3ub(120, 90, 60);

        glBegin(GL_POLYGON);
        glVertex2f(5.71f, 3.04f);
        glVertex2f(6.97f, 2.82f);
        glVertex2f(6.98f, 2.70f);
        glVertex2f(5.61f, 2.96f);
        glVertex2f(5.61f, 3.06f);
        glEnd();

        glBegin(GL_POLYGON);
        glVertex2f(6.97f, 2.82f);
        glVertex2f(6.98f, 2.70f);
        glVertex2f(8.92f, 3.20f);
        glVertex2f(8.91f, 3.34f);
        glVertex2f(8.77f, 3.29f);
        glEnd();

        // ---------------- DOOR ----------------
        glColor3ub(90, 60, 40);

        glBegin(GL_POLYGON);
        glVertex2f(6.07f, 2.98f);
        glVertex2f(6.07f, 3.34f);
        glVertex2f(6.33f, 3.35f);
        glVertex2f(6.33f, 2.89f);
        glEnd();

        // ---------------- WINDOWS ----------------
        glColor3ub(50, 50, 50);

        glBegin(GL_POLYGON);
        glVertex2f(7.46f, 3.47f);
        glVertex2f(7.70f, 3.53f);
        glVertex2f(7.72f, 3.23f);
        glVertex2f(7.47f, 3.18f);
        glEnd();

        glBegin(GL_POLYGON);
        glVertex2f(7.89f, 3.55f);
        glVertex2f(8.10f, 3.60f);
        glVertex2f(8.10f, 3.32f);
        glVertex2f(7.89f, 3.28f);
        glEnd();



}

void drawGoat2()
{
    /// ===================== GOAT 2 =====================

        // body
        glColor3ub(80, 80, 80);
        glBegin(GL_POLYGON);
        glVertex2f(3.2f, 2.4f);
        glVertex2f(3.7f, 2.4f);
        glVertex2f(3.75f, 2.7f);
        glVertex2f(3.15f, 2.7f);
        glEnd();

        // head
        glColor3ub(60, 60, 60);
        glBegin(GL_POLYGON);
        glVertex2f(3.75f, 2.55f);
        glVertex2f(3.95f, 2.55f);
        glVertex2f(3.95f, 2.75f);
        glVertex2f(3.75f, 2.75f);
        glEnd();

        // legs
        glBegin(GL_LINES);
        glVertex2f(3.25f, 2.4f); glVertex2f(3.25f, 2.1f);
        glVertex2f(3.35f, 2.4f); glVertex2f(3.35f, 2.1f);
        glVertex2f(3.55f, 2.4f); glVertex2f(3.55f, 2.1f);
        glVertex2f(3.65f, 2.4f); glVertex2f(3.65f, 2.1f);
        glEnd();





}

void drawGoat1()
{
    /// ===================== GOAT 1 =====================

        // body
        glColor3ub(120, 90, 60);
        glBegin(GL_POLYGON);
        glVertex2f(2.9f, 2.0f);
        glVertex2f(3.3f, 2.0f);
        glVertex2f(3.35f, 2.3f);
        glVertex2f(2.85f, 2.3f);
        glEnd();

        // head
        glColor3ub(100, 70, 50);
        glBegin(GL_POLYGON);
        glVertex2f(3.35f, 2.15f);
        glVertex2f(3.55f, 2.15f);
        glVertex2f(3.55f, 2.35f);
        glVertex2f(3.35f, 2.35f);
        glEnd();

        // legs
        glBegin(GL_LINES);
        glVertex2f(2.95f, 2.0f); glVertex2f(2.95f, 1.8f);
        glVertex2f(3.05f, 2.0f); glVertex2f(3.05f, 1.8f);
        glVertex2f(3.15f, 2.0f); glVertex2f(3.15f, 1.8f);
        glVertex2f(3.25f, 2.0f); glVertex2f(3.25f, 1.8f);
        glEnd();


}

void drawRightTree()
{
    /// ===================== TREE 3 =====================

        // main trunk
        glColor3ub(150, 75, 30);
        glBegin(GL_POLYGON);
        glVertex2f(8.68f, 4.79f);
        glVertex2f(8.62f, 3.00f);
        glVertex2f(8.89f, 2.95f);
        glVertex2f(9.11f, 3.00f);
        glVertex2f(9.03f, 4.80f);
        glEnd();

        // leaves
        glColor3ub(34, 139, 34);
        // center (moved up)
        drawCircle(wind(8.9f), 5.6f, 1.0f);
        // top
        drawCircle(wind(8.9f), 6.2f, 0.6f);
        // left
        drawCircle(wind(8.3f), 5.8f, 0.6f);
        // right
        drawCircle(wind(9.5f), 5.8f, 0.6f);
        // bottom left (still above trunk)
        drawCircle(wind(8.4f), 5.0f, 0.7f);
        // bottom right
        drawCircle(wind(9.4f), 5.0f, 0.7f);




}


// ================== COMMON SCENE PARTS ==================
void drawCommonVillage()
{
    drawSky();
    drawFarHills();
    drawGround();
    drawSun();
    drawClouds();
    drawMovingBirds();

    drawCenterTree();
    drawLeftTree();

    drawHouse1();
    drawHaystackLeft();
    drawHouse2();
    drawHaystackRight();
    drawHouse4();
    drawHouse3();

    drawGoat2();
    drawGoat1();
    drawRightTree();
}

void drawRiverLayer()
{
    glPushMatrix();
    glTranslatef(1.75f, -0.3f, 0.0f);
    river();
    glPopMatrix();
}

void drawBoatAt(float x, float y, float scale)
{
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);
    boat();
    glPopMatrix();
}

void drawMovingBoats()
{
    drawBoatAt(boatMove1 - 4.0f, 1.0f, 0.20f);
    drawBoatAt(boatMove2x + 1.6f, 5.5f, 0.12f);
}

void drawScene1Farmers()
{
    // Human 1 with purple lungi
    glPushMatrix();
    glTranslatef(-1.75f, 0.0f, 0.0f);
    human(173, 138, 193);
    glPopMatrix();

    // Human 2 with green lungi
    glPushMatrix();
    glTranslatef(1.75f, -0.3f, 0.0f);
    human(30, 160, 70);
    glPopMatrix();
}

void drawPaddyStacks()
{
    drawPaddyBundle(-13.0f, -7.0f, 0.9f);
    drawPaddyBundle(-9.5f, -6.8f, 0.9f);
    drawPaddyBundle(-12.0f, -5.2f, 0.9f);
    drawPaddyBundle(-12.7f, -4.9f, 0.9f);
    drawPaddyBundle(-11.0f, -5.5f, 0.9f);
    drawPaddyBundle(-14.0f, -6.2f, 0.9f);
}

void drawStandingHumanAt(float x, float y, float scale)
{
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);
    human2();
    glPopMatrix();
}

void drawScene2Farmers()
{
    human2();
    drawStandingHumanAt(1.0f, -1.0f, 0.9f);
}

// ================== SCENES ==================
void drawScene1()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    drawCommonVillage();
    drawRiceField();

    drawRiverLayer();
    drawScene1Farmers();
    drawMovingBoats();

    glFlush();
}

void drawScene2()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    drawCommonVillage();
    drawCuttingRiceField();
    drawPaddyStacks();

    drawRiverLayer();
    drawMovingBoats();
    drawScene2Farmers();

    glFlush();
}


void display()
{
    if (currentScene == 1) {
        drawScene1();
    } else {
        drawScene2();
    }

    glutSwapBuffers();
}

int main(int argc, char** argv)
{
    cout << "============================================" << endl;
    cout << "GOLDEN HARVEST: A Rural Life Simulation" << endl;
    cout << "============================================" << endl;
    cout << "CONTROLS:" << endl;
    cout << " Press '<--' - Scene 1: Cutting Crops" << endl;
    cout << " Press '-->' - Scene 2: Bearing Crops" << endl;
    cout << " Press ESC - Exit" << endl;
    cout << " Left Mouse  - Increase boat speed" << endl;
    cout << " Right Mouse - Decrease boat speed" << endl;
    cout << "============================================" << endl;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1200, 800);
    glutInitWindowPosition(200, 20);
    glutCreateWindow("GOLDEN HARVEST: A Rural Life Simulation");

    initGL();

    glutDisplayFunc(display);
    glutSpecialFunc(handleSpecialKeypress);
    glutKeyboardFunc(handleKeypress);
    glutMouseFunc(handleMouse);
    glutTimerFunc(0, update, 0);

    glutMainLoop();
    return 0;
}
