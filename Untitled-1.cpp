//============================================================================
// Name        : .cpp
// Author      : Sibt ul Hussain
// Version     :
// Copyright   : (c) Reserved
// Description : Basic 2D game of Centipede...
//============================================================================

#ifndef CENTIPEDE_CPP_
#define CENTIPEDE_CPP_
#include "util.h"
#include <iostream>
#include<string>
#include<cmath> 
#include <cstdlib> 
#include <ctime> 
using namespace std;

// seed the random numbers generator by current time (see the documentation of srand for further help)...

/* Function sets canvas size (drawing area) in pixels...
 *  that is what dimensions (x and y) your game will have
 *  Note that the bottom-left coordinate has value (0,0) and top-right coordinate has value (width-1,height-1)
 * */
void SetCanvasSize(int width, int height) {
	glMatrixMode (GL_PROJECTION);
	glLoadIdentity();
	glOrtho(0, width, 0, height, -1, 1); // set the screen size to given width and height.
	glMatrixMode (GL_MODELVIEW);
	glLoadIdentity();
}
int score=0;
int lives=3;


class Brick {
public:
    int r; 
    int c; 
    int startingx; 
    int strtingy; 
    int brickw; 
    int brickh; 
	ColorNames color;
	bool* destroyed;

	


    Brick(int r1, int c1, int x, int y, int width, int height)
     {
			r=r1;
			c=c1;
			startingx=x;
			strtingy=y;
			brickw=width;
			brickh=height;

       destroyed = new bool[r * c];
        for (int i = 0; i < r * c; ++i) 
		{
            destroyed[i] = false;
		}
		}

    void drawBricks() {
    for (int i = 0; i < r; ++i) {
        for (int j = 0; j < c; ++j) {
            int x = startingx + j * (brickw ); // Calculate X-coordinate for current brick
            int y = strtingy - i * (brickh ); // Calculate Y-coordinate for current brick

            // Determine color based on row index
            
            switch (i % 5) { // Assuming there are 5 colors available
                case 0:
                    color = YELLOW;
                    break;
                case 1:
                    color = RED;
                    break;
                case 2:
                    color = BLUE;
                    break;
                case 3:
                    color = DEEP_PINK;
                    break;
                case 4:
                    color = GREEN;
                    break;
            }

           if (!destroyed[i * c + j]) {
                    DrawRectangle(x, y, brickw, brickh, colors[color]);
                }
        }
    }
}
bool brickCollisionWithBall(int xball, int yball) {
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            if (!destroyed[i * c + j]) { // Check if brick is not destroyed
                // Calculate brick coordinates
                int brickX = startingx + j * (brickw);
                int brickY = strtingy - i * (brickh);

                // Check collision with each brick
                if (xball >= brickX && xball <= brickX + brickw &&
                    yball >= brickY && yball <= brickY + brickh) {
                    destroyed[i * c + j] = true; 
					score++;// Mark brick as destroyed
                    return true; // Collision detected
                }
            }
        }
    }
    return false; // No collision detected
}
//    bool isBrickDestroyed(int row, int c) const {
//         return destroyed[row * this->c + c];
//     }

~Brick() {
        delete[] destroyed;
    }
};













class Pedal {
	public:
    int x;

    Pedal(int x1) {
        x = x1;
        
    }
	void setX(int newX) {
        x = newX;
    }

    void drawpedal() {
        DrawRoundRect(x,100,110,25,colors[LIME_GREEN],20);
    }
	int getX()
	{
		return x;
	}

    
};
// Pedal p(300);
// Brick brick(7, 11, 0, 750, 92, 30);



class Ball {
public:
    int x;
    int y;
    int radius;
    int xspeed;
    int yspeed;


    Ball(int x1,int y1, int r1, int sx, int sy)
	{
        x=x1;
		y=y1;
		radius=r1;
		xspeed=sx;
		yspeed=sy;
	}

    void drawBall() {

        DrawCircle(x, y, radius, colors[BLUE]);
    }

    void moveball(Brick &Brick) {
      //diagonal
        x = x+xspeed;
        y = y+yspeed;
        
      //  Check if ball hits the walls
        if (x  <= 0 || x  >= 1020) {
            xspeed = -xspeed; // Reverse horizontal speed
        }
        if ( y  <= 0||y  >= 840) {
            yspeed = -yspeed; // Reverse vertical speed
        }
		//for y range 100 to 125 as height is 25 and y is constant at 100 if in between occur and reverse it 
		//for x as pedal length is set as 110 and getter value if it occur between then collision occur
		 if (x  <= game.p.getX() + 110 && x  >= game.p.getX() &&
              y  <= 125 && y  >= 100) {
        yspeed = -yspeed; // Reverse vertical speed
    }
//heree i send x and y cordinates of ball to check collision if true then reverse direction of ball
	if (game.brick.brickCollisionWithBall(x, y)) {
        yspeed = -yspeed; 
	}
	
		// if(y <= 0 )
		// {
		// 	lives--;
		// 	x=400;
		// 	y=400;
		// 	if(lives==0)
		// 	exit(0);
		// }
    }
};

//Ball ball(400, 400, 15, 3, 3);

class Game
{
	public:
	Pedal p;
	Brick brick;
	Ball ball;
	Game() : ball(400, 400, 15, 3, 3), p(300), brick(7, 11, 0, 750, 92, 30) {}
	

};
Game game;

