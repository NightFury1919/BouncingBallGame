// game-elements.cpp - Yellow Bullet
//
// This program illustrates some simple game elements
// 
// Controls:
// G - Toggle Gravity
// Q or ESC - Quit
// Space Bar - Shoot
// Click to set & aim

//Add code comment to watch GIT work.

#include "graphics.h"
#include <random>
#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

// Random Engine
random_device myEngine;
uniform_real_distribution<double> randomReal(0.0, 1.0);

int main()
{
	double bounceMultiplier = 1.0;
	bool keepGoing = true;       // keep running while this is true
	bool gravityOn = true;      // turn on gravity, which changes velocity
	double gravity = 0.15;
	char keyPressed;
	int mouseX, mouseY;
	const int BACKGROUND_COLOR = CYAN;
	const int BIG_CIRCLE_RADIUS = 450;
	const int BALL_RADIUS = 20;
	// Variables to keep track of position, previous position,
	// and velocity
	struct Vectordouble {
		double x;
		double y;
	};
	struct Vectorinteger {
		int x;
		int y;
	};
	Vectordouble position;     // posBall
	Vectordouble prevPosition; // posBallPrev
	Vectordouble velocityBall;     // velBall
	Vectordouble aimingSpot; 
	Vectorinteger circleCenter; 
	// aimPos  // Aiming location    

	enum mode { SET, AIM, READY, MOVING };
	mode shootMode = AIM;

	// Set Initial Velocity
	velocityBall.x = 0;
	velocityBall.y = 0;
	circleCenter.x = 500;
	circleCenter.y = 500;
	//struct movingObject {
	//	double x, y, prevX, prevY;
	//	double xVel, yVel;
	//};

	
	position.x = circleCenter.x;
	position.y = circleCenter.y;
	const int cornerDistance = 10;
	const int windowSize = 1000;
	double ballDistance; // Distance from center of big circle
	double collisionRadius = BIG_CIRCLE_RADIUS - BALL_RADIUS;
	initwindow(windowSize, windowSize, (char*)"Bounce Inside Circle", cornerDistance, cornerDistance);
	setbkcolor(BACKGROUND_COLOR);
	cleardevice();

	// Draw a big yellow circle
	setcolor(YELLOW);
	circle(circleCenter.x, circleCenter.y, BIG_CIRCLE_RADIUS);
	// Main Loop - Keep running until user quits (while keepGoing is true)
	while (keepGoing) {
		// Remember previous position so we can erase it later
		prevPosition.x = position.x;
		prevPosition.y = position.y;
		// Move with velocity
		position.x += velocityBall.x;
		position.y += velocityBall.y;
		

		// Check for bounce inside big circle

		// Calculate ball's next distance from center of big circle at 500, 500
		ballDistance = sqrt(pow(position.x + velocityBall.x - circleCenter.x, 2) + pow(position.y + velocityBall.y - circleCenter.y, 2));
		// is the distance larger than the circle?
		bounceMultiplier = 1.0;
		if (ballDistance > collisionRadius) {
			bounceMultiplier = 0.0;

			Vectordouble normal;
			normal.x = circleCenter.x - position.x;
			normal.y = circleCenter.y - position.y;
			double normalLength = sqrt(pow(normal.x, 2) + (pow(normal.y, 2)));
			Vectordouble unitNormal;
			unitNormal.x = normal.x / normalLength;
			unitNormal.y = normal.y / normalLength;

			// Add vectors together, multiply by speed to keep original speed
			double ballDotProduct = (velocityBall.x * unitNormal.x) + (velocityBall.y * unitNormal.y);
			velocityBall.x = (velocityBall.x - (2 * ballDotProduct * unitNormal.x));
			velocityBall.y = (velocityBall.y - (2 * ballDotProduct * unitNormal.y));

			// Draw a perpendicular line to see if bounce looks correct
			//line(position.x, position.y, 500, 500);
		}  //end if(ballDistance)
		// If there's gravity, add to y velocity
		if (gravityOn && shootMode == MOVING) {
			velocityBall.y += gravity * bounceMultiplier;
		}

		// Redraw ball
		setcolor(BACKGROUND_COLOR);
		circle(int(prevPosition.x), int(prevPosition.y), BALL_RADIUS);
		setcolor(WHITE);
		circle((int)position.x, (int)position.y, BALL_RADIUS);

		// -------------- Check to see if a key has been pressed ---------------------
		if (kbhit()) {
			keyPressed = getch();

			// KEY: Q or ESC pressed
			if (keyPressed == 'q' || keyPressed == 'Q' || keyPressed == 0x1b) {  // q - quit, 0x1b is ESC key
				keepGoing = false;
			}// end if (Q)

			// Toggle Gravity with G key
			if (keyPressed == 'g' || keyPressed == 'G')
				gravityOn = !gravityOn;

			if (keyPressed == ' ' && shootMode == READY) {
				velocityBall.x = (aimingSpot.x - position.x) / 10.0;
				velocityBall.y = (aimingSpot.y - position.y) / 10.0;
				velocityBall.y = velocityBall.y / 5;
				velocityBall.x = velocityBall.x / 5;
				//velocityBall.x = 0;
				//velocityBall.y = 0;
				shootMode = MOVING;
				// Erase aiming line
				setcolor(CYAN);
				line((int)position.x, (int)position.y, (int)aimingSpot.x, (int)aimingSpot.y);

			}

		}//end if kbhit()

		// -------------- Check to see if a mouse was clicked ---------------------
		if (ismouseclick(WM_LBUTTONUP)) {
			getmouseclick(WM_LBUTTONUP, mouseX, mouseY);
			if (shootMode == SET) {
				position.x = mouseX;
				position.y = mouseY;
				shootMode = AIM;
			}
			else if (shootMode == AIM) {
				aimingSpot.x = mouseX;
				aimingSpot.y = mouseY;
				// Draw aiming line
				setcolor(WHITE);
				line((int)position.x, (int)position.y, (int)aimingSpot.x, (int)aimingSpot.y);
				shootMode = READY;
			}
		}//end if ismouseclick()

		delay(10);
	} // end while(keepGoing)

	// After while(keepGoing), the game is over

	closegraph(); // shut down the graphics window
	return 0;
} // end main() 