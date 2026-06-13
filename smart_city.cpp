
#include <GL/glut.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define PI 3.14159265

// ---- Scene mode constants ----
#define MODE_DAY    0
#define MODE_NIGHT  1
#define MODE_RAIN   2
#define MODE_SUNSET 3
#define MODE_FOGGY  4


int isNight = 0;
int sceneMode = MODE_DAY;

// cloud positions
float cloud1x = 100.0f;
float cloud2x = 350.0f;
float cloud3x = 620.0f;

// Rain variables
#define NUM_RAINDROPS 200
float rainX[NUM_RAINDROPS];
float rainY[NUM_RAINDROPS];
float rainSpeed[NUM_RAINDROPS];

// Sunset variables 
float sunsetY = 420.0f;
float sunsetSpeed = 0.08f;


#define MAX_VEHICLES 5

// Lane 1: Left-to-Right
float lane1X[MAX_VEHICLES];        // x positions of vehicles
int   lane1Type[MAX_VEHICLES];     // 0=red car, 1=blue car, 2=green car, 3=bus, 4=police car
float lane1Speed = 2.0f;
float lane1CarWidth = 80.0f;
float lane1CarHeight = 45.0f;
int   lane1Count = 0;              // current number of cars in lane 1

// Lane 2: Right-to-Left 
float lane2X[MAX_VEHICLES];        // x positions of vehicles
int   lane2Type[MAX_VEHICLES];     // 0=yellow car, 1=cyan car, 2=white car, 3=bus, 4=police car
float lane2Speed = 2.2f;
float lane2CarWidth = 80.0f;
float lane2CarHeight = 45.0f;
int   lane2Count = 0;              // current number of cars in lane 2

// plane position
float planeX = -100.0f;
float planeX2 = 1200.0f;
bool plane2Active = false;

// for smooth animation
float cloudSpeed = 0.3f;
float planeSpeed = 0.6f;
float planeSpeed2 = 0.5f;

// window size
int winW = 900;
int winH = 600;

// animation timer
int tick = 0;

// train position
float trainX = -600.0f;
float trainSpeed = 1.5f;



// draw a filled circle

void drawCircle(float cx, float cy, float r, int segments)
{
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= segments; i++)
    {
        float angle = 2.0f * PI * i / segments;
        glVertex2f(cx + r * cos(angle), cy + r * sin(angle));
    }
    glEnd();
}

// draw a circle outline (for moon crescent effect)
void drawCircleOutline(float cx, float cy, float r, int segments)
{
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i <= segments; i++)
    {
        float angle = 2.0f * PI * i / segments;
        glVertex2f(cx + r * cos(angle), cy + r * sin(angle));
    }
    glEnd();
}

// draw a filled rectangle (x, y, width, height)
void drawRect(float x, float y, float w, float h)
{
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();
}


//   Draw Sky Background

void drawSky()
{
    if (sceneMode == MODE_NIGHT)
    {
        // night sky - dark blue/purple
        glColor3f(0.03f, 0.03f, 0.15f);
        glBegin(GL_QUADS);
        glVertex2f(0, 0);
        glVertex2f(winW, 0);
        glVertex2f(winW, winH);
        glVertex2f(0, winH);
        glEnd();
    }
    else if (sceneMode == MODE_RAIN)
    {
        // [NEW] Rain: dark gray-blue overcast sky
        glBegin(GL_QUADS);
        glColor3f(0.28f, 0.32f, 0.40f);
        glVertex2f(0, winH);
        glVertex2f(winW, winH);
        glColor3f(0.36f, 0.40f, 0.48f);
        glVertex2f(winW, 250);
        glVertex2f(0, 250);
        glEnd();

        glColor3f(0.40f, 0.44f, 0.50f);
        glBegin(GL_QUADS);
        glVertex2f(0, 250);
        glVertex2f(winW, 250);
        glVertex2f(winW, 180);
        glVertex2f(0, 180);
        glEnd();
    }
    else if (sceneMode == MODE_SUNSET)
    {
        //orange-red gradient sky
        glBegin(GL_QUADS);
        // top - deep reddish-orange
        glColor3f(0.85f, 0.35f, 0.10f);
        glVertex2f(0, winH);
        glVertex2f(winW, winH);
        // horizon - warm golden-orange
        glColor3f(1.0f, 0.65f, 0.15f);
        glVertex2f(winW, 280);
        glVertex2f(0, 280);
        glEnd();

        glBegin(GL_QUADS);
        glColor3f(1.0f, 0.65f, 0.15f);
        glVertex2f(0, 280);
        glVertex2f(winW, 280);
        // near horizon - pale peach
        glColor3f(1.0f, 0.80f, 0.50f);
        glVertex2f(winW, 180);
        glVertex2f(0, 180);
        glEnd();
    }
    else if (sceneMode == MODE_FOGGY)
    {
        //pale gray sky
        glBegin(GL_QUADS);
        glColor3f(0.72f, 0.74f, 0.76f);
        glVertex2f(0, winH);
        glVertex2f(winW, winH);
        glColor3f(0.80f, 0.82f, 0.84f);
        glVertex2f(winW, 180);
        glVertex2f(0, 180);
        glEnd();
    }
    else
    {
        // day sky 
        glBegin(GL_QUADS);
        glColor3f(0.20f, 0.52f, 0.92f);   // deep blue at top
        glVertex2f(0, winH);
        glVertex2f(winW, winH);
        glColor3f(0.50f, 0.80f, 1.0f);    // lighter mid sky
        glVertex2f(winW, 300);
        glVertex2f(0, 300);
        glEnd();

        // bottom sky near horizon - very light hazy blue
        glBegin(GL_QUADS);
        glColor3f(0.50f, 0.80f, 1.0f);
        glVertex2f(0, 300);
        glVertex2f(winW, 300);
        glColor3f(0.75f, 0.92f, 1.0f);    // pale at horizon
        glVertex2f(winW, 180);
        glVertex2f(0, 180);
        glEnd();
    }
}



//   Draw Sun (day mode only)

void drawSun()
{
    if (sceneMode != MODE_DAY) return;

    // glowing outer circle (light yellow)
    glColor3f(1.0f, 0.95f, 0.5f);
    drawCircle(780, 520, 22, 40);

    // main sun body
    glColor3f(1.0f, 0.88f, 0.1f);
    drawCircle(780, 520, 16, 40);

    // inner bright center
    glColor3f(1.0f, 0.97f, 0.6f);
    drawCircle(780, 520, 10, 40);

    // sun rays - simple lines
    glColor3f(1.0f, 0.85f, 0.2f);
    glLineWidth(1.5f);
    glBegin(GL_LINES);
    for (int i = 0; i < 8; i++)
    {
        float a = PI * 2 * i / 8.0f;//360/8=45 degree intervals
        glVertex2f(780 + 20 * cos(a), 520 + 20 * sin(a));
        glVertex2f(780 + 30 * cos(a), 520 + 30 * sin(a));
    }
    glEnd();
    glLineWidth(1.0f);
}



//Draw Sunset Sun

void drawSunsetSun()
{
    if (sceneMode != MODE_SUNSET) return;

    float sx = 750.0f;
    float sy = sunsetY;

    // outer glow 
    glColor3f(1.0f, 0.50f, 0.08f);
    drawCircle(sx, sy, 50, 60);

    // main sun body 
    glColor3f(1.0f, 0.68f, 0.10f);
    drawCircle(sx, sy, 38, 60);

    // inner bright center 
    glColor3f(1.0f, 0.90f, 0.45f);
    drawCircle(sx, sy, 22, 60);

    // soft horizon glow beneath sun
    glBegin(GL_QUADS);
    glColor4f(1.0f, 0.50f, 0.05f, 0.3f);
    glVertex2f(sx - 120, sy - 15);
    glVertex2f(sx + 120, sy - 15);
    glColor4f(1.0f, 0.50f, 0.05f, 0.0f);
    glVertex2f(sx + 180, sy - 80);
    glVertex2f(sx - 180, sy - 80);
    glEnd();
}


//   Draw Moon (night mode only)
void drawMoon()
{
    if (sceneMode != MODE_NIGHT) return;

    // outer glow
    glColor3f(0.85f, 0.85f, 0.5f);
    drawCircle(760, 510, 40, 60);

    // main moon
    glColor3f(0.97f, 0.97f, 0.75f);
    drawCircle(760, 510, 33, 60);

    // crescent shadow - draw dark circle offset
    glColor3f(0.03f, 0.03f, 0.15f);
    drawCircle(774, 516, 26, 60);

    // small craters (dots on moon)
    glColor3f(0.88f, 0.88f, 0.65f);
    drawCircle(748, 504, 4, 20);
    drawCircle(755, 520, 3, 20);
    drawCircle(740, 515, 2.5f, 20);
}



//   Draw Stars (only night)

void drawStars()
{
    if (sceneMode != MODE_NIGHT) return;

    float sx[] = { 50,  120, 210, 305, 400, 480, 560, 640, 720, 800, 850,
                   80,  160, 250, 330, 430, 510, 590, 670, 740, 820,
                   30,  190, 270, 360, 450, 530, 610, 690, 760, 840,
                   65,  145, 230, 320, 415, 500, 575, 655, 725, 810 };
    float sy[] = { 560, 540, 570, 555, 545, 565, 550, 540, 560, 548, 558,
                   520, 500, 515, 505, 525, 510, 498, 512, 502, 518,
                   470, 485, 462, 478, 490, 468, 480, 473, 488, 465,
                   430, 445, 438, 452, 425, 440, 433, 448, 420, 435 };

    int numStars = 40;

    for (int i = 0; i < numStars; i++)
    {
        if (i % 3 == 0)
        {
            glColor3f(1.0f, 1.0f, 0.85f);
            drawCircle(sx[i], sy[i], 2.5f, 8);
        }
        else if (i % 3 == 1)
        {
            glColor3f(0.9f, 0.9f, 1.0f);
            drawCircle(sx[i], sy[i], 1.5f, 6);
        }
        else
        {
            glColor3f(1.0f, 1.0f, 1.0f);
            drawCircle(sx[i], sy[i], 1.0f, 6);
        }
    }

    glLineWidth(1.0f);
}