void MouseMoved(int x, int y) {
	game.p.setX(x);
	//glutPostRedisplay();
	
}










void MousePressedAndMoved(int x, int y) {

   
	glutPostRedisplay();
}







int dx=400;
void GameDisplay()/**/{
	

	glClearColor(0/*Red Component*/, 0,	//148.0/255/*Green Component*/,
			0.0/*Blue Component*/, 0 /*Alpha component*/); // Red==Green==Blue==1 --> White Colour
	glClear (GL_COLOR_BUFFER_BIT); //Update the colors
	//Fire Gun
	
	
	DrawString( 50, 800, "SCORE: " + to_string(score), colors[MISTY_ROSE]);
	DrawString( 900, 800, "Lives: " + to_string(lives), colors[RED]);
	
	game.p.drawpedal();
    
   game. brick.drawBricks();
	 game.ball.drawBall(); // Draw the ball
	 
	game.ball.moveball(game.brick); // Update ball position
   
	
	glutSwapBuffers(); // do not modify this line..

}






/*
 * Main Canvas drawing function.
 * */




void NonPrintableKeys(int key, int x, int y) {
	if (key
			== GLUT_KEY_LEFT /*GLUT_KEY_LEFT is constant and contains ASCII for left arrow key*/) {
		// what to do when left key is pressed...
		

	} else if (key
			== GLUT_KEY_RIGHT /*GLUT_KEY_RIGHT is constant and contains ASCII for right arrow key*/) {
	dx++;

	} else if (key
			== GLUT_KEY_UP/*GLUT_KEY_UP is constant and contains ASCII for up arrow key*/) {

	}

	else if (key
			== GLUT_KEY_DOWN/*GLUT_KEY_DOWN is constant and contains ASCII for down arrow key*/) {

	}

	/* This function calls the Display function to redo the drawing. Whenever you need to redraw just call
	 * this function*/

	glutPostRedisplay();

}

/*This function is called (automatically) whenever any printable key (such as x,b, enter, etc.)
 * is pressed from the keyboard
 * This function has three argument variable key contains the ASCII of the key pressed, while x and y tells the
 * program coordinates of mouse pointer when key was pressed.
 * */
void PrintableKeys(unsigned char key, int x, int y) {
	if (key == 27/* Escape key ASCII*/) {
		exit(1); // exit the program when escape key is pressed.
	}

	if (key == 'b' || key == 'B') //Key for placing the bomb
			{
		//do something if b is pressed
		cout << "b pressed" << endl;

	}
	glutPostRedisplay();
}

/*
 * This function is called after every 1000.0/FPS milliseconds
 * (FPS is defined on in the beginning).
 * You can use this function to animate objects and control the
 * speed of different moving objects by varying the constant FPS.
 *
 * 
 * 
 * */
void Timer(int m) {



    game.ball.moveball(game.brick);
	// implement your functionality here

	// once again we tell the library to call our Timer function after next 1000/FPS
	glutPostRedisplay();
	glutTimerFunc(1000.0/60, Timer, 0);
	//GameDisplay();
	

}


/*This function is called (automatically) whenever your mouse moves witin inside the game window
 *
 * You will have to add the necessary code here for finding the direction of shooting
 *
 * This function has two arguments: x & y that tells the coordinate of current position of move mouse
 *
 * */















/*This function is called (automatically) whenever your mouse button is clicked witin inside the game window
 *
 * You will have to add the necessary code here for shooting, etc.
 *
 * This function has four arguments: button (Left, Middle or Right), state (button is pressed or released),
 * x & y that tells the coordinate of current position of move mouse
 *
 * */
void MouseClicked(int button, int state, int x, int y) {

	if (button == GLUT_LEFT_BUTTON) // dealing only with left button
			{
		cout << GLUT_DOWN << " " << GLUT_UP << endl;

	} else if (button == GLUT_RIGHT_BUTTON) // dealing with right button
			{
			cout<<"Right Button Pressed"<<endl;

	}
	glutPostRedisplay();
}
/*
 * our gateway main function
 * */
int main(int argc, char*argv[]) {

	int width = 1020, height = 840; // i have set my window size to be 800 x 600

	InitRandomizer(); // seed the random number generator...
	glutInit(&argc, argv); // initialize the graphics library...
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA); // we will be using color display mode
	glutInitWindowPosition(50, 50); // set the initial position of our window
	glutInitWindowSize(width, height); // set the size of our window
	glutCreateWindow("OOP Project"); // set the title of our game window
	SetCanvasSize(width, height); // set the number of pixels...

	// Register your functions to the library,
	// you are telling the library names of function to call for different tasks.
	//glutDisplayFunc(display); // tell library which function to call for drawing Canvas.

	glutDisplayFunc(GameDisplay); // tell library which function to call for drawing Canvas.
	glutSpecialFunc(NonPrintableKeys); // tell library which function to call for non-printable ASCII characters
	glutKeyboardFunc(PrintableKeys); // tell library which function to call for printable ASCII characters
	// This function tells the library to call our Timer function after 1000.0/FPS milliseconds...
	glutTimerFunc(1000.0, Timer, 0);

	glutMouseFunc(MouseClicked);
	glutPassiveMotionFunc(MouseMoved); // Mouse
	glutMotionFunc(MousePressedAndMoved); // Mouse

	// now handle the control to library and it will call our registered functions when
	// it deems necessary...
	glutMainLoop();
	return 1;
}
#endif /* AsteroidS_CPP_ */