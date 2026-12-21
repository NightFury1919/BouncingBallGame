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
#include <stdio.h>
#include <cstdlib>
using namespace std;

// Random Engine
random_device myEngine;
uniform_real_distribution<double> randomReal(0.0, 1.0);

int main()
{
    int num_bounces = 100;
    int score = 0;
    double bounceMultiplier = 100.0;
    bool keepGoing = true;       // keep running while this is true
    bool gravityOn = true;      // turn on gravity, which changes velocity
    double gravity = 0.15;
    char keyPressed;
    int mouseX, mouseY;
    const int BACKGROUND_COLOR = CYAN;
    const int BALL_RADIUS = 20;
    const int numberWidth = 3;
    string scoreTotal;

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
    Vectordouble slitleftCart;
    Vectordouble slitrightCart;
    Vectordouble position;     // posBall
    Vectordouble prevPosition; // posBallPrev
    Vectordouble velocityBall;     // velBall
    Vectordouble aimingSpot;
    Vectorinteger circleCenter;
    Vectordouble ballNext;
    double slitLeftPolar = 0;
    double slitRightPolar = 50;
    double slitGap = slitRightPolar - slitLeftPolar;
    double positionPolar;
    double PositionAnglePolar;
    double ballNextAnglePolar;
    double ballNextPolar;
    bool gameOver = false;

    // -------------------------------------------------------
    // Dynamic window sizing - fit to screen
    // -------------------------------------------------------
    const int cornerDistance = 10;
    int windowSize = min(getmaxwidth(), getmaxheight()) - 100; // leave a margin
    if (windowSize < 600) windowSize = 600; // minimum usable size

    const int BIG_CIRCLE_RADIUS = (windowSize / 2) - 50;

    circleCenter.x = windowSize / 2;
    circleCenter.y = windowSize / 2;
    // -------------------------------------------------------

    slitleftCart.x = BIG_CIRCLE_RADIUS * cos(slitLeftPolar);
    slitleftCart.y = BIG_CIRCLE_RADIUS * sin(slitLeftPolar);
    slitrightCart.x = BIG_CIRCLE_RADIUS * cos(slitLeftPolar);
    slitrightCart.y = BIG_CIRCLE_RADIUS * sin(slitRightPolar);
    int slitDistance = sqrt(pow((slitrightCart.x - slitleftCart.x), 2) + (pow((slitrightCart.y - slitleftCart.y), 2)));
    scoreTotal = to_string(score);
    string text2 = "Your score is " + scoreTotal;
    string text3 = "Game Over! your score was " + scoreTotal;
    string bouncesLeft = to_string(num_bounces);
    bouncesLeft = string(numberWidth - bouncesLeft.length(), '0') + bouncesLeft;
    string text = "Number of bounces left is " + bouncesLeft;
    enum mode { SET, AIM, READY, MOVING };
    mode shootMode = AIM;

    // Set Initial Velocity
    velocityBall.x = 0;
    velocityBall.y = 0;
    position.x = circleCenter.x;
    position.y = circleCenter.y;

    double ballDistance; // Distance from center of big circle
    double collisionRadius = BIG_CIRCLE_RADIUS - BALL_RADIUS;
    initwindow(windowSize, windowSize, (char*)"Bounce Inside Circle", cornerDistance, cornerDistance);
    setbkcolor(BACKGROUND_COLOR);
    cleardevice();

    // Main Loop - Keep running until user quits (while keepGoing is true)
    while (keepGoing) {
        if (slitDistance <= 5.07960786 || num_bounces == 0)
        {
            position.x = circleCenter.x;
            position.y = circleCenter.y;
            velocityBall.x = 0;
            velocityBall.y = 0;
            text3 = "Game Over! your score was " + scoreTotal;
            outtextxy(windowSize / 2 - 100, 25, (char*)text3.c_str());
            system("pause");
            shootMode = SET;
            gameOver = true;
        }

        setcolor(YELLOW);
        setlinestyle(SOLID_LINE, 0, 5);
        circle(circleCenter.x, circleCenter.y, BIG_CIRCLE_RADIUS);
        setfillstyle(SOLID_FILL, CYAN);
        setcolor(CYAN);
        pieslice(circleCenter.x, circleCenter.y, slitLeftPolar, slitRightPolar, BIG_CIRCLE_RADIUS + 3);
        floodfill(circleCenter.x, circleCenter.y, CYAN);
        setcolor(WHITE);
        scoreTotal = to_string(score);
        text2 = "Your score is " + scoreTotal;
        outtextxy(windowSize - 200, 25, (char*)text2.c_str());
        bouncesLeft = to_string(num_bounces);
        bouncesLeft = string(numberWidth - bouncesLeft.length(), '0') + bouncesLeft;
        text = "Number of bounces left is " + bouncesLeft;
        outtextxy(25, 25, (char*)text.c_str());
        setcolor(CYAN);
        slitLeftPolar += 1;
        slitRightPolar += 1;
        if (slitLeftPolar >= 360)
        {
            slitLeftPolar -= 360;
        }
        if (slitRightPolar > 360)
        {
            slitRightPolar -= 360;
        }
        slitleftCart.x = BIG_CIRCLE_RADIUS * cos(slitLeftPolar);
        slitleftCart.y = BIG_CIRCLE_RADIUS * sin(slitLeftPolar);
        slitrightCart.x = BIG_CIRCLE_RADIUS * cos(slitRightPolar);
        slitrightCart.y = BIG_CIRCLE_RADIUS * sin(slitRightPolar);
        positionPolar = sqrt(((position.x - circleCenter.x) * (position.x - circleCenter.x)) + ((position.y - circleCenter.y) * (position.y - circleCenter.y)));
        PositionAnglePolar = atan((position.y - circleCenter.y) / (position.x - circleCenter.x));
        PositionAnglePolar *= (180 / 3.14159);
        if (shootMode == READY)
        {
            setcolor(WHITE);
            line((int)position.x, (int)position.y, (int)aimingSpot.x, (int)aimingSpot.y);
        }
        // Remember previous position so we can erase it later
        prevPosition.x = position.x;
        prevPosition.y = position.y;
        // Move with velocity
        position.x += velocityBall.x;
        position.y += velocityBall.y;
        if (((position.x - circleCenter.x) * (position.x - circleCenter.x)) + ((position.y - circleCenter.y) * (position.y - circleCenter.y)) >= BIG_CIRCLE_RADIUS * BIG_CIRCLE_RADIUS)
        {
            shootMode = AIM;
            position.x = circleCenter.x;
            position.y = circleCenter.y;
            velocityBall.x = 0;
            velocityBall.y = 0;
            score += 1;
            slitLeftPolar = 0;
            slitRightPolar = ((slitLeftPolar + 50) - (score * 2));
            slitDistance = slitRightPolar - slitLeftPolar;
        }

        // Check for bounce inside big circle

        // Calculate ball's next distance from center of big circle
        ballDistance = sqrt(pow(position.x + velocityBall.x - circleCenter.x, 2) + pow(position.y + velocityBall.y - circleCenter.y, 2));
        ballNext.x = position.x + velocityBall.x;
        ballNext.y = position.y + velocityBall.y;
        ballNextPolar = sqrt((pow(ballNext.x - circleCenter.x, 2) + pow(ballNext.y - circleCenter.y, 2)));
        ballNextAnglePolar = atan((ballNext.y - circleCenter.y) / (ballNext.x - circleCenter.x));
        ballNextAnglePolar *= (180 / 3.14159);
        ballNextAnglePolar = 360 - ballNextAnglePolar;
        if (ballNext.x <= circleCenter.x)
        {
            ballNextAnglePolar -= 180;
        }
        if (ballNext.x > circleCenter.x && ballNext.y < circleCenter.y)
        {
        }
        if (ballNextAnglePolar >= 360 + slitRightPolar)
        {
            ballNextAnglePolar -= 360;
        }
        // is the distance larger than the circle?
        bounceMultiplier = 3.0;
        if (ballDistance > collisionRadius) {
            if (slitRightPolar < slitLeftPolar)
            {
                slitRightPolar += 360;
            }
            if (!(ballNextAnglePolar > slitLeftPolar && ballNextAnglePolar < slitRightPolar))
            {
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
                num_bounces -= 1;
            }
        }

        // If there's gravity, add to y velocity
        if (gravityOn && shootMode == MOVING) {
            velocityBall.y += gravity * bounceMultiplier;
        }

        // Redraw ball
        setlinestyle(SOLID_LINE, 0, 2);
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
                velocityBall.y = velocityBall.y / 3.0;
                velocityBall.x = velocityBall.x / 3.0;
                shootMode = MOVING;
                // Erase aiming line
                setcolor(CYAN);
                setlinestyle(SOLID_LINE, 0, 5);
                line((int)position.x, (int)position.y, (int)aimingSpot.x, (int)aimingSpot.y);
            }

        }//end if kbhit()

        // -------------- Check to see if a mouse was clicked ---------------------
        if (ismouseclick(WM_LBUTTONUP)) {
            getmouseclick(WM_LBUTTONUP, mouseX, mouseY);
            if (shootMode == SET) {
                position.x = mouseX;
                position.y = mouseY;
                if (gameOver == false)
                {
                    shootMode = AIM;
                }
            }
            else if (shootMode == AIM) {
                aimingSpot.x = mouseX;
                aimingSpot.y = mouseY;
                // Draw aiming line
                setcolor(WHITE);
                line((int)position.x, (int)position.y, (int)aimingSpot.x, (int)aimingSpot.y);
                shootMode = READY;
            }
        }//end if ismouseclick
        delay(10);

    } // end while(keepGoing)
    // After while(keepGoing), the game is over
    closegraph(); // shut down the graphics window
    return 0;

} // end main() 