//   Draw a Cloud at position (cx, cy)

void drawCloud(float cx, float cy)
{
    if (sceneMode == MODE_NIGHT)
    {
        glColor3f(0.25f, 0.27f, 0.38f);  // dark clouds at night
    }
    else if (sceneMode == MODE_RAIN)
    {
        //Dark storm clouds during rain
        glColor3f(0.30f, 0.32f, 0.36f);
    }
    else if (sceneMode == MODE_SUNSET)
    {
        //Orange-pink clouds at sunset
        glColor3f(0.92f, 0.58f, 0.32f);
    }
    else if (sceneMode == MODE_FOGGY)
    {
        // Pale gray clouds in fog
        glColor3f(0.78f, 0.78f, 0.80f);
    }
    else
    {
        glColor3f(0.98f, 0.98f, 1.0f);  // clean bright white for day
    }

    // cloud made of overlapping circles
    drawCircle(cx, cy, 22, 30);
    drawCircle(cx + 25, cy + 5, 28, 30);
    drawCircle(cx + 55, cy, 22, 30);
    drawCircle(cx + 15, cy + 18, 20, 30);
    drawCircle(cx + 38, cy + 16, 18, 30);

    // slightly darker bottom
    if (sceneMode == MODE_NIGHT)
        glColor3f(0.20f, 0.22f, 0.32f);
    else if (sceneMode == MODE_RAIN)
        glColor3f(0.22f, 0.24f, 0.28f);
    else if (sceneMode == MODE_SUNSET)
        glColor3f(0.80f, 0.42f, 0.20f);
    else if (sceneMode == MODE_FOGGY)
        glColor3f(0.70f, 0.70f, 0.72f);
    else
        glColor3f(0.88f, 0.88f, 0.88f);

    drawCircle(cx + 25, cy - 5, 20, 30);
}



//   Draw Road

