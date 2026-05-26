#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <math.h>
#include <stdlib.h>
#define HEIGHT 40
#define WIDTH 100
#define STRINGSIZE (WIDTH * HEIGHT + HEIGHT + 1)
#define POINTS 8
#define PI 3.14159265358979323846
#define Z_OFFSET 2.0f
#define ROTATION_SPEED (PI / 120.0f)
#define CHARTODRAW '#'


typedef struct{
	float x;
	float y;
	float z;
} Point3D;


typedef struct{
	float x;
	float y;
} Point2D;


void clearScreen(char screen[][WIDTH]){
	fputs("\033[2J\033[H", stdout);
	memset(screen, ' ', WIDTH * HEIGHT);
}


void renderScreenToTerminal(char screen[][WIDTH]){
	int row, col, index;
	char printBuffer[STRINGSIZE];
	for(row = 0; row < HEIGHT; row++){
		for(col = 0; col < WIDTH; col++){
			index = row * (WIDTH + 1) + col;
			printBuffer[index] = screen[row][col];
		}
		printBuffer[index + 1] = '\n'; 
	}
	printBuffer[index + 2] = '\0';
       	fputs(printBuffer, stdout);	
}


int getScreenX(float x){
	return (int)((x+1.0f) / 2.0f * WIDTH);
}


int getScreenY(float y){
	return (int)(HEIGHT - (y + 1.0f) / 2.0f * HEIGHT);
}


void drawPoint(char screen[][WIDTH], int x, int y, char c){
	if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) screen[y][x] = c;
}


Point3D rotateY(Point3D point, float angle){
	Point3D rotated;
	rotated.x = point.x * cos(angle) - point.z * sin(angle);
	rotated.y = point.y;
	rotated.z = point.x * sin(angle) + point.z * cos(angle);
	return rotated;
}


Point2D projectTo2D(Point3D point){
	Point2D projected;
	float z_perspektive = point.z + Z_OFFSET;
	projected.x = point.x / z_perspektive;
	projected.y = point.y / z_perspektive;
	return projected;
}


void drawLine(Point2D p1, Point2D p2, char screen[][WIDTH]){
	int x1 = getScreenX(p1.x);
	int y1 = getScreenY(p1.y);
	int x2 = getScreenX(p2.x);
	int y2 = getScreenY(p2.y);
	int dx = abs(x2 - x1);
	int dy = abs(y2 - y1);
	int sx = (x1 > x2) ? -1 : 1;
	int sy = (y1 > y2) ? -1 : 1;
	int err = dx - dy;
	int current_x = x1;
	int current_y = y1;
	while(1){
		drawPoint(screen, current_x, current_y, CHARTODRAW);
		if (current_x == x2 && current_y == y2){
			break;
		}
		int e2 = 2 * err;
		if (e2 >= -dy){
			err -= dy;
			current_x += sx;
		}

		if (e2 <= dx){
			err += dx;
			current_y += sy;
		}
	}
}


void fillPointsToScreen(Point3D points[POINTS], char screen[][WIDTH], float angle){
	Point2D projected_points[POINTS];

	for(int i = 0; i < POINTS; i++){
		Point3D rotated = rotateY(points[i], angle);
		projected_points[i] = projectTo2D(rotated);
	}

	int edges[12][2] = {
		{0, 1}, {1, 2}, {2, 3}, {3, 0},
		{4, 5}, {5, 6}, {6, 7}, {7, 4},
		{0, 4}, {1, 5}, {2, 6}, {3, 7}
	};

	for (int i = 0; i < 12; i++){
		int start_index = edges[i][0];
		int end_index = edges[i][1];

		Point2D p1 = projected_points[start_index];
		Point2D p2 = projected_points[end_index];
		drawLine(p1, p2, screen);
	}
}


int main(){
	char screen[HEIGHT][WIDTH];
	Point3D points[POINTS] = {
        	{0.5f, 0.5f, 0.5f}, 
        	{-0.5f, 0.5f, 0.5f}, 
        	{-0.5f, -0.5f, 0.5f}, 
        	{0.5f, -0.5f, 0.5f},

        	{0.5f, 0.5f, -0.5f}, 
        	{-0.5f, 0.5f, -0.5f}, 
        	{-0.5f, -0.5f, -0.5f}, 
        	{0.5f, -0.5f, -0.5f},
    	};
	
	float angle = 0;

	while(1){
		clearScreen(screen);
		angle += ROTATION_SPEED;
		fillPointsToScreen(points, screen, angle);
		renderScreenToTerminal(screen);
		usleep(8000);
	}
	return 0;
}
