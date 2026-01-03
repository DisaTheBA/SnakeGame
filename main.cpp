#include <windows.h> // Include this header for Windows compatibility
#include <GL/gl.h> //include opengl header
//#include <GL/glu.h> //
#include <GL/glut.h> // Include GLUT header
#include "snake.h" //includer header file with user defined functions
#include "SOIL.h" //include texture library, renders textures
#include <stdlib.h> //include c/cpp standard library
#define COLUMNS 40  //defining columns for game grid
#define ROWS 40 //defining rows for game grid
#define FPS 10 //
#define CUBE_SIZE 2.0f //defining cube size for obstacles


//Global variable declaration
//extern GLuint foodTexture;  // for food texture apple image
extern short shiftDirection; // for movement of snake direction
bool gameOver = false; //defining game state as fasle
int score = 0; //score for food eaten by snake
void timer_callback(int);
void display_callback();
void reshape_callback(int, int);
void keyboard_callback(int, int, int);

void init() //clears color buffer and initiates grid
{
    glClearColor(0.0, 0.0, 0.0, 1.0);
    initGrid(COLUMNS, ROWS);

}

 /*void loadTextures() {

    foodTexture = SOIL_load_OGL_texture("food_texture.png", SOIL_LOAD_AUTO, SOIL_CREATE_NEW_ID, SOIL_FLAG_INVERT_Y);
}
*/

/*void drawTexture(GLuint texture, float x, float y, float width, float height) {
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texture);
    glBegin(GL_QUADS);
    glTexCoord2f(0, 0); glVertex2f(x, y);
    glTexCoord2f(1, 0); glVertex2f(x + width, y);
    glTexCoord2f(1, 1); glVertex2f(x + width, y + height);
    glTexCoord2f(0, 1); glVertex2f(x, y + height);
    glEnd();
    glDisable(GL_TEXTURE_2D);
}
*/
int main(int argc, char** argv) {
    glutInit(&argc, argv); // Initialize GLUT
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH); //initiates dispaly mode to display all contents and window
    glutInitWindowSize(600, 500);
    glutCreateWindow("Simple Snake"); // Create a window with the given title
    glEnable(GL_DEPTH_TEST); // enables depth testing
    glutDisplayFunc(display_callback); // Set the display function
    glutReshapeFunc(reshape_callback);
    glutTimerFunc(0, timer_callback, 0);
    glutSpecialFunc(keyboard_callback);
    init(); //initiates all needed shaders for window
    glutMainLoop(); // Enter the GLUT event loop
    return 0;
}

int index=0;
void display_callback() //consists of all objects drawn in window
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); //clears the color buffer and depth buffer in order to render
    glLoadIdentity();
    drawGrid();
    drawSnake();
    drawFood();
    drawCubes();

    glutSwapBuffers();
    if(gameOver)
    {
        char yourScore[10];
        itoa(score, yourScore, 10);

        char text[50] = "Your score: ";
        strcat(text, yourScore);
        MessageBox(NULL,text, "GAME OVER!!", 0);
        exit(0);
    }
}

void reshape_callback(int w, int h)
{
    glViewport(0, 0, (GLsizei)w, (GLsizei)h); //normalizes the PC coordinates to the window coordinates
    glMatrixMode(GL_PROJECTION); //projection matrix to scale snake and food to appopriate size
    glLoadIdentity();
    glOrtho(0.0, COLUMNS, 0.0, ROWS, -1.0, 1.0); //for orthographic view of snake window
    glMatrixMode(GL_MODELVIEW); //matrix mode is set to modelview for matrix operations
}

void timer_callback(int)
{
    glutPostRedisplay();  //redisplaying function of window for game
    glutTimerFunc(1000/FPS, timer_callback, 0); //speed of snake movement
}


void keyboard_callback(int key, int, int) //initializing movements of snake with arrow keys
{
    switch(key)
    {
        case GLUT_KEY_UP:
            if(shiftDirection!=DOWN)
                shiftDirection = UP;
            break;

        case GLUT_KEY_DOWN:
        if(shiftDirection!=UP)
            shiftDirection = DOWN;
        break;

        case GLUT_KEY_RIGHT:
        if(shiftDirection!=LEFT)
            shiftDirection = RIGHT;
        break;

        case GLUT_KEY_LEFT:
        if(shiftDirection!=RIGHT)
            shiftDirection = LEFT;
        break;
    }

}