void drawRoad()
{
    // Road background - darker asphalt
    if (sceneMode == MODE_RAIN)
        glColor3f(0.12f, 0.12f, 0.14f);   // very dark wet road
    else if (sceneMode == MODE_NIGHT)
        glColor3f(0.16f, 0.16f, 0.18f);   // dark road at night
    else
        glColor3f(0.25f, 0.25f, 0.26f);   // realistic asphalt gray

    glBegin(GL_QUADS);
    glVertex2f(0, 25);
    glVertex2f(winW, 25);
    glVertex2f(winW, 190);
    glVertex2f(0, 190);
    glEnd();

    // sidewalk strip at very bottom
    glColor3f(0.55f, 0.52f, 0.48f);
    glBegin(GL_QUADS);
    glVertex2f(0, 0);
    glVertex2f(winW, 0);
    glVertex2f(winW, 25);
    glVertex2f(0, 25);
    glEnd();

    // road border lines
    glColor3f(0.45f, 0.45f, 0.45f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glVertex2f(0, 25);
    glVertex2f(winW, 25);
    glVertex2f(0, 190);
    glVertex2f(winW, 190);
    glEnd();

    // dashed center lane divider
    if (sceneMode == MODE_NIGHT)
        glColor3f(0.8f, 0.7f, 0.15f);
    else
        glColor3f(0.95f, 0.85f, 0.2f);

    glLineWidth(2.5f);
    for (int i = 0; i < winW; i += 50)//50 pixel dash + gap
    {
        glBegin(GL_LINES);
        glVertex2f(i, 107.5f);
        glVertex2f(i + 30, 107.5f);
        glEnd();
    }
    glLineWidth(1.0f);
}



//   Draw Railway Line 

void drawRailway()
{
    glColor3f(0.36f, 0.34f, 0.30f); drawRect(0, 0, winW, 20);
    glColor3f(0.26f, 0.18f, 0.09f);
    for (int i = 0;i < winW;i += 22) drawRect(i, 3, 14, 12);
    glColor3f(0.54f, 0.54f, 0.56f);
    drawRect(0, 4, winW, 3);
    drawRect(0, 11, winW, 3);
    glColor3f(0.70f, 0.72f, 0.74f);
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    glVertex2f(0, 5); glVertex2f(winW, 5);
    glVertex2f(0, 12); glVertex2f(winW, 12);
    glEnd();
}


//   TRAIN


void drawTrainCar(float x, float y, int isEng)
{
    float br = (sceneMode == MODE_NIGHT || sceneMode == MODE_RAIN) ? 0.50f : 1.0f;

    if (isEng)
    {
        glColor3f(0.68f * br, 0.11f * br, 0.09f * br); drawRect(x, y, 90, 42);
        glColor3f(0.60f * br, 0.09f * br, 0.07f * br);
        glBegin(GL_POLYGON);
        glVertex2f(x + 90, y);     glVertex2f(x + 107, y + 14);
        glVertex2f(x + 107, y + 28); glVertex2f(x + 90, y + 42);
        glEnd();
        glColor3f(0.52f * br, 0.09f * br, 0.07f * br); drawRect(x + 5, y + 42, 76, 14);
        glColor3f(0.20f, 0.20f, 0.20f); drawRect(x + 16, y + 56, 12, 17);
        // smoke
        float sY = (tick % 55) * 0.48f;
        glColor3f(0.60f, 0.60f, 0.60f);
        drawCircle(x + 22, y + 76 + sY, 7, 12);
        drawCircle(x + 25, y + 86 + sY, 5.5f, 10);
        glColor3f(0.70f, 0.70f, 0.70f);
        drawCircle(x + 20, y + 94 + sY, 4, 10);

        if (sceneMode == MODE_NIGHT || sceneMode == MODE_RAIN)
        {
            glColor3f(1.0f, 0.95f, 0.60f); drawCircle(x + 104, y + 21, 7, 14);
            glColor3f(1.0f, 1.0f, 0.85f); drawCircle(x + 104, y + 21, 3.5f, 10);
            glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glColor4f(1.0f, 1.0f, 0.6f, 0.14f);
            glBegin(GL_TRIANGLES);
            glVertex2f(x + 110, y + 21); glVertex2f(x + 170, y + 6); glVertex2f(x + 170, y + 36);
            glEnd();
        }
        else { glColor3f(0.85f, 0.80f, 0.48f); drawCircle(x + 104, y + 21, 6, 12); }

        glColor3f(0.56f, 0.76f, 0.92f);
        drawRect(x + 18, y + 20, 19, 18); drawRect(x + 42, y + 20, 19, 18);
    }
    else
    {
        glColor3f(0.24f * br, 0.38f * br, 0.65f * br); drawRect(x, y, 78, 42);
        glColor3f(0.18f * br, 0.30f * br, 0.54f * br); drawRect(x, y + 42, 78, 10);
        for (int i = 0;i < 3;i++)
        {
            float wx = x + 10 + i * 23;
            if (sceneMode == MODE_NIGHT || sceneMode == MODE_RAIN) glColor3f(1.0f, 0.84f, 0.32f);
            else glColor3f(0.58f, 0.78f, 0.93f);
            drawRect(wx, y + 16, 16, 20);
        }
    }
    glColor3f(0.10f, 0.10f, 0.10f);
    drawCircle(x + 15, y + 2, 11, 18); drawCircle(x + 58, y + 2, 11, 18);
    glColor3f(0.48f, 0.48f, 0.48f);
    drawCircle(x + 15, y + 2, 5, 14); drawCircle(x + 58, y + 2, 5, 14);
}

void drawTrain(float tx)
{
    drawTrainCar(tx, 14, 1);//engine
    drawTrainCar(tx - 88, 14, 0);
    drawTrainCar(tx - 168, 14, 0);
    drawTrainCar(tx - 248, 14, 0);
    drawTrainCar(tx - 328, 14, 0);
    drawTrainCar(tx - 408, 14, 0);
    glColor3f(0.34f, 0.34f, 0.34f);
    glLineWidth(2.2f);
    for (int i = 0;i < 5;i++)
    {
        float c1 = tx - i * 80;
        glBegin(GL_LINES);
        glVertex2f(c1, 27); glVertex2f(c1 - 88, 27);
        glEnd();
    }
    glLineWidth(1.0f);
}



//   Draw Street Light at x position

void drawStreetLight(float x, float y)
{
    // pole
    glColor3f(0.35f, 0.35f, 0.35f);
    glLineWidth(3.5f);
    glBegin(GL_LINES);
    glVertex2f(x, y);
    glVertex2f(x, y + 70);
    glEnd();

    // horizontal arm
    glBegin(GL_LINES);
    glVertex2f(x, y + 70);
    glVertex2f(x + 18, y + 70);
    glEnd();
    glLineWidth(1.0f);

    // lamp box
    glColor3f(0.3f, 0.3f, 0.3f);
    glBegin(GL_QUADS);
    glVertex2f(x + 12, y + 65);
    glVertex2f(x + 24, y + 65);
    glVertex2f(x + 24, y + 72);
    glVertex2f(x + 12, y + 72);
    glEnd();

    // lamp glow
    if (sceneMode == MODE_NIGHT)
    {
        // glowing yellow at night
        glColor3f(1.0f, 0.92f, 0.3f);
        drawCircle(x + 18, y + 68, 9, 20);
        glColor3f(1.0f, 1.0f, 0.6f);
        drawCircle(x + 18, y + 68, 5, 20);
    }
    else
    {
        glColor3f(0.9f, 0.9f, 0.7f);
        drawCircle(x + 18, y + 68, 7, 20);
    }
}


//   Draw a Green Leaf Tree 

void drawTree(float x, float baseY)
{
    // trunk - wider and taller for a bigger tree
    glColor3f(0.38f, 0.20f, 0.08f);
    glBegin(GL_QUADS);
    glVertex2f(x - 7, baseY);
    glVertex2f(x + 7, baseY);
    glVertex2f(x + 6, baseY + 38);
    glVertex2f(x - 6, baseY + 38);
    glEnd();

    // bark detail line down the trunk
    glColor3f(0.30f, 0.15f, 0.06f);
    glLineWidth(1.5f);
    glBegin(GL_LINES);
    glVertex2f(x, baseY + 4);
    glVertex2f(x, baseY + 36);
    glEnd();
    glLineWidth(1.0f);

    // foliage color based on scene mode
    float fr = 1.0f, fg = 1.0f, fb = 1.0f;
    if (sceneMode == MODE_FOGGY) { fr = 0.82f; fg = 0.88f; fb = 0.82f; }
    if (sceneMode == MODE_SUNSET) { fr = 1.05f; fg = 0.78f; fb = 0.55f; }
    if (sceneMode == MODE_RAIN) { fr = 0.80f; fg = 0.95f; fb = 0.80f; }

    // dark green (bottom shadow layer)
    if (sceneMode == MODE_NIGHT)
        glColor3f(0.04f, 0.18f, 0.06f);
    else
        glColor3f(0.10f * fr, 0.40f * fg, 0.10f * fb);
    drawCircle(x, baseY + 44, 26, 28);
    drawCircle(x - 18, baseY + 44, 20, 24);
    drawCircle(x + 18, baseY + 44, 20, 24);

    // mid green (main canopy layer)
    if (sceneMode == MODE_NIGHT)
        glColor3f(0.06f, 0.24f, 0.08f);
    else
        glColor3f(0.16f * fr, 0.56f * fg, 0.16f * fb);
    drawCircle(x, baseY + 56, 24, 28);
    drawCircle(x - 16, baseY + 52, 20, 24);
    drawCircle(x + 16, baseY + 52, 20, 24);

    // bright green (top highlight layer)
    if (sceneMode == MODE_NIGHT)
        glColor3f(0.07f, 0.28f, 0.09f);
    else
        glColor3f(0.22f * fr, 0.70f * fg, 0.22f * fb);
    drawCircle(x, baseY + 68, 20, 28);
    drawCircle(x - 10, baseY + 62, 16, 24);
    drawCircle(x + 10, baseY + 62, 16, 24);

    // lightest green tip
    if (sceneMode == MODE_NIGHT)
        glColor3f(0.08f, 0.30f, 0.10f);
    else
        glColor3f(0.28f * fr, 0.80f * fg, 0.28f * fb);
    drawCircle(x, baseY + 78, 13, 20);
}



void drawBush(float x, float y)
{
    if (sceneMode == MODE_NIGHT)
    {
        glColor3f(0.05f, 0.22f, 0.07f);
        drawCircle(x, y, 13, 20);
        glColor3f(0.06f, 0.25f, 0.09f);
        drawCircle(x - 11, y - 3, 11, 20);
        drawCircle(x + 11, y - 3, 11, 20);
    }
    else
    {
        glColor3f(0.15f, 0.55f, 0.18f);
        drawCircle(x, y, 13, 20);
        glColor3f(0.18f, 0.65f, 0.20f);
        drawCircle(x - 11, y - 3, 11, 20);
        drawCircle(x + 11, y - 3, 11, 20);
    }
}


//   Draw a Building

void drawBuilding(float x, float y, float w, float h,
    float wallR, float wallG, float wallB,
    float roofR, float roofG, float roofB)
{
    // Dim/tint building colors based on weather
    float dim = 1.0f;
    if (sceneMode == MODE_SUNSET) dim = 0.68f;
    if (sceneMode == MODE_FOGGY)  dim = 0.75f;
    if (sceneMode == MODE_RAIN)   dim = 0.80f;
    if (sceneMode == MODE_NIGHT)  dim = 0.55f;

    // main building body with vertical gradient
    glBegin(GL_QUADS);
    glColor3f(wallR * 0.82f * dim, wallG * 0.82f * dim, wallB * 0.82f * dim);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glColor3f(fminf(wallR * 1.08f * dim, 1.0f), fminf(wallG * 1.08f * dim, 1.0f), fminf(wallB * 1.08f * dim, 1.0f));
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();

    // slight side shading for 3D feel
    glColor3f(wallR * 0.72f * dim, wallG * 0.72f * dim, wallB * 0.72f * dim);
    glBegin(GL_QUADS);
    glVertex2f(x + w, y);
    glVertex2f(x + w + 8, y);
    glVertex2f(x + w + 8, y + h - 5);
    glVertex2f(x + w, y + h);
    glEnd();

    // roof with gradient
    glBegin(GL_QUADS);
    glColor3f(roofR * 0.92f * dim, roofG * 0.92f * dim, roofB * 0.92f * dim);
    glVertex2f(x - 3, y + h);
    glVertex2f(x + w + 3, y + h);
    glColor3f(fminf(roofR * 1.04f * dim, 1.0f), fminf(roofG * 1.04f * dim, 1.0f), fminf(roofB * 1.04f * dim, 1.0f));
    glVertex2f(x + w + 3, y + h + 12);
    glVertex2f(x - 3, y + h + 12);
    glEnd();

    // roof top little ledge
    glColor3f(roofR * 0.88f * dim, roofG * 0.88f * dim, roofB * 0.88f * dim);
    glBegin(GL_QUADS);
    glVertex2f(x - 3, y + h + 12);
    glVertex2f(x + w + 3, y + h + 12);
    glVertex2f(x + w + 3, y + h + 16);
    glVertex2f(x - 3, y + h + 16);
    glEnd();
}


//   Draw Windows on a building

void drawWindows(float bx, float by, float bw, float bh, int cols, int rows)
{
    float padX = bw / (cols + 1);// horizontal spacing between windows
    float padY = bh / (rows + 1);
    float ww = padX * 0.45f;
    float wh = padY * 0.50f;

    for (int r = 1; r <= rows; r++)
    {
        for (int c = 1; c <= cols; c++)
        {
            float wx = bx + c * padX - ww / 2;//window x position
            float wy = by + r * padY - wh / 2;

            if (sceneMode == MODE_NIGHT)
            {
                int lit = ((r * 3 + c * 7) % 5 != 0);

                if (lit)
                {
                    glColor3f(1.0f, 0.88f, 0.3f);
                    glBegin(GL_QUADS);
                    glVertex2f(wx, wy);
                    glVertex2f(wx + ww, wy);
                    glVertex2f(wx + ww, wy + wh);
                    glVertex2f(wx, wy + wh);
                    glEnd();
                    glColor3f(1.0f, 0.97f, 0.65f);
                    float mx = wx + ww / 2;
                    float my = wy + wh / 2;
                    glBegin(GL_QUADS);
                    glVertex2f(mx - ww * 0.2f, my - wh * 0.2f);
                    glVertex2f(mx + ww * 0.2f, my - wh * 0.2f);
                    glVertex2f(mx + ww * 0.2f, my + wh * 0.2f);
                    glVertex2f(mx - ww * 0.2f, my + wh * 0.2f);
                    glEnd();
                }
                else
                {
                    glColor3f(0.08f, 0.08f, 0.12f);
                    glBegin(GL_QUADS);
                    glVertex2f(wx, wy);
                    glVertex2f(wx + ww, wy);
                    glVertex2f(wx + ww, wy + wh);
                    glVertex2f(wx, wy + wh);
                    glEnd();
                }
            }
            else if (sceneMode == MODE_FOGGY)
            {
                // Faded windows
                glColor3f(0.55f, 0.62f, 0.68f);
                glBegin(GL_QUADS);
                glVertex2f(wx, wy);
                glVertex2f(wx + ww, wy);
                glVertex2f(wx + ww, wy + wh);
                glVertex2f(wx, wy + wh);
                glEnd();
            }
            else if (sceneMode == MODE_SUNSET)
            {
                // Orange
                glColor3f(0.90f, 0.62f, 0.35f);
                glBegin(GL_QUADS);
                glVertex2f(wx, wy);
                glVertex2f(wx + ww, wy);
                glVertex2f(wx + ww, wy + wh);
                glVertex2f(wx, wy + wh);
                glEnd();
                glColor3f(0.65f, 0.45f, 0.25f);
                glLineWidth(1.0f);
                glBegin(GL_LINE_LOOP);
                glVertex2f(wx, wy);
                glVertex2f(wx + ww, wy);
                glVertex2f(wx + ww, wy + wh);
                glVertex2f(wx, wy + wh);
                glEnd();
            }
            else
            {
                // day and rain
                glColor3f(0.65f, 0.82f, 0.95f);
                glBegin(GL_QUADS);
                glVertex2f(wx, wy);
                glVertex2f(wx + ww, wy);
                glVertex2f(wx + ww, wy + wh);
                glVertex2f(wx, wy + wh);
                glEnd();
                glColor3f(0.5f, 0.55f, 0.6f);
                glLineWidth(1.0f);
                glBegin(GL_LINE_LOOP);
                glVertex2f(wx, wy);
                glVertex2f(wx + ww, wy);
                glVertex2f(wx + ww, wy + wh);
                glVertex2f(wx, wy + wh);
                glEnd();
            }
        }
    }
}


/*
//   Draw Antenna on top of buildin
void drawAntenna(float x, float y)
{
    glColor3f(0.4f, 0.4f, 0.4f);
    glLineWidth(2.5f);
    glBegin(GL_LINES);
    glVertex2f(x, y);
    glVertex2f(x, y + 22);
    glVertex2f(x - 8, y + 12);
    glVertex2f(x + 8, y + 12);
    glVertex2f(x - 5, y + 17);
    glVertex2f(x + 5, y + 17);
    glEnd();
    glLineWidth(1.0f);

    // blinking light on top (red at night)
    if (sceneMode == MODE_NIGHT)
    {
        glColor3f(1.0f, 0.15f, 0.15f);
        drawCircle(x, y + 23, 3, 12);
    }
}


//   Draw Water Tank (rooftop detail)

void drawWaterTank(float x, float y)
{
    // legs
    glColor3f(0.4f, 0.38f, 0.35f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glVertex2f(x - 8, y);      glVertex2f(x - 5, y + 16);
    glVertex2f(x + 8, y);      glVertex2f(x + 5, y + 16);
    glVertex2f(x, y);          glVertex2f(x, y + 16);
    glEnd();
    glLineWidth(1.0f);

    // tank body
    glColor3f(0.5f, 0.45f, 0.38f);
    glBegin(GL_QUADS);
    glVertex2f(x - 10, y + 16);
    glVertex2f(x + 10, y + 16);
    glVertex2f(x + 10, y + 28);
    glVertex2f(x - 10, y + 28);
    glEnd();

    // tank lid
    glColor3f(0.45f, 0.40f, 0.33f);
    glBegin(GL_QUADS);
    glVertex2f(x - 11, y + 28);
    glVertex2f(x + 11, y + 28);
    glVertex2f(x + 9, y + 32);
    glVertex2f(x - 9, y + 32);
    glEnd();
}

*/


//   Draw a Plane in the Sky

void drawPlane() {
    glPushMatrix();
    glTranslatef(planeX, 520.0f, 0.0f);
    glScalef(8.0f, 8.0f, 1.0f);

    // --- MAIN BODY ---

    // Fuselage - White
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_POLYGON);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(10.0f, 0.0f);
    glVertex2f(10.0f, 2.0f);
    glVertex2f(0.0f, 2.0f);
    glEnd();

    // Blue cheat line
    glColor3f(0.0f, 0.4f, 0.8f);
    glBegin(GL_POLYGON);
    glVertex2f(0.0f, 1.8f);
    glVertex2f(10.0f, 1.8f);
    glVertex2f(10.0f, 2.0f);
    glVertex2f(0.0f, 2.0f);
    glEnd();

    // Tail - Blue with red tip
    glColor3f(0.0f, 0.4f, 0.8f);
    glBegin(GL_POLYGON);
    glVertex2f(0.0f, 2.0f);
    glVertex2f(2.0f, 2.0f);
    glVertex2f(1.0f, 4.0f);
    glVertex2f(0.0f, 4.0f);
    glEnd();

    // Tail tip - Red
    glColor3f(0.9f, 0.1f, 0.1f);
    glBegin(GL_TRIANGLES);
    glVertex2f(0.0f, 3.5f);
    glVertex2f(0.5f, 3.5f);
    glVertex2f(0.25f, 4.0f);
    glEnd();

    // Tail logo area
    glColor3f(0.8f, 0.8f, 0.8f);
    glBegin(GL_TRIANGLES);
    glVertex2f(0.5f, 2.5f);
    glVertex2f(1.0f, 2.5f);
    glVertex2f(0.75f, 3.0f);
    glEnd();

    // Nose - Gray with blue tip
    glColor3f(0.7f, 0.7f, 0.7f);
    glBegin(GL_TRIANGLES);
    glVertex2f(10.0f, 0.0f);
    glVertex2f(12.0f, 1.0f);
    glVertex2f(10.0f, 2.0f);
    glEnd();

    // Nose tip - Blue
    glColor3f(0.0f, 0.4f, 0.8f);
    glBegin(GL_TRIANGLES);
    glVertex2f(11.0f, 0.8f);
    glVertex2f(11.5f, 1.0f);
    glVertex2f(11.0f, 1.2f);
    glEnd();

    // Cockpit windows - Black
    glColor3f(0.1f, 0.1f, 0.1f);
    glBegin(GL_POLYGON);
    glVertex2f(9.2f, 1.0f);
    glVertex2f(9.8f, 1.0f);
    glVertex2f(9.8f, 1.6f);
    glVertex2f(9.2f, 1.6f);
    glEnd();

    // Engine nacelles (under wings)
    glColor3f(0.3f, 0.3f, 0.3f);
    glBegin(GL_POLYGON);
    glVertex2f(4.5f, -0.5f);
    glVertex2f(6.5f, -0.5f);
    glVertex2f(6.5f, 0.0f);
    glVertex2f(4.5f, 0.0f);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(4.5f, 2.0f);
    glVertex2f(6.5f, 2.0f);
    glVertex2f(6.5f, 2.5f);
    glVertex2f(4.5f, 2.5f);
    glEnd();

    // Engine details - Silver rings
    glColor3f(0.8f, 0.8f, 0.9f);
    glBegin(GL_POLYGON);
    glVertex2f(4.7f, -0.5f);
    glVertex2f(6.3f, -0.5f);
    glVertex2f(6.3f, -0.4f);
    glVertex2f(4.7f, -0.4f);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(4.7f, 2.5f);
    glVertex2f(6.3f, 2.5f);
    glVertex2f(6.3f, 2.4f);
    glVertex2f(4.7f, 2.4f);
    glEnd();

    // Bottom Wing - Blue
    glColor3f(0.0f, 0.4f, 0.8f);
    glBegin(GL_QUADS);
    glVertex2f(5.0f, 0.0f);
    glVertex2f(4.0f, -3.0f);
    glVertex2f(5.0f, -3.0f);
    glVertex2f(7.0f, 0.0f);
    glEnd();

    // Bottom wing stripe - White
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_POLYGON);
    glVertex2f(5.2f, -1.0f);
    glVertex2f(4.8f, -2.0f);
    glVertex2f(5.2f, -2.0f);
    glVertex2f(5.8f, -1.0f);
    glEnd();

    // Top Wing - Blue
    glColor3f(0.0f, 0.4f, 0.8f);
    glBegin(GL_QUADS);
    glVertex2f(5.0f, 2.0f);
    glVertex2f(3.0f, 4.0f);
    glVertex2f(4.0f, 4.0f);
    glVertex2f(6.0f, 2.0f);
    glEnd();

    // Top wing stripe - White
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_POLYGON);
    glVertex2f(4.8f, 3.0f);
    glVertex2f(3.8f, 3.8f);
    glVertex2f(4.2f, 3.8f);
    glVertex2f(5.2f, 3.0f);
    glEnd();

    // Winglets (wing tips) - Blue
    glColor3f(0.0f, 0.4f, 0.8f);
    glBegin(GL_TRIANGLES);
    glVertex2f(4.0f, -3.0f);
    glVertex2f(3.5f, -3.5f);
    glVertex2f(4.0f, -3.5f);
    glEnd();

    glBegin(GL_TRIANGLES);
    glVertex2f(3.0f, 4.0f);
    glVertex2f(2.5f, 4.5f);
    glVertex2f(3.0f, 4.5f);
    glEnd();

    // Windows
    glColor3f(0.1f, 0.1f, 0.1f);
    float windowSpacing = 1.5f;

    for (int i = 0; i < 6; i++) {
        float xPos = 2.0f + i * windowSpacing;
        if (xPos < 8.5f) {
            glBegin(GL_LINE_LOOP);
            glVertex2f(xPos, 0.5f);
            glVertex2f(xPos + 0.8f, 0.5f);
            glVertex2f(xPos + 0.8f, 1.5f);
            glVertex2f(xPos, 1.5f);
            glEnd();

            glColor3f(0.2f, 0.5f, 0.8f);
            glBegin(GL_POLYGON);
            glVertex2f(xPos + 0.1f, 0.6f);
            glVertex2f(xPos + 0.7f, 0.6f);
            glVertex2f(xPos + 0.7f, 1.4f);
            glVertex2f(xPos + 0.1f, 1.4f);
            glEnd();

            glColor3f(0.1f, 0.1f, 0.1f);
        }
    }

    // Landing gear (simplified)
    glColor3f(0.4f, 0.4f, 0.4f);
    glBegin(GL_POLYGON);
    glVertex2f(8.5f, -0.3f);
    glVertex2f(9.0f, -0.3f);
    glVertex2f(9.0f, 0.0f);
    glVertex2f(8.5f, 0.0f);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(4.5f, -0.3f);
    glVertex2f(5.5f, -0.3f);
    glVertex2f(5.5f, 0.0f);
    glVertex2f(4.5f, 0.0f);
    glEnd();

    // Logo/registration on fuselage
    glColor3f(0.0f, 0.4f, 0.8f);
    glBegin(GL_POLYGON);
    glVertex2f(3.0f, 1.9f);
    glVertex2f(4.0f, 1.9f);
    glVertex2f(4.0f, 1.95f);
    glVertex2f(3.0f, 1.95f);
    glEnd();

    glPopMatrix();
}


