// tri1.cpp : Defines the entry point for the console application.
//


#include <stdlib.h>
#include "glut.h"
#include "GLAUX.h"

#include <math.h> 
#pragma comment(lib,"GLAUX")
#pragma comment(lib,"legacy_stdio_definitions")

unsigned int texture;
AUX_RGBImageRec* image;

int i, j, alpha = 0, beta = 0;


int lastX = 0, lastY = 0;
bool dragging = false;
int pivotIndex = 0; 

GLfloat B1[3] = { 1.0f, 1.0f, 0.0f };
GLfloat B2[3] = { 1.0f, 0.0f, 0.0f };
GLfloat B3[3] = { 0.0f, 1.0f, 0.0f };

void   reshape(int width, int height)
{
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45, 1, 1, 40000);
    glMatrixMode(GL_MODELVIEW);
}

void   display(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity(); 
    glTranslated(0, 0, -3.5);

glPushMatrix();
    GLfloat *point;
    switch (pivotIndex) {
    case 0: point = B1; break;
        case 1: point = B2; break;
        case 2: point = B3; break;
        default: point = B1; break;
    };
    glTranslatef(point[0], point[1], point[2]);
    //вращаемся вокруг осей Х и Y
    glRotated(alpha, 0, 1, 0);
    glRotated(beta, -1, 0, 0);
    glTranslatef(-point[0], -point[1], -point[2]);
   

    GLfloat BlueCol[3] = { 0,0,1 };
    
    glEnable(GL_TEXTURE_2D);    // включает текстуру
    glColor3ub(190, 194, 12);
    glNormal3f(0, 0, 1);
    glBindTexture(GL_TEXTURE_2D, texture);

    glBegin(GL_TRIANGLES);
   
    glTexCoord2d(0, 0); glVertex3f(0.0, 0.0, 0.0);
    glTexCoord2d(1, 1); glVertex3f(1.0, 1.0, 0.0);
    glTexCoord2d(0, 1); glVertex3f(0.0, 1.0, 0.0);
   // glTexCoord2d(0, 0); glVertex3f(1.0, 0.0, 0.0);
    glEnd();

    glBegin(GL_TRIANGLES);

    glTexCoord2d(1, 0); glVertex3f(1.0, 0.0, 0.0);
    glTexCoord2d(1, 1); glVertex3f(1.0, 1.0, 0.0);
    glTexCoord2d(0, 0); glVertex3f(0.0, 0.0, 0.0);
    // glTexCoord2d(0, 0); glVertex3f(1.0, 0.0, 0.0);
    glEnd();
    glDisable(GL_TEXTURE_2D);
    glPopMatrix();
    glutSwapBuffers();
}

void Keyboard(unsigned char key, int x, int y)
{

    if (key == VK_ESCAPE)
        exit(0);
    if (key == '1') {
       
        pivotIndex = 0;
        glutPostRedisplay(); } 
    else if (key == '2') { 
        pivotIndex = 1;
        glutPostRedisplay(); } 
    else if (key == '3') { 
        pivotIndex = 2;
        glutPostRedisplay(); }

}


void Mouse(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_DOWN) {
            dragging = true;
            lastX = x;
            lastY = y;
        }
        else {
            dragging = false;
        }
    }
}
void Motion(int x, int y)
{
    if (dragging) {
        int dx = x - lastX;
        int dy = y - lastY;
       
        alpha += dx;
        beta += dy;
        lastX = x;
        lastY = y;
        glutPostRedisplay();
    }
}


int main(int argc, char* argv[])
{
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitWindowSize(512, 512);
    glutInitWindowPosition(50, 10);
    glutCreateWindow("Test");

    glClearColor(0, 0, 1, 1.0);
    glShadeModel(GL_FLAT);
    glClearDepth(1.0);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_COLOR_MATERIAL);
    // light 
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    float pos[4] = { 0,0,100,1 };
    float dir[3] = { -1,-1,-1 };
    GLfloat mat_specular[] = { 1,1,1,1 };
    glLightfv(GL_LIGHT0, GL_POSITION, pos);
    glLightfv(GL_LIGHT0, GL_SPOT_DIRECTION, dir);
    glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_TRUE);

    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 128.0);

    image = auxDIBImageLoad("t1.bmp");
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glPixelZoom(1, 1);
    glGenTextures(1, &texture);

    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGB, image->sizeX, image->sizeY, GL_RGB, GL_UNSIGNED_BYTE, image->data);
   // glMatrixMode(GL_MODELVIEW);
    glutReshapeFunc(reshape);
    glutDisplayFunc(display);
    glutKeyboardFunc(Keyboard);
    
    glutMouseFunc(Mouse);
    glutMotionFunc(Motion);

    glutMainLoop();
    return 0;
}

