#ifndef SNAKE_H_INCLUDED
#define SNAKE_H_INCLUDED
#define UP 1
#define DOWN -1
#define RIGHT 2
#define LEFT -2
#define MAX 60

void initGrid(int, int);
void drawGrid();
void drawSnake();
void drawCubes(); //new
void drawFood();
void drawTexture(GLuint texture, float x, float y, float width, float height);
void random(int&, int&);

#endif // SNAKE_H_INCLUDED