//   Draw plane 2

void drawPlane2(float axis_y) {
    glPushMatrix();
    glTranslatef(planeX2, axis_y, 0.0f);
    glScalef(-46.0f, 95.0f, 5.0f);

    // Plane Body
    glBegin(GL_POLYGON);
    glColor3f(0.8f, 0.8f, 0.8f);
    glVertex2f(-0.4214f, 0.2920f);
    glVertex2f(-0.8376f, 0.2912f);
    glVertex2f(-0.9320f, 0.2881f);
    glVertex2f(-0.9289f, 0.2556f);
    glVertex2f(-0.9041f, 0.2378f);
    glVertex2f(-0.8732f, 0.2278f);
    glVertex2f(-0.8453f, 0.2193f);
    glVertex2f(-0.8144f, 0.2108f);
    glVertex2f(-0.7842f, 0.2069f);
    glVertex2f(-0.7440f, 0.2077f);
    glVertex2f(-0.3897f, 0.2092f);
    glVertex2f(-0.3603f, 0.2131f);
    glEnd();

    // Plane Head
    glBegin(GL_POLYGON);
    glColor3f(0.8f, 0.8f, 0.8f);
    glVertex2f(-0.4214f, 0.2920f);
    glVertex2f(-0.4044f, 0.2893f);
    glVertex2f(-0.3832f, 0.2803f);
    glVertex2f(-0.3546f, 0.2671f);
    glVertex2f(-0.3381f, 0.2622f);
    glVertex2f(-0.3238f, 0.2573f);
    glVertex2f(-0.3177f, 0.2518f);
    glVertex2f(-0.3122f, 0.2463f);
    glVertex2f(-0.3100f, 0.2400f);
    glVertex2f(-0.3098f, 0.2357f);
    glVertex2f(-0.3100f, 0.2300f);
    glVertex2f(-0.3138f, 0.2259f);
    glVertex2f(-0.3204f, 0.2228f);
    glVertex2f(-0.3281f, 0.2191f);
    glVertex2f(-0.3379f, 0.2157f);
    glVertex2f(-0.3500f, 0.2128f);
    glVertex2f(-0.3603f, 0.2131f);
    glEnd();

    //Head Windows
    glBegin(GL_POLYGON);
    glColor3f(0.2f, 0.2f, 0.2f);
    glVertex2f(-0.3819f, 0.2759f);
    glVertex2f(-0.3881f, 0.2729f);
    glVertex2f(-0.3772f, 0.2609f);
    glVertex2f(-0.3705f, 0.2634f);
    glVertex2f(-0.3661f, 0.2658f);
    glVertex2f(-0.3609f, 0.2696f);
    glVertex2f(-0.3787f, 0.2782f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.2f, 0.2f, 0.2f);
    glVertex2f(-0.3989f, 0.2687f);
    glVertex2f(-0.4099f, 0.2680f);
    glVertex2f(-0.4085f, 0.2627f);
    glVertex2f(-0.4031f, 0.2556f);
    glVertex2f(-0.3926f, 0.2562f);
    glVertex2f(-0.3805f, 0.2589f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.2f, 0.2f, 0.2f);
    glVertex2f(-0.4128f, 0.2603f);
    glVertex2f(-0.4148f, 0.2668f);
    glVertex2f(-0.4318f, 0.2669f);
    glVertex2f(-0.4323f, 0.2604f);
    glVertex2f(-0.4296f, 0.2515f);
    glVertex2f(-0.4078f, 0.2526f);
    glEnd();

    //  Front Door
    glBegin(GL_QUADS);
    glColor3f(0.7f, 0.7f, 0.7f);
    glVertex2f(-0.4540f, 0.2650f);
    glVertex2f(-0.4772f, 0.2641f);
    glVertex2f(-0.4757f, 0.2159f);
    glVertex2f(-0.4517f, 0.2157f);
    glEnd();

    glBegin(GL_LINE_LOOP);
    glColor3f(0.4f, 0.4f, 0.4f);
    glVertex2f(-0.4540f, 0.2650f);
    glVertex2f(-0.4772f, 0.2641f);
    glVertex2f(-0.4757f, 0.2159f);
    glVertex2f(-0.4517f, 0.2157f);
    glEnd();

    // Door Handle
    glBegin(GL_QUADS);
    glColor3f(0.2f, 0.2f, 0.2f);
    glVertex2f(-0.4696f, 0.2426f);
    glVertex2f(-0.4728f, 0.2424f);
    glVertex2f(-0.4726f, 0.2379f);
    glVertex2f(-0.4693f, 0.2381f);
    glEnd();

    // Wings
    glBegin(GL_QUADS);
    glColor3f(0.7f, 0.7f, 0.7f);
    glVertex2f(-0.5498f, 0.2873f);
    glVertex2f(-0.6218f, 0.3771f);
    glVertex2f(-0.6566f, 0.3778f);
    glVertex2f(-0.6489f, 0.2916f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.7f, 0.7f, 0.7f);
    glVertex2f(-0.8513f, 0.1241f);
    glVertex2f(-0.8653f, 0.1246f);
    glVertex2f(-0.8522f, 0.1102f);
    glVertex2f(-0.8291f, 0.1111f);
    glVertex2f(-0.5056f, 0.2087f);
    glVertex2f(-0.7115f, 0.2078f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.5f, 0.5f, 0.5f);
    glVertex2f(-0.8479f, 0.2812f);
    glVertex2f(-0.9293f, 0.2448f);
    glVertex2f(-0.9793f, 0.2453f);
    glVertex2f(-0.9320f, 0.2881f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.7f, 0.7f, 0.7f);
    glVertex2f(-0.8229f, 0.3036f);
    glVertex2f(-0.8415f, 0.3121f);
    glVertex2f(-0.8562f, 0.3283f);
    glVertex2f(-0.9057f, 0.3910f);
    glVertex2f(-0.9428f, 0.3894f);
    glVertex2f(-0.9320f, 0.2881f);
    glVertex2f(-0.7618f, 0.2914f);
    glVertex2f(-0.7935f, 0.2959f);
    glVertex2f(-0.8097f, 0.2989f);
    glEnd();

    //  Back Door
    glBegin(GL_QUADS);
    glColor3f(0.7f, 0.7f, 0.7f);
    glVertex2f(-0.7514f, 0.2701f);
    glVertex2f(-0.7756f, 0.2687f);
    glVertex2f(-0.7743f, 0.2286f);
    glVertex2f(-0.7496f, 0.2281f);
    glEnd();

    glBegin(GL_LINE_LOOP);
    glColor3f(0.4f, 0.4f, 0.4f);
    glVertex2f(-0.7514f, 0.2701f);
    glVertex2f(-0.7756f, 0.2687f);
    glVertex2f(-0.7743f, 0.2286f);
    glVertex2f(-0.7496f, 0.2281f);
    glEnd();

    // Back Door Handle
    glBegin(GL_QUADS);
    glColor3f(0.2f, 0.2f, 0.2f);
    glVertex2f(-0.7679f, 0.2511f);
    glVertex2f(-0.7709f, 0.2509f);
    glVertex2f(-0.7708f, 0.2474f);
    glVertex2f(-0.7677f, 0.2477f);
    glEnd();

    // Windows
    glBegin(GL_QUADS);
    glColor3f(0.2f, 0.2f, 0.2f);

    glVertex2f(-0.7151f, 0.2669f);
    glVertex2f(-0.7145f, 0.2435f);
    glVertex2f(-0.6963f, 0.2435f);
    glVertex2f(-0.6976f, 0.2669f);

    glVertex2f(-0.6820f, 0.2682f);
    glVertex2f(-0.6813f, 0.2441f);
    glVertex2f(-0.6638f, 0.2445f);
    glVertex2f(-0.6641f, 0.2678f);

    glVertex2f(-0.6501f, 0.2669f);
    glVertex2f(-0.6492f, 0.2448f);
    glVertex2f(-0.6316f, 0.2445f);
    glVertex2f(-0.6329f, 0.2672f);

    glVertex2f(-0.6196f, 0.2672f);
    glVertex2f(-0.6183f, 0.2451f);
    glVertex2f(-0.6014f, 0.2448f);
    glVertex2f(-0.6030f, 0.2669f);

    glVertex2f(-0.5858f, 0.2662f);
    glVertex2f(-0.5852f, 0.2458f);
    glVertex2f(-0.5702f, 0.2454f);
    glVertex2f(-0.5712f, 0.2669f);

    glVertex2f(-0.5533f, 0.2669f);
    glVertex2f(-0.5520f, 0.2454f);
    glVertex2f(-0.5371f, 0.2448f);
    glVertex2f(-0.5394f, 0.2669f);

    glVertex2f(-0.5228f, 0.2665f);
    glVertex2f(-0.5208f, 0.2432f);
    glVertex2f(-0.5040f, 0.2435f);
    glVertex2f(-0.5056f, 0.2669f);

    glEnd();

    glPopMatrix();
}


