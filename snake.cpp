#include <GL/gl.h>
//#include <GL/glu.h>
#include <GL/glut.h>
#include <stdlib.h>
#include <ctime>
#include "snake.h"
//#include "SOIL.h"
#define CUBE_SIZE 2.0f //new

//GLuint foodTexture;

extern int score;
int gridX, gridY; //grid variable declaration
int snakeLength = 4; // initail snake length

// Define structure for cubes
struct Cube {
    float x, y, z;  // Position of the cube //new
};

bool food = true;
int foodX, foodY;
short shiftDirection = RIGHT;
extern bool gameOver;

Cube cubes[] = {{5, 5, 0}, {10, 15, 0}, {17, 3, 0}, {32, 36, 0} , {20, 29, 0}, {26, 34, 0}, {29, 12, 0}}; // obstacles coordinates
int numCubes = sizeof(cubes) / sizeof(Cube); //new

int snakeX[60]= {20, 20, 20, 20, 20}, snakeY[60]={20, 19, 18, 17, 16}; //snake initial movements and max length

void initGrid(int x, int y)
{
    gridX = x;
    gridY = y;
}

void unit(int, int);
void drawGrid()
{
    for(int x = 0; x<gridX; x++)
    {
        for(int y = 0; y<gridY; y++)
        {
            unit(x, y);
        }

    }

}

void unit(int x, int y)
{
    if(x==0 || y==0 || x==gridX-1 || y==gridY-1)
    {
        glLineWidth(4.0);
        glColor3f(1.0, 0.0, 0.0);
    }
    else
    {
        glLineWidth(1.0);
        glColor3f(1.0, 1.0, 1.0);
    }
    glBegin(GL_LINE_LOOP);
    glVertex2f(x, y);
    glVertex2f(x+1, y);
    glVertex2f(x+1, y+1);
    glVertex2f(x, y+1);

    glEnd();
}

void drawCubes() {
    glColor3f(255.5f, 192.5f, 203.5f);  // new
    for (int i = 0; i < numCubes; ++i) {
        glPushMatrix();
        glTranslatef(cubes[i].x, cubes[i].y, cubes[i].z);
        glutSolidCube(CUBE_SIZE);
        glPopMatrix();
    }
}

/*void drawFood() {
    if (food) {
        random(foodX, foodY);
        food = false;
    }
    drawTexture(foodTexture, foodX, foodY, 1, 1);
}
*/

void drawFood()
{
  if(food)
    random(foodX, foodY);
  food = false;
  glColor3f(1.0, 0.0, 0.0);
  glRectf(foodX, foodY, foodX+1, foodY+1);
}

void drawSnake()
{
    for(int i = snakeLength-1; i > 0; i--)
    {
        snakeX[i] = snakeX[i-1];
        snakeY[i] = snakeY[i-1];
    }
    if(shiftDirection==UP)
        snakeY[0]++;
    else if(shiftDirection==DOWN)
        snakeY[0]--;
    else if(shiftDirection==RIGHT)
        snakeX[0]++;
    else if(shiftDirection==LEFT)
        snakeX[0]--;
        for (int i = 0; i < snakeLength; i++)
        {
            if(i == 0)
                glColor3f(0.0, 1.0, 0.0);
            else
                glColor3f(0.0, 0.0, 1.0);
            glRectd(snakeX[i], snakeY[i], snakeX[i]+1, snakeY[i]+1);
        }


    if(snakeX[0] ==0 || snakeX[0]== gridX-1 || snakeY[0]==0 || snakeY[0] == gridY-1)

    gameOver=true;

    if(snakeX[0]==foodX && snakeY[0]==foodY)
        {
            score++;
            snakeLength++;
            if(snakeLength>MAX)
                snakeLength=MAX;
            food = true;
        }
        for(int j=1;j<snakeLength;j++)
{
        if(snakeX[j]==snakeX[0] && snakeY[j]==snakeY[0])
            gameOver=true;
}

 for (int i = 0; i < numCubes; ++i) { //new
        if (snakeX[0] == cubes[i].x && snakeY[0] == cubes[i].y) { //new
            gameOver = true; //new
        }
    }

}

void random(int &x, int &y)
{
    int _maxX = gridX-2;
    int _maxY = gridY-2;
    int _min = 1;
    srand(time(NULL));
    x = _min + rand() % (_maxX - _min);
    y = _min + rand() % (_maxY - _min);
}