//   Draw all the City Buildings

void drawAllBuildings()
{
    // Background buildings (drawn first - behind everything)
    drawBuilding(20, 190, 70, 290, 0.68f, 0.65f, 0.58f, 0.52f, 0.48f, 0.42f);
    drawWindows(20, 190, 70, 290, 3, 9);
    //drawAntenna(55, 190 + 290 + 16);

    drawBuilding(100, 190, 60, 220, 0.54f, 0.46f, 0.40f, 0.45f, 0.36f, 0.30f);
    drawWindows(100, 190, 60, 220, 3, 7);
    //drawWaterTank(130, 190 + 220 + 16);

    drawBuilding(165, 190, 90, 160, 0.42f, 0.50f, 0.55f, 0.34f, 0.40f, 0.44f);
    drawWindows(165, 190, 90, 160, 4, 5);

    drawBuilding(260, 190, 80, 330, 0.62f, 0.63f, 0.60f, 0.48f, 0.49f, 0.45f);
    drawWindows(260, 190, 80, 330, 3, 10);
    //drawAntenna(300, 190 + 330 + 16);

    drawBuilding(350, 190, 65, 250, 0.68f, 0.61f, 0.52f, 0.52f, 0.47f, 0.38f);
    drawWindows(350, 190, 65, 250, 3, 8);

    drawBuilding(425, 190, 55, 180, 0.38f, 0.47f, 0.55f, 0.30f, 0.35f, 0.42f);
    drawWindows(425, 190, 55, 180, 3, 6);
    //drawWaterTank(452, 190 + 180 + 16);

    drawBuilding(490, 190, 75, 260, 0.60f, 0.38f, 0.34f, 0.45f, 0.30f, 0.24f);
    drawWindows(490, 190, 75, 260, 3, 8);
    //drawAntenna(527, 190 + 260 + 16);

    drawBuilding(575, 190, 95, 200, 0.35f, 0.37f, 0.40f, 0.28f, 0.30f, 0.34f);
    drawWindows(575, 190, 95, 200, 4, 6);

    drawBuilding(680, 190, 70, 300, 0.67f, 0.62f, 0.54f, 0.52f, 0.47f, 0.39f);
    drawWindows(680, 190, 70, 300, 3, 9);

    drawBuilding(760, 190, 55, 170, 0.45f, 0.48f, 0.51f, 0.31f, 0.33f, 0.36f);
    drawWindows(760, 190, 55, 170, 3, 5);
    //drawWaterTank(787, 190 + 170 + 16);

    drawBuilding(825, 190, 75, 240, 0.30f, 0.32f, 0.34f, 0.22f, 0.24f, 0.28f);
    drawWindows(825, 190, 75, 240, 3, 7);
    //drawAntenna(862, 190 + 240 + 16);
}



//   Draw a Car 

void drawCar(float x, float y, float r, float g, float b)
{
    // --- Car body (lower half) ---
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
    glVertex2f(x, y + 8);
    glVertex2f(x + 80, y + 8);
    glVertex2f(x + 80, y + 30);
    glVertex2f(x, y + 30);
    glEnd();

    // --- Front bumper ---
    glColor3f(r * 0.65f, g * 0.65f, b * 0.65f);
    glBegin(GL_QUADS);
    glVertex2f(x + 73, y + 8);
    glVertex2f(x + 80, y + 8);
    glVertex2f(x + 80, y + 24);
    glVertex2f(x + 73, y + 24);
    glEnd();

    // --- Rear bumper ---
    glBegin(GL_QUADS);
    glVertex2f(x, y + 8);
    glVertex2f(x + 7, y + 8);
    glVertex2f(x + 7, y + 24);
    glVertex2f(x, y + 24);
    glEnd();

    // --- Car cabin (top half) ---
    glColor3f(r * 0.82f, g * 0.82f, b * 0.82f);
    glBegin(GL_POLYGON);
    glVertex2f(x + 14, y + 30);
    glVertex2f(x + 66, y + 30);
    glVertex2f(x + 60, y + 48);
    glVertex2f(x + 20, y + 48);
    glEnd();

    // --- Windshield (front) ---
    glColor3f(0.60f, 0.82f, 0.95f);
    glBegin(GL_QUADS);
    glVertex2f(x + 42, y + 31);
    glVertex2f(x + 58, y + 31);
    glVertex2f(x + 57, y + 46);
    glVertex2f(x + 43, y + 46);
    glEnd();

    // --- Rear window ---
    glBegin(GL_QUADS);
    glVertex2f(x + 22, y + 31);
    glVertex2f(x + 38, y + 31);
    glVertex2f(x + 37, y + 46);
    glVertex2f(x + 23, y + 46);
    glEnd();

    // --- Wheels ---
    glColor3f(0.12f, 0.12f, 0.12f);
    drawCircle(x + 17, y + 9, 13, 22);
    drawCircle(x + 62, y + 9, 13, 22);

    // Rim
    glColor3f(0.75f, 0.75f, 0.75f);
    drawCircle(x + 17, y + 9, 6, 16);
    drawCircle(x + 62, y + 9, 6, 16);

    // Rim centre dot
    glColor3f(0.50f, 0.50f, 0.52f);
    drawCircle(x + 17, y + 9, 2, 8);
    drawCircle(x + 62, y + 9, 2, 8);

    // --- Headlights & tail lights ---
    if (sceneMode == MODE_NIGHT)
    {
        glColor3f(1.0f, 1.0f, 0.75f);
        drawCircle(x + 77, y + 19, 5, 12);
        // headlight beam
        glColor3f(1.0f, 1.0f, 0.45f);
        glBegin(GL_TRIANGLES);
        glVertex2f(x + 80, y + 19);
        glVertex2f(x + 120, y + 10);
        glVertex2f(x + 120, y + 26);
        glEnd();
        glColor3f(0.9f, 0.1f, 0.1f);
        drawCircle(x + 3, y + 19, 5, 10);
    }
    else
    {
        glColor3f(0.95f, 0.92f, 0.70f);
        drawCircle(x + 76, y + 18, 5, 12);
        glColor3f(0.80f, 0.25f, 0.25f);
        drawCircle(x + 4, y + 18, 4, 10);
    }
}


//   Draw a mirrored Car moving right-to-left

void drawCarRTL(float x, float y, float r, float g, float b)
{
    // car body
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
    glVertex2f(x, y + 8);
    glVertex2f(x + 80, y + 8);
    glVertex2f(x + 80, y + 30);
    glVertex2f(x, y + 30);
    glEnd();

    // front bumper (LEFT side - RTL)
    glColor3f(r * 0.65f, g * 0.65f, b * 0.65f);
    glBegin(GL_QUADS);
    glVertex2f(x, y + 8);
    glVertex2f(x + 7, y + 8);
    glVertex2f(x + 7, y + 24);
    glVertex2f(x, y + 24);
    glEnd();

    // rear bumper (RIGHT side - RTL)
    glBegin(GL_QUADS);
    glVertex2f(x + 73, y + 8);
    glVertex2f(x + 80, y + 8);
    glVertex2f(x + 80, y + 24);
    glVertex2f(x + 73, y + 24);
    glEnd();

    // cabin
    glColor3f(r * 0.82f, g * 0.82f, b * 0.82f);
    glBegin(GL_POLYGON);
    glVertex2f(x + 14, y + 30);
    glVertex2f(x + 66, y + 30);
    glVertex2f(x + 60, y + 48);
    glVertex2f(x + 20, y + 48);
    glEnd();

    // windshield (RIGHT side - RTL going left, front is left)
    glColor3f(0.60f, 0.82f, 0.95f);
    glBegin(GL_QUADS);
    glVertex2f(x + 22, y + 31);
    glVertex2f(x + 38, y + 31);
    glVertex2f(x + 37, y + 46);
    glVertex2f(x + 23, y + 46);
    glEnd();

    // rear window (RIGHT side)
    glBegin(GL_QUADS);
    glVertex2f(x + 42, y + 31);
    glVertex2f(x + 58, y + 31);
    glVertex2f(x + 57, y + 46);
    glVertex2f(x + 43, y + 46);
    glEnd();

    // wheels
    glColor3f(0.12f, 0.12f, 0.12f);
    drawCircle(x + 17, y + 9, 13, 22);
    drawCircle(x + 62, y + 9, 13, 22);
    glColor3f(0.75f, 0.75f, 0.75f);
    drawCircle(x + 17, y + 9, 6, 16);
    drawCircle(x + 62, y + 9, 6, 16);
    glColor3f(0.50f, 0.50f, 0.52f);
    drawCircle(x + 17, y + 9, 2, 8);
    drawCircle(x + 62, y + 9, 2, 8);

    // headlights (LEFT side for RTL)
    if (sceneMode == MODE_NIGHT)
    {
        glColor3f(1.0f, 1.0f, 0.75f);
        drawCircle(x + 3, y + 19, 5, 12);
        glColor3f(1.0f, 1.0f, 0.45f);
        glBegin(GL_TRIANGLES);
        glVertex2f(x, y + 19);
        glVertex2f(x - 40, y + 10);
        glVertex2f(x - 40, y + 26);
        glEnd();
        glColor3f(0.9f, 0.1f, 0.1f);
        drawCircle(x + 77, y + 19, 5, 10);
    }
    else
    {
        glColor3f(0.95f, 0.92f, 0.70f);
        drawCircle(x + 4, y + 18, 5, 12);
        glColor3f(0.80f, 0.25f, 0.25f);
        drawCircle(x + 76, y + 18, 4, 10);
    }
}



//   Draw Police Car (left-to-right)

void drawPoliceCar(float x, float y)
{
    // Police car body - white
    glColor3f(0.94f, 0.94f, 0.94f);
    glBegin(GL_QUADS);
    glVertex2f(x, y + 8);
    glVertex2f(x + 80, y + 8);
    glVertex2f(x + 80, y + 30);
    glVertex2f(x, y + 30);
    glEnd();

    // Blue stripe along the side (realistic police stripe)
    glColor3f(0.10f, 0.28f, 0.75f);
    glBegin(GL_QUADS);
    glVertex2f(x + 8, y + 14);
    glVertex2f(x + 72, y + 14);
    glVertex2f(x + 72, y + 20);
    glVertex2f(x + 8, y + 20);
    glEnd();

    // Front bumper - chrome gray
    glColor3f(0.55f, 0.55f, 0.58f);
    glBegin(GL_QUADS);
    glVertex2f(x + 73, y + 8);
    glVertex2f(x + 80, y + 8);
    glVertex2f(x + 80, y + 24);
    glVertex2f(x + 73, y + 24);
    glEnd();

    // Rear bumper
    glBegin(GL_QUADS);
    glVertex2f(x, y + 8);
    glVertex2f(x + 7, y + 8);
    glVertex2f(x + 7, y + 24);
    glVertex2f(x, y + 24);
    glEnd();

    // Cabin
    glColor3f(0.88f, 0.88f, 0.90f);
    glBegin(GL_POLYGON);
    glVertex2f(x + 14, y + 30);
    glVertex2f(x + 66, y + 30);
    glVertex2f(x + 60, y + 48);
    glVertex2f(x + 20, y + 48);
    glEnd();

    // Windshield
    glColor3f(0.55f, 0.75f, 0.90f);
    glBegin(GL_QUADS);
    glVertex2f(x + 42, y + 31);
    glVertex2f(x + 58, y + 31);
    glVertex2f(x + 57, y + 46);
    glVertex2f(x + 43, y + 46);
    glEnd();

    // Rear window
    glBegin(GL_QUADS);
    glVertex2f(x + 22, y + 31);
    glVertex2f(x + 38, y + 31);
    glVertex2f(x + 37, y + 46);
    glVertex2f(x + 23, y + 46);
    glEnd();

    // Light bar base (black bar on roof)
    glColor3f(0.12f, 0.12f, 0.14f);
    glBegin(GL_QUADS);
    glVertex2f(x + 26, y + 48);
    glVertex2f(x + 54, y + 48);
    glVertex2f(x + 54, y + 52);
    glVertex2f(x + 26, y + 52);
    glEnd();

    // Red light (left of bar)
    glColor3f(0.95f, 0.12f, 0.12f);
    drawCircle(x + 32, y + 50, 4, 10);

    // Blue light (right of bar)
    glColor3f(0.15f, 0.35f, 0.98f);
    drawCircle(x + 48, y + 50, 4, 10);

    // Wheels
    glColor3f(0.12f, 0.12f, 0.12f);
    drawCircle(x + 17, y + 9, 13, 22);
    drawCircle(x + 62, y + 9, 13, 22);
    glColor3f(0.72f, 0.72f, 0.74f);
    drawCircle(x + 17, y + 9, 6, 16);
    drawCircle(x + 62, y + 9, 6, 16);
    glColor3f(0.48f, 0.48f, 0.50f);
    drawCircle(x + 17, y + 9, 2, 8);
    drawCircle(x + 62, y + 9, 2, 8);

    // Headlights
    if (sceneMode == MODE_NIGHT)
    {
        glColor3f(1.0f, 1.0f, 0.80f);
        drawCircle(x + 77, y + 19, 5, 12);
        glColor3f(1.0f, 1.0f, 0.50f);
        glBegin(GL_TRIANGLES);
        glVertex2f(x + 80, y + 19);
        glVertex2f(x + 120, y + 11);
        glVertex2f(x + 120, y + 26);
        glEnd();
        glColor3f(0.90f, 0.10f, 0.10f);
        drawCircle(x + 3, y + 19, 5, 10);
    }
    else
    {
        glColor3f(0.95f, 0.92f, 0.72f);
        drawCircle(x + 76, y + 18, 5, 12);
        glColor3f(0.80f, 0.22f, 0.22f);
        drawCircle(x + 4, y + 18, 4, 10);
    }
}


//   Draw Police Car (right-to-left) 

void drawPoliceCarRTL(float x, float y)
{
    // Police car body - white
    glColor3f(0.94f, 0.94f, 0.94f);
    glBegin(GL_QUADS);
    glVertex2f(x, y + 8);
    glVertex2f(x + 80, y + 8);
    glVertex2f(x + 80, y + 30);
    glVertex2f(x, y + 30);
    glEnd();

    // Blue stripe along the side
    glColor3f(0.10f, 0.28f, 0.75f);
    glBegin(GL_QUADS);
    glVertex2f(x + 8, y + 14);
    glVertex2f(x + 72, y + 14);
    glVertex2f(x + 72, y + 20);
    glVertex2f(x + 8, y + 20);
    glEnd();

    // Front bumper (LEFT for RTL)
    glColor3f(0.55f, 0.55f, 0.58f);
    glBegin(GL_QUADS);
    glVertex2f(x, y + 8);
    glVertex2f(x + 7, y + 8);
    glVertex2f(x + 7, y + 24);
    glVertex2f(x, y + 24);
    glEnd();

    // Rear bumper
    glBegin(GL_QUADS);
    glVertex2f(x + 73, y + 8);
    glVertex2f(x + 80, y + 8);
    glVertex2f(x + 80, y + 24);
    glVertex2f(x + 73, y + 24);
    glEnd();

    // Cabin
    glColor3f(0.88f, 0.88f, 0.90f);
    glBegin(GL_POLYGON);
    glVertex2f(x + 14, y + 30);
    glVertex2f(x + 66, y + 30);
    glVertex2f(x + 60, y + 48);
    glVertex2f(x + 20, y + 48);
    glEnd();

    // Windshield (left side for RTL)
    glColor3f(0.55f, 0.75f, 0.90f);
    glBegin(GL_QUADS);
    glVertex2f(x + 22, y + 31);
    glVertex2f(x + 38, y + 31);
    glVertex2f(x + 37, y + 46);
    glVertex2f(x + 23, y + 46);
    glEnd();

    // Rear window
    glBegin(GL_QUADS);
    glVertex2f(x + 42, y + 31);
    glVertex2f(x + 58, y + 31);
    glVertex2f(x + 57, y + 46);
    glVertex2f(x + 43, y + 46);
    glEnd();

    // Light bar base (black bar on roof)
    glColor3f(0.12f, 0.12f, 0.14f);
    glBegin(GL_QUADS);
    glVertex2f(x + 26, y + 48);
    glVertex2f(x + 54, y + 48);
    glVertex2f(x + 54, y + 52);
    glVertex2f(x + 26, y + 52);
    glEnd();

    // Blue light (left of bar)
    glColor3f(0.15f, 0.35f, 0.98f);
    drawCircle(x + 32, y + 50, 4, 10);

    // Red light (right of bar)
    glColor3f(0.95f, 0.12f, 0.12f);
    drawCircle(x + 48, y + 50, 4, 10);

    // Wheels
    glColor3f(0.12f, 0.12f, 0.12f);
    drawCircle(x + 17, y + 9, 13, 22);
    drawCircle(x + 62, y + 9, 13, 22);
    glColor3f(0.72f, 0.72f, 0.74f);
    drawCircle(x + 17, y + 9, 6, 16);
    drawCircle(x + 62, y + 9, 6, 16);
    glColor3f(0.48f, 0.48f, 0.50f);
    drawCircle(x + 17, y + 9, 2, 8);
    drawCircle(x + 62, y + 9, 2, 8);

    // Headlights (LEFT for RTL)
    if (sceneMode == MODE_NIGHT)
    {
        glColor3f(1.0f, 1.0f, 0.80f);
        drawCircle(x + 3, y + 19, 5, 12);
        glColor3f(1.0f, 1.0f, 0.50f);
        glBegin(GL_TRIANGLES);
        glVertex2f(x, y + 19);
        glVertex2f(x - 40, y + 11);
        glVertex2f(x - 40, y + 26);
        glEnd();
        glColor3f(0.90f, 0.10f, 0.10f);
        drawCircle(x + 77, y + 19, 5, 10);
    }
    else
    {
        glColor3f(0.95f, 0.92f, 0.72f);
        drawCircle(x + 4, y + 18, 5, 12);
        glColor3f(0.80f, 0.22f, 0.22f);
        drawCircle(x + 76, y + 18, 4, 10);
    }
}






void initVehicles()
{
    // Initialize lane 1 (left-to-right) with 2 starting vehicles
    lane1Count = 2;
    lane1X[0] = -100.0f;
    lane1Type[0] = 0;              // red car
    lane1X[1] = -300.0f;
    lane1Type[1] = 3;              // bus

    // Initialize lane 2 (right-to-left) with 2 starting vehicles
    lane2Count = 2;
    lane2X[0] = (float)winW + 100.0f;
    lane2Type[0] = 4;              // police car
    lane2X[1] = (float)winW + 300.0f;
    lane2Type[1] = 1;              // cyan car
}


//   Draw Bus (left-to-right)

void drawBus(float x, float y)
{
    float br = (sceneMode == MODE_NIGHT || sceneMode == MODE_RAIN) ? 0.78f : 1.0f;

    glColor3f(0.88f * br, 0.55f * br, 0.05f * br);
    drawRect(x, y, 115, 44);

    // roof
    glColor3f(0.78f * br, 0.45f * br, 0.04f * br);
    glBegin(GL_POLYGON);
    glVertex2f(x + 3, y + 44); glVertex2f(x + 112, y + 44);
    glVertex2f(x + 110, y + 52); glVertex2f(x + 5, y + 52);
    glEnd();

    // windows
    for (int i = 0; i < 5; i++)
    {
        float wx = x + 8 + i * 21;
        if (sceneMode == MODE_NIGHT || sceneMode == MODE_RAIN)
            glColor3f(1.0f, 0.88f, 0.38f);
        else
            glColor3f(0.62f, 0.82f, 0.94f);
        drawRect(wx, y + 22, 14, 18);
    }

    // door
    glColor3f(0.70f * br, 0.42f * br, 0.03f * br);
    drawRect(x + 90, y + 2, 18, 38);

    // destination sign strip
    glColor3f(0.1f, 0.1f, 0.55f);
    drawRect(x + 18, y + 44, 68, 8);

    // wheels
    glColor3f(0.12f, 0.12f, 0.12f);
    drawCircle(x + 20, y + 2, 12, 18);
    drawCircle(x + 92, y + 2, 12, 18);
    glColor3f(0.62f, 0.62f, 0.62f);
    drawCircle(x + 20, y + 2, 6, 14);
    drawCircle(x + 92, y + 2, 6, 14);

    // lights
    if (sceneMode == MODE_NIGHT || sceneMode == MODE_RAIN)
    {
        glColor3f(1.0f, 1.0f, 0.60f);
        drawCircle(x + 113, y + 32, 5, 12);
        drawCircle(x + 113, y + 18, 5, 12);
        glColor3f(0.88f, 0.12f, 0.10f);
        drawCircle(x + 2, y + 25, 4, 10);
    }
    else
    {
        glColor3f(0.90f, 0.88f, 0.70f);
        drawCircle(x + 112, y + 28, 5, 12);
        glColor3f(0.78f, 0.28f, 0.28f);
        drawCircle(x + 2, y + 28, 4, 10);
    }
}


//   Draw Ground / Grass strip

void drawGround()
{
    glBegin(GL_QUADS);

    if (sceneMode == MODE_NIGHT)
        glColor3f(0.06f, 0.16f, 0.05f);
    else if (sceneMode == MODE_FOGGY)
        glColor3f(0.30f, 0.48f, 0.28f);
    else if (sceneMode == MODE_RAIN)
        glColor3f(0.16f, 0.42f, 0.14f);
    else if (sceneMode == MODE_SUNSET)
        glColor3f(0.34f, 0.42f, 0.16f);
    else
        glColor3f(0.22f, 0.58f, 0.18f);   // rich vivid green

    glVertex2f(0, 188);
    glVertex2f(winW, 188);

    if (sceneMode == MODE_NIGHT)
        glColor3f(0.10f, 0.24f, 0.08f);
    else if (sceneMode == MODE_FOGGY)
        glColor3f(0.36f, 0.55f, 0.33f);
    else if (sceneMode == MODE_RAIN)
        glColor3f(0.20f, 0.50f, 0.16f);
    else if (sceneMode == MODE_SUNSET)
        glColor3f(0.42f, 0.50f, 0.20f);
    else
        glColor3f(0.35f, 0.72f, 0.24f);   // bright fresh green at top

    glVertex2f(winW, 210);
    glVertex2f(0, 210);
    glEnd();
}


// Draw rain effect

void drawRain()
{
    if (sceneMode != MODE_RAIN) return;

    // draw each raindrop as a short slanted line
    glColor4f(0.60f, 0.72f, 0.85f, 0.65f);
    glLineWidth(1.2f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glBegin(GL_LINES);
    for (int i = 0; i < NUM_RAINDROPS; i++)
    {
        glVertex2f(rainX[i], rainY[i]);// start point of raindrop
        glVertex2f(rainX[i] + 4.0f, rainY[i] - 14.0f);
    }
    glEnd();
    glLineWidth(1.0f);
}


//Draw fog overlay

void drawFog()
{
    if (sceneMode != MODE_FOGGY) return;

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // thick lower fog layer (ground level)
    glBegin(GL_QUADS);
    glColor4f(0.88f, 0.90f, 0.92f, 0.60f);
    glVertex2f(0, 18);
    glVertex2f(winW, 18);
    glColor4f(0.88f, 0.90f, 0.92f, 0.20f);
    glVertex2f(winW, 220);
    glVertex2f(0, 220);
    glEnd();

    // upper fog layer (buildings fade away)
    glBegin(GL_QUADS);
    glColor4f(0.85f, 0.87f, 0.90f, 0.10f);
    glVertex2f(0, 220);
    glVertex2f(winW, 220);
    glColor4f(0.85f, 0.87f, 0.90f, 0.38f);
    glVertex2f(winW, winH);
    glVertex2f(0, winH);
    glEnd();
}


//Initialize rain drop positions 

void initRain()
{
    for (int i = 0; i < NUM_RAINDROPS; i++)
    {
        rainX[i] = (float)(rand() % winW);
        rainY[i] = (float)(rand() % winH);
        rainSpeed[i] = 6.0f + (float)(rand() % 6);
    }
}



//   Main Display Function

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    drawSky();


    drawStars();
    drawMoon();

    drawSun();
    drawSunsetSun();

    drawCloud(cloud1x, 470);
    drawCloud(cloud2x, 490);
    drawCloud(cloud3x, 460);


    drawPlane();
    drawPlane2(560.0f);

    drawAllBuildings();

    drawGround();

    drawTree(50, 190);
    drawTree(155, 190);
    drawTree(310, 190);
    drawTree(458, 190);
    drawTree(610, 190);
    drawTree(740, 190);
    drawTree(870, 190);

    drawBush(100, 195);
    drawBush(250, 195);
    drawBush(390, 195);
    drawBush(540, 195);
    drawBush(680, 195);
    drawBush(820, 195);

    drawStreetLight(90, 190);
    drawStreetLight(220, 190);
    drawStreetLight(380, 190);
    drawStreetLight(520, 190);
    drawStreetLight(660, 190);
    drawStreetLight(800, 190);


    drawRoad();


    drawRailway();

    //  Lane 1: Left-to-Right
    for (int i = 0; i < lane1Count; i++)
    {
        if (lane1Type[i] == 0) drawCar(lane1X[i], 140, 0.85f, 0.15f, 0.15f);  // red car
        else if (lane1Type[i] == 1) drawCar(lane1X[i], 140, 0.15f, 0.40f, 0.85f);  // blue car
        else if (lane1Type[i] == 2) drawCar(lane1X[i], 140, 0.15f, 0.65f, 0.25f);  // green car
        else if (lane1Type[i] == 3) drawBus(lane1X[i], 140);                         // city bus
        else if (lane1Type[i] == 4) drawPoliceCar(lane1X[i], 140);                   // police car
    }

    // Lane 2: Right-to-Left 
    for (int i = 0; i < lane2Count; i++)
    {
        if (lane2Type[i] == 0) drawCarRTL(lane2X[i], 80, 0.90f, 0.85f, 0.08f);  // yellow car
        else if (lane2Type[i] == 1) drawCarRTL(lane2X[i], 80, 0.08f, 0.85f, 0.90f);  // cyan car
        else if (lane2Type[i] == 2) drawCarRTL(lane2X[i], 80, 0.92f, 0.92f, 0.92f);  // white car
        else if (lane2Type[i] == 3) drawBus(lane2X[i], 80);                            // city bus
        else if (lane2Type[i] == 4) drawPoliceCarRTL(lane2X[i], 80);                   // police car RTL
    }

    //Train
    drawTrain(trainX);

    // Fog overlay 
    drawFog();

    //  Rain drop
    drawRain();

    glutSwapBuffers();
}



//   Timer / Animation Update

void update(int value)
{
    // move clouds (slow parallax)
    cloud1x -= cloudSpeed;
    cloud2x -= cloudSpeed * 0.8f;
    cloud3x -= cloudSpeed * 1.1f;

    // cloude screen cross korle abar right side theke asbe
    if (cloud1x < -120) cloud1x = (float)winW + 50;
    if (cloud2x < -120) cloud2x = (float)winW + 80;
    if (cloud3x < -120) cloud3x = (float)winW + 30;

    // Move Lane 1 (Left-to-Right)
    for (int i = 0; i < lane1Count; i++)
    {
        lane1X[i] += lane1Speed;

        // When car exits right side, remove it and add a new one at the left
        if (lane1X[i] > winW + 100.0f)
        {
            // Remove this car from the array
            for (int j = i; j < lane1Count - 1; j++)
            {
                lane1X[j] = lane1X[j + 1];
                lane1Type[j] = lane1Type[j + 1];
            }
            lane1Count--;
            i--;  // adjust index since we removed an element
        }
    }

    // Add new car to Lane 1 if count is less than max and last car is far enough
    if (lane1Count < MAX_VEHICLES && (lane1Count == 0 || lane1X[lane1Count - 1] > 150.0f))
    {
        lane1X[lane1Count] = -100.0f;
        lane1Type[lane1Count] = rand() % 5;  // 0=red car, 1=blue car, 2=green car, 3=bus, 4=police car
        lane1Count++;
    }


    //Move Lane 2 (Right-to-Left)
    for (int i = 0; i < lane2Count; i++)
    {
        lane2X[i] -= lane2Speed;

        // When car exits left side, remove it and add a new one at the right
        if (lane2X[i] < -100.0f)
        {
            // Remove this car from the array
            for (int j = i; j < lane2Count - 1; j++)
            {
                lane2X[j] = lane2X[j + 1];
                lane2Type[j] = lane2Type[j + 1];
            }
            lane2Count--;
            i--;  // adjust index since we removed an element
        }
    }

    // Add new car to Lane 2 if count is less than max and last car is far enough
    if (lane2Count < MAX_VEHICLES && (lane2Count == 0 || lane2X[lane2Count - 1] < winW - 150.0f))
    {
        lane2X[lane2Count] = (float)winW + 100.0f;
        lane2Type[lane2Count] = rand() % 5;  // 0=yellow car, 1=cyan car, 2=white car, 3=bus, 4=police car
        lane2Count++;
    }

    // plane
    planeX += planeSpeed;
    if (planeX > winW + 200.0f) {
        planeX = -200.0f;
        plane2Active = true;
        planeX2 = (float)winW + 300.0f;
    }

    // second plane
    if (plane2Active) {
        planeX2 -= planeSpeed2;
        if (planeX2 < -300.0f) {
            plane2Active = false;
            planeX2 = (float)winW + 300.0f;
        }
    }

    // train animation
    tick++;
    trainX += trainSpeed;
    if (trainX > winW + 600.0f)
        trainX = -600.0f;

    //Rain animation -
    if (sceneMode == MODE_RAIN)
    {
        for (int i = 0; i < NUM_RAINDROPS; i++)
        {
            rainY[i] -= rainSpeed[i];
            rainX[i] += 1.5f;  // slight rightward drift (wind)

            // reset raindrop to top when it falls off screen
            if (rainY[i] < 0)
            {
                rainY[i] = (float)winH + 10;
                rainX[i] = (float)(rand() % winW);
            }
            if (rainX[i] > winW)
                rainX[i] = 0;
        }

    }
    

    //Sunset animation 
    if (sceneMode == MODE_SUNSET)
    {
        sunsetY -= sunsetSpeed;
        // when sun goes below horizon, wrap back to top for continuous loop
        if (sunsetY < 160.0f)
            sunsetY = 500.0f;
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);  // ~60fps
}



//   Keyboard Handler

void keyboard(unsigned char key, int x, int y)
{
    if (key == 'd' || key == 'D')
    {
        sceneMode = MODE_DAY;
        isNight = 0;
        printf("Switched to Day mode\n");
    }
    else if (key == 'n' || key == 'N')
    {
        sceneMode = MODE_NIGHT;
        isNight = 1;
        printf("Switched to Night mode\n");
    }
    else if (key == 'r' || key == 'R')
    {
        //Rain mode
        sceneMode = MODE_RAIN;
        isNight = 0;
        printf("Switched to Rain mode\n");
    }
    else if (key == 's' || key == 'S')
    {
        //Sunset mode
        sceneMode = MODE_SUNSET;
        isNight = 0;
        sunsetY = 420.0f;  // reset sun position
        printf("Switched to Sunset mode\n");
    }
    else if (key == 'f' || key == 'F')
    {
        //Foggy mode
        sceneMode = MODE_FOGGY;
        isNight = 0;
        printf("Switched to Foggy mode\n");
    }
    else if (key == 'q' || key == 'Q')
    {
        printf("Quitting...\n");
        exit(0);
    }

    glutPostRedisplay();
}


//   Reshape Handler

void reshape(int w, int h)
{
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, winW, 0, winH);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}


//   Main Function

int main(int argc, char** argv)
{

    // Initialize rain drop positions
    initRain();
    // Initialize vehicle convoy positions
    initVehicles();

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(winW, winH);
    glutInitWindowPosition(100, 80);
    glutCreateWindow("Smart City View");

    // setup OpenGL state
    glClearColor(0.5f, 0.8f, 1.0f, 1.0f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // register callbacks
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(16, update, 0);

    // setup projection
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, winW, 0, winH);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glutMainLoop();

    return 0;
}