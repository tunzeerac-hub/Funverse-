// ============================================================
// FUNVERSE - Ultimate Theme Park Simulation (Families Added)
// Environment: Code::Blocks + WinBGIm graphics.h
// ============================================================

#include <graphics.h>
#include <conio.h>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>

const int W = 1280;
const int H = 800;
const double PI = 3.14159265358979323846;

int frameNo = 0;
int pageNo = 0;
int speedValue = 2;
int ticketsSold = 0;
int visitorsEntered = 0;
int timeOfDay = 0;
int season = 0;
bool paused = false;
bool helpOpen = false;
bool lightsOn = true;

int playerX = 640;
int playerY = 450;
int playerDir = 0;

const int MAX_VISITORS = 12;
const int MAX_KIDS = 6;
const int MAX_PARTICLES = 100;

struct Visitor { int x, y, shirt, pants, phase, offset, speed; bool isOld; };
Visitor visitors[MAX_VISITORS];

struct Kid { int x, y, shirt, pants, mode, phase; };
Kid kids[MAX_KIDS];

struct Particle { int x, y, vx, vy; };
Particle snow[MAX_PARTICLES];
Particle rain[MAX_PARTICLES];

int C(int r, int g, int b) { return COLOR(r, g, b); }

void fillRect(int x1, int y1, int x2, int y2, int col) {
    setcolor(col); setfillstyle(SOLID_FILL, col); bar(x1, y1, x2, y2);
}

void ellipseFill(int x, int y, int rx, int ry, int col) {
    setcolor(col); setfillstyle(SOLID_FILL, col); fillellipse(x, y, rx, ry);
}

void lineThick(int x1, int y1, int x2, int y2, int col, int thickness = 2) {
    setcolor(col); setlinestyle(SOLID_LINE, 0, thickness); line(x1, y1, x2, y2); setlinestyle(SOLID_LINE, 0, 1);
}

void textAt(int x, int y, const char *s, int col = WHITE, int size = 1, int bg = -1) {
    setcolor(col); settextstyle(DEFAULT_FONT, HORIZ_DIR, size);
    if (bg != -1) setbkcolor(bg);
    outtextxy(x, y, (char*)s);
}

void roundedBox(int x1, int y1, int x2, int y2, int col) {
    setcolor(col); setfillstyle(SOLID_FILL, col);
    bar(x1 + 10, y1, x2 - 10, y2); bar(x1, y1 + 10, x2, y2 - 10);
    fillellipse(x1 + 10, y1 + 10, 10, 10); fillellipse(x2 - 10, y1 + 10, 10, 10);
    fillellipse(x1 + 10, y2 - 10, 10, 10); fillellipse(x2 - 10, y2 - 10, 10, 10);
}

void initPeople() {
    int shirt[MAX_VISITORS] = {C(235,90,110), C(65,155,220), C(255,175,65), C(160,100,205), C(70,180,130), C(245,130,65), C(90,120,220), C(220,90,160), C(100,200,200), C(200,100,200), C(150,150,250), C(250,150,150)};
    int pants[MAX_VISITORS] = {C(45,55,85), C(55,65,75), C(80,55,110), C(45,70,60), C(70,65,55), C(45,55,90), C(70,50,60), C(55,70,90), C(60,60,60), C(50,80,50), C(90,60,60), C(40,40,80)};
    for (int i = 0; i < MAX_VISITORS; i++) {
        visitors[i].x = 100 + (i * 90) % 1100;
        visitors[i].y = 390 + (i % 5) * 18; // Spread out more
        visitors[i].shirt = shirt[i]; visitors[i].pants = pants[i];
        visitors[i].phase = i * 5; visitors[i].offset = i * 43;
        visitors[i].speed = 1 + (i % 4);
        visitors[i].isOld = (i % 4 == 0);
    }
}

void initKids() {
    int shirt[MAX_KIDS] = {C(255,100,170), C(100,210,120), C(255,210,70), C(120,160,255), C(255,145,80), C(190,120,245)};
    for (int i = 0; i < MAX_KIDS; i++) {
        kids[i].x = 780 + (i % 4) * 80; kids[i].y = 550 + (i / 4) * 30;
        kids[i].shirt = shirt[i]; kids[i].pants = C(55,65,105);
        kids[i].mode = i % 3; kids[i].phase = i * 27;
    }
}

void initWeather() {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        snow[i].x = rand() % W; snow[i].y = rand() % H;
        snow[i].vx = (rand() % 3) - 1; snow[i].vy = 1 + rand() % 3;
        rain[i].x = rand() % W; rain[i].y = rand() % H;
        rain[i].vx = -2; rain[i].vy = 7 + rand() % 5;
    }
}

void drawUmbrella(int x, int y, int color) {
    lineThick(x, y, x, y - 22, C(60, 60, 60), 2);
    setcolor(color);
    setfillstyle(SOLID_FILL, color);
    pieslice(x, y - 22, 0, 180, 25);
    setcolor(C(40, 40, 40));
    arc(x, y - 22, 0, 180, 25);
    lineThick(x - 25, y - 22, x + 25, y - 22, C(40, 40, 40), 1);
}

void drawChildWithRaincoat(int x, int y, int shirt, int pants, int phase) {
    int head = 10; int body = 22;
    int swing = (phase % 2 == 0) ? 5 : -5;
    int skin = C(238,185,145); int raincoatColor = C(255, 220, 50);

    ellipseFill(x, y + body + 17, 10, 3, C(75,90,65));

    lineThick(x - 3, y + body - 1, x - 7 + swing, y + body + 14, pants, 4);
    lineThick(x + 3, y + body - 1, x + 7 - swing, y + body + 14, pants, 4);
    lineThick(x - 7 + swing, y + body + 14, x - 1 + swing, y + body + 16, C(35,30,30), 4);
    lineThick(x + 7 - swing, y + body + 14, x + 14 - swing, y + body + 16, C(35,30,30), 4);

    lineThick(x - 6, y + 7, x - 12 - swing / 2, y + body - 2, skin, 4);
    lineThick(x + 6, y + 7, x + 12 + swing / 2, y + body - 2, skin, 4);

    setcolor(raincoatColor);
    setfillstyle(SOLID_FILL, raincoatColor);
    bar(x - 10, y - 2, x + 10, y + body + 5);
    pieslice(x, y + body + 5, 0, 180, 10);

    lineThick(x - 10, y + body - 5, x + 10, y + body - 5, C(200, 180, 40), 2);

    fillRect(x - 3, y - 2, x + 3, y + 7, skin);
    ellipseFill(x, y - head, head, head, skin);
    ellipseFill(x, y - head - 2, head + 2, head - 2, raincoatColor); // Hood
    ellipseFill(x - 3, y - head, 1, 2, C(25,25,25));
    ellipseFill(x + 3, y - head, 1, 2, C(25,25,25));
    setcolor(C(120,55,55)); arc(x, y - head + 4, 205, 335, 3);
}

void drawHuman(int x, int y, int shirt, int pants, int phase, bool child = false, bool hasUmbrella = false) {
    int head = child ? 10 : 10; int body = child ? 22 : 23;
    int swing = (phase % 2 == 0) ? 5 : -5;
    int skin = C(238,185,145); int hair = C(55,35,25);

    ellipseFill(x, y + body + 17, child ? 10 : 12, 3, C(75,90,65));
    lineThick(x - 3, y + body - 1, x - 7 + swing, y + body + 14, pants, 4);
    lineThick(x + 3, y + body - 1, x + 7 - swing, y + body + 14, pants, 4);
    lineThick(x - 7 + swing, y + body + 14, x - 1 + swing, y + body + 16, C(35,30,30), 4);
    lineThick(x + 7 - swing, y + body + 14, x + 14 - swing, y + body + 16, C(35,30,30), 4);
    lineThick(x - 6, y + 7, x - 12 - swing / 2, y + body - 2, skin, 4);
    lineThick(x + 6, y + 7, x + 12 + swing / 2, y + body - 2, skin, 4);
    ellipseFill(x, y + body / 2, child ? 8 : 9, body / 2, shirt);
    fillRect(x - 3, y - 2, x + 3, y + 7, skin);
    ellipseFill(x, y - head, head, head, skin);
    ellipseFill(x, y - head - 5, head, 5, hair);
    ellipseFill(x - head + 2, y - head - 1, 4, 6, hair);
    ellipseFill(x - 3, y - head, 1, 2, C(25,25,25));
    ellipseFill(x + 3, y - head, 1, 2, C(25,25,25));
    setcolor(C(120,55,55)); arc(x, y - head + 4, 205, 335, 3);

    if (hasUmbrella) {
        drawUmbrella(x, y - head - 5, C(200, 50, 50));
    }
}

void drawOldHuman(int x, int y, int shirt, int pants, int phase, bool hasUmbrella = false) {
    int head = 10, body = 23;
    int swing = (phase % 2 == 0) ? 2 : -2;
    int skin = C(230,180,140); int hair = C(220,220,220);

    ellipseFill(x, y + body + 17, 12, 3, C(75,90,65));
    lineThick(x - 3, y + body - 1, x - 4 + swing, y + body + 14, pants, 4);
    lineThick(x + 3, y + body - 1, x + 4 - swing, y + body + 14, pants, 4);
    lineThick(x - 4 + swing, y + body + 14, x - 1 + swing, y + body + 16, C(35,30,30), 4);
    lineThick(x + 4 - swing, y + body + 14, x + 8 - swing, y + body + 16, C(35,30,30), 4);

    lineThick(x - 6, y + 7, x - 10 - swing / 2, y + body - 2, skin, 4);
    lineThick(x + 6, y + 7, x + 10 + swing / 2, y + body - 2, skin, 4);
    lineThick(x + 10 + swing / 2, y + body - 2, x + 12 + swing / 2, y + body + 15, C(115,72,42), 2);

    ellipseFill(x, y + body / 2, 9, body / 2, shirt);
    fillRect(x - 3, y - 2, x + 3, y + 7, skin);
    ellipseFill(x, y - head, head, head, skin);
    ellipseFill(x, y - head - 4, head, 4, hair);
    ellipseFill(x - head + 2, y - head - 1, 3, 4, hair);
    ellipseFill(x + head - 2, y - head - 1, 3, 4, hair);
    ellipseFill(x - 3, y - head, 1, 2, C(25,25,25));
    ellipseFill(x + 3, y - head, 1, 2, C(25,25,25));
    setcolor(C(120,55,55)); arc(x, y - head + 4, 205, 335, 3);

    if (hasUmbrella) {
        drawUmbrella(x, y - head - 5, C(50, 100, 200));
    }
}

void drawPlayer(int x, int y, int phase) {
    bool umb = (season == 2);
    drawHuman(x, y, C(45,135,235), C(35,48,85), phase, false, umb);
    ellipseFill(x, y - 20, 11, 4, C(225,45,60));
    fillRect(x - 11, y - 20, x + 11, y - 17, C(225,45,60));
}

void drawCloud(int x, int y) {
    int col = (timeOfDay == 2) ? C(65,75,105) : (timeOfDay == 1) ? C(255,175,140) : C(248,252,255);
    ellipseFill(x, y, 22, 13, col); ellipseFill(x + 22, y - 9, 23, 19, col);
    ellipseFill(x + 47, y, 24, 14, col); fillRect(x - 1, y, x + 49, y + 10, col);
}

void drawTree(int x, int y) {
    fillRect(x - 7, y - 2, x + 7, y + 48, C(115,72,42));
    int a = C(40,145,75), b = C(55,165,85), d = C(30,120,65);
    if (season == 1) { a = C(220,235,245); b = C(200,220,240); d = C(180,210,235); }
    if (season == 2) { a = C(35,105,65); b = C(45,125,75); d = C(30,90,55); }
    ellipseFill(x, y - 22, 27, 28, a); ellipseFill(x - 18, y - 8, 20, 20, b);
    ellipseFill(x + 18, y - 8, 20, 20, d); ellipseFill(x - 7, y - 36, 13, 13, a);
}

void drawSkyAndGround() {
    int sky = (timeOfDay == 2) ? C(13,24,55) : (timeOfDay == 1) ? C(225,125,95) : C(105,190,238);
    fillRect(0, 0, W, 120, sky);

    if (timeOfDay == 2) {
        ellipseFill(1090, 70, 38, 38, C(255,235,165)); ellipseFill(1107, 57, 33, 35, sky);
        for (int i = 0; i < 55; i++) {
            int x = (i * 113 + 37) % W; int y = (i * 47 + 21) % 100;
            ellipseFill(x, y, 1, 1, C(255,250,220));
        }
    } else if (timeOfDay == 1) {
        ellipseFill(1090, 100, 52, 52, C(255,155,65)); ellipseFill(1090, 100, 40, 40, C(255,205,100));
        drawCloud((frameNo / 2) % 1450 - 100, 40);
    } else {
        ellipseFill(1090, 50, 42, 42, C(255,220,75));
        drawCloud((frameNo / 2) % 1450 - 100, 40); drawCloud(410 - (frameNo / 4) % 500, 60);
        drawCloud(850 + (frameNo / 5) % 500, 50);
    }

    int hill = (season == 1) ? C(205,220,230) : (season == 2) ? C(55,120,80) : C(75,155,110);
    int lawn = (season == 1) ? C(225,235,240) : (season == 2) ? C(45,125,75) : C(65,150,80);
    int path = (season == 1) ? C(190,205,215) : (season == 2) ? C(125,115,100) : C(218,192,150);
    int lowerLawn = (season == 1) ? C(215,225,230) : (season == 2) ? C(40,115,70) : C(55,140,75);

    if (timeOfDay == 2) { lawn = C(28,65,52); path = C(90,85,78); hill = C(35,60,65); lowerLawn = C(20,50,40); }
    else if (timeOfDay == 1) { lawn = C(60,120,75); path = C(190,155,120); lowerLawn = C(50,100,65); }

    setcolor(hill); setfillstyle(SOLID_FILL, hill);
    fillellipse(250, 120, 260, 40);
    fillellipse(640, 120, 320, 50);
    fillellipse(1050, 120, 280, 40);

    // Upper Green Field (120 to 380)
    fillRect(0, 120, W, 380, lawn);

    // Walking Path (380 to 490)
    fillRect(0, 380, W, 490, path);
    lineThick(0, 380, W, 380, C(245,220,175), 2);
    lineThick(0, 490, W, 490, C(245,220,175), 2);

    // Lower Green Field (490 to H)
    fillRect(0, 490, W, H, lowerLawn);

    drawTree(380, 150); drawTree(680, 150); drawTree(900, 150);
}

void drawEntryGate() {
    int left = 50, right = 200, top = 200, bottom = 310;
    fillRect(left, top, left + 20, bottom, C(135,70,35));
    fillRect(right - 20, top, right, bottom, C(135,70,35));
    fillRect(left + 18, top, right - 18, top + 12, C(160,85,45));
    fillRect(left + 20, top + 15, right - 20, bottom, C(40,65,55));
    fillRect(left - 5, top - 60, right + 5, top - 15, C(25,50,90));
    fillRect(left, top - 55, right, top - 20, C(255,218,103));
    textAt(left + 30, top - 45, "FUNVERSE", C(65,50,75), 2, C(255,218,103));

    for (int i = 0; i < 7; i++) {
        int col = ((frameNo / 10 + i) % 2) ? C(255,255,100) : C(255,100,100);
        ellipseFill(left + 20 + i * 22, top + 6, 3, 3, col);
    }
    textAt(left + 35, bottom + 5, "PARK ENTRANCE", WHITE, 1, C(65,150,80));
}

void drawTicketBooth() {
    fillRect(230, 210, 340, 300, C(244,171,91));
    fillRect(220, 190, 350, 220, C(174,48,61));
    fillRect(245, 230, 325, 255, C(255,244,211));
    textAt(265, 238, "TICKETS", C(95,55,42), 1, C(255,244,211));
    fillRect(255, 265, 315, 285, C(90,165,195));
    textAt(275, 272, "OPEN", WHITE, 1, C(90,165,195));
    drawHuman(300, 260, C(54,135,185), C(48,56,90), frameNo / 8, true, season == 2);
    textAt(230, 305, "TICKET COUNTER", WHITE, 1, C(65,150,80));
}

void drawFamilies() {
    // Family 1 (Left side walking right)
    int f1_baseX = (frameNo * 1) % (W + 400) - 200;
    int f1_y = 420;
    drawHuman(f1_baseX, f1_y, C(50, 50, 150), C(40, 40, 40), frameNo / 6, false, season == 2); // Dad
    drawHuman(f1_baseX - 40, f1_y + 5, C(200, 50, 150), C(60, 60, 60), frameNo / 6 + 2, false, season == 2); // Mom
    if(season == 2) drawChildWithRaincoat(f1_baseX - 20, f1_y + 15, C(255,255,0), C(50,50,50), frameNo/5);
    else drawHuman(f1_baseX - 20, f1_y + 15, C(255, 200, 50), C(50, 50, 50), frameNo / 5, true, false); // Child

    // Family 2 (Right side walking left)
    int f2_baseX = W - ((frameNo * 1 + 200) % (W + 400));
    int f2_y = 450;
    drawOldHuman(f2_baseX, f2_y, C(150, 100, 50), C(80, 70, 60), frameNo / 12, season == 2); // Grandpa
    drawHuman(f2_baseX + 35, f2_y - 5, C(50, 150, 150), C(40, 40, 40), frameNo / 7, false, season == 2); // Young Man
    if(season == 2) drawChildWithRaincoat(f2_baseX + 15, f2_y + 10, C(50,200,50), C(50,50,50), frameNo/5 + 3);
    else drawHuman(f2_baseX + 15, f2_y + 10, C(50, 200, 50), C(50, 50, 50), frameNo / 5 + 3, true, false); // Child
}

void drawQueueAndVisitors() {
    for (int x = 230; x <= 330; x += 30) {
        fillRect(x - 2, 315, x + 2, 360, C(205,190,155)); ellipseFill(x, 315, 5, 5, C(218,190,135));
    }
    lineThick(230, 328, 330, 328, C(185,40,60), 3); lineThick(230, 360, 330, 360, C(185,40,60), 3);

    if (season != 2) {
        for(int i=0; i<3; i++) drawHuman(245 + i*25, 325, visitors[i].shirt, visitors[i].pants, frameNo/8, true, false);

        // Scattered Visitors
        for (int i = 3; i < MAX_VISITORS; i++) {
            int x = (visitors[i].offset + frameNo * visitors[i].speed) % (W + 200) - 100;
            int y = 390 + (i % 5) * 18;

            if (visitors[i].isOld) {
                drawOldHuman(x, y, visitors[i].shirt, visitors[i].pants, frameNo / 12, false);
            } else {
                drawHuman(x, y, visitors[i].shirt, visitors[i].pants, frameNo / 6 + visitors[i].phase, i % 3 == 0, false);
            }
        }

        drawFamilies(); // Add the two families

        textAt(550, 470, "WELCOME! ENJOY YOUR DAY", WHITE, 1, C(218,192,150));
    }
}

void drawFishingArea() {
    // Wooden Pier
    fillRect(1080, 360, 1200, 370, C(150, 100, 50));
    fillRect(1085, 370, 1095, 400, C(120, 80, 40));
    fillRect(1185, 370, 1195, 400, C(120, 80, 40));

    // Fisherman 1
    int fx1 = 1120, fy1 = 340;
    drawHuman(fx1, fy1, C(200, 150, 50), C(60, 70, 100), 0, false, season == 2);
    lineThick(fx1 + 10, fy1, fx1 + 40, fy1 - 25, C(100, 60, 20), 2);
    setcolor(C(220, 220, 220)); setlinestyle(DOTTED_LINE, 0, 1);
    line(fx1 + 40, fy1 - 25, fx1 + 50, fy1 + 40);
    setlinestyle(SOLID_LINE, 0, 1);
    fillRect(fx1 - 20, fy1 + 10, fx1 - 5, fy1 + 25, C(120, 120, 130));

    // Fisherman 2
    int fx2 = 1160, fy2 = 340;
    drawHuman(fx2, fy2, C(150, 100, 200), C(70, 80, 120), 0, false, season == 2);
    lineThick(fx2 + 10, fy2, fx2 + 40, fy2 - 25, C(100, 60, 20), 2);
    setcolor(C(220, 220, 220)); setlinestyle(DOTTED_LINE, 0, 1);
    line(fx2 + 40, fy2 - 25, fx2 + 50, fy2 + 40);
    setlinestyle(SOLID_LINE, 0, 1);
}

void drawRiverBoating() {
    fillRect(1050, 120, W, 370, C(35,145,205));
    lineThick(1050, 120, W, 120, C(115,190,115), 4);
    lineThick(1050, 370, W, 370, C(115,190,115), 4);

    for (int y = 140; y < 350; y += 30) {
        int shift = (frameNo / 3 + y) % 40;
        lineThick(1060 + shift, y, 1110 + shift, y, C(125,220,245), 2);
    }

    for (int b = 0; b < 2; b++) {
        int x = 1080 + (frameNo * (b ? 1 : 2) + b * 80) % 130;
        int y = 180 + b * 70;
        int boatCol = b ? C(245,170,55) : C(225,65,75);
        int pts[8] = {x, y, x + 40, y, x + 35, y + 12, x + 5, y + 12};
        setcolor(C(80,45,35)); setfillstyle(SOLID_FILL, boatCol); fillpoly(4, pts);
        lineThick(x + 20, y - 15, x + 20, y, C(90,65,45), 2);
        int sail[6] = {x + 22, y - 13, x + 35, y - 2, x + 22, y - 2};
        setcolor(WHITE); setfillstyle(SOLID_FILL, C(250,245,220)); fillpoly(3, sail);
    }
    textAt(1130, 360, "RIVER BOATING", WHITE, 1, C(35,145,205));
}

void drawTeaStall() {
    fillRect(50, 520, 180, 610, C(150,85,45));
    fillRect(40, 500, 190, 530, C(185,45,55));
    fillRect(60, 540, 170, 570, C(255,238,190));
    textAt(85, 545, "TEA STALL", C(95,45,25), 1, C(255,238,190));
    drawHuman(150, 575, C(60,145,100), C(45,55,80), frameNo / 8, true, season == 2);
    textAt(65, 625, "FRESH TEA", WHITE, 1);
}

void drawHotDogStall() {
    fillRect(250, 520, 400, 610, C(235,155,65));
    fillRect(240, 500, 410, 530, C(175,45,45));
    fillRect(260, 540, 390, 570, C(255,240,205));
    textAt(290, 545, "HOT DOG", C(125,45,35), 1, C(255,240,205));
    drawHuman(370, 575, C(65,130,205), C(45,55,80), frameNo / 8, true, season == 2);
    textAt(265, 625, "FRESH & TASTY", WHITE, 1);
}

void drawFerrisWheel(int cx, int cy, int r, bool closed) {
    lineThick(cx, cy + 15, cx - 45, cy + r + 60, C(100,105,119), 9);
    lineThick(cx, cy + 15, cx + 45, cy + r + 60, C(100,105,119), 9);
    lineThick(cx - 45, cy + r + 60, cx + 45, cy + r + 60, C(100,105,119), 7);
    setcolor(C(245,248,255)); circle(cx, cy, r); circle(cx, cy, r - 5);
    ellipseFill(cx, cy, 11, 11, C(255,198,58));
    for (int i = 0; i < 10; i++) {
        double a = (closed ? 0.0 : frameNo * 0.018) + i * 2 * PI / 10;
        int x = cx + (int)(r * cos(a)); int y = cy + (int)(r * sin(a));
        lineThick(cx, cy, x, y, C(215,229,242), 2);
        int col = (i % 3 == 0) ? C(247,90,112) : (i % 3 == 1) ? C(255,205,72) : C(72,185,220);
        roundedBox(x - 13, y - 11, x + 13, y + 13, col); ellipseFill(x, y - 2, 4, 4, C(238,185,145));
    }
    textAt(cx - 45, cy + r + 55, "FERRIS WHEEL", WHITE, 1, C(65,150,80));
    if (closed) {
        int rx = cx - 35, ry = cy - 10, rw = 70, rh = 20;
        fillRect(rx, ry, rx + rw, ry + rh, C(20,20,30));
        textAt(rx + 15, ry + 5, "CLOSED", C(255,100,100), 1, C(20,20,30));
    }
}

void drawBumperCars(int cx, int cy, bool closed) {
    setcolor(C(75,80,95)); setfillstyle(SOLID_FILL, C(55,60,75));
    fillellipse(cx, cy + 18, 45, 18);
    setcolor(C(210,220,230)); ellipse(cx, cy + 18, 0, 360, 45, 18);

    for (int i = 0; i < 6; i++) {
        double a = i * 2 * PI / 6; int px = cx + (int)(43 * cos(a)); int py = cy + 18 + (int)(16 * sin(a));
        lineThick(px, py - 6, px, py + 4, C(150,150,160), 2); ellipseFill(px, py - 8, 3, 3, C(255,220,80));
    }

    for (int i = 0; i < 3; i++) {
        double a = closed ? i * 2 * PI / 3 : frameNo * 0.035 + i * 2 * PI / 3;
        int x = cx + (int)(20 * cos(a)); int y = cy + 18 + (int)(8 * sin(a));
        int col = (i == 0) ? C(230,65,75) : (i == 1) ? C(65,145,235) : C(255,195,55);

        roundedBox(x - 14, y - 12, x + 14, y + 6, col); // Car Body
        fillRect(x - 9, y - 18, x + 9, y - 8, C(225,240,250)); // Windshield
        lineThick(x - 10, y - 8, x + 10, y - 8, C(180,190,200), 1); // Hood line
        ellipseFill(x - 10, y + 6, 5, 4, C(25,25,30)); // Wheel 1
        ellipseFill(x + 10, y + 6, 5, 4, C(25,25,30)); // Wheel 2
        ellipseFill(x - 7, y - 11, 3, 3, C(255, 255, 200)); // Headlight 1
        ellipseFill(x + 7, y - 11, 3, 3, C(255, 255, 200)); // Headlight 2
        ellipseFill(x, y - 20, 5, 5, C(238,185,145)); // Driver head
    }
    textAt(cx - 43, cy + 30, "BUMPER CARS", WHITE, 1, C(65,150,80));
    if (closed) {
        int rx = cx - 45, ry = cy - 10, rw = 90, rh = 20;
        fillRect(rx, ry, rx + rw, ry + rh, C(20,20,30));
        textAt(rx + 15, ry + 5, "CLOSED", C(255,100,100), 1, C(20,20,30));
    }
}

void drawHorseRide(int cx, int cy, bool closed) {
    setcolor(C(245,225,170)); ellipse(cx, cy + 28, 0, 360, 45, 14); // Base
    ellipseFill(cx, cy + 20, 10, 10, C(255,205,65)); // Center pole top
    lineThick(cx, cy - 5, cx, cy + 28, C(210,210,220), 6); // Center pole

    for (int i = 0; i < 4; i++) {
        double a = (closed ? 0.0 : frameNo * 0.035) + i * 2 * PI / 4;
        int x = cx + (int)(35 * cos(a)); int y = cy + 10 + (int)(10 * sin(a));
        int horseCol = (i % 2) ? C(245,245,250) : C(170,95,55);

        // Pole
        lineThick(x, y - 8, x, y + 20, C(220,220,230), 2);

        // Horse Body
        ellipseFill(x, y + 6, 16, 8, horseCol);

        // Horse Head & Neck
        lineThick(x + 8, y + 2, x + 16, y - 6, horseCol, 6);
        ellipseFill(x + 18, y - 8, 7, 5, horseCol);

        // Ears & Mane
        lineThick(x + 16, y - 12, x + 18, y - 16, horseCol, 2);
        lineThick(x + 14, y - 10, x + 15, y - 14, horseCol, 2);
        lineThick(x + 12, y - 5, x + 15, y - 8, C(90,60,40), 3); // Mane

        // Legs
        lineThick(x - 10, y + 10, x - 12, y + 20, C(70,55,45), 3);
        lineThick(x + 6, y + 10, x + 8, y + 20, C(70,55,45), 3);
        lineThick(x - 5, y + 10, x - 7, y + 20, horseCol, 3);

        // Tail
        lineThick(x - 16, y + 2, x - 24, y + 10, horseCol, 3);
        lineThick(x - 16, y + 4, x - 22, y + 14, horseCol, 3);

        // Saddle
        ellipseFill(x, y + 4, 8, 4, C(200, 50, 50));
    }
    textAt(cx - 35, cy + 40, "HORSE RIDE", WHITE, 1, C(65,150,80));
    if (closed) {
        int rx = cx - 35, ry = cy - 10, rw = 70, rh = 20;
        fillRect(rx, ry, rx + rw, ry + rh, C(20,20,30));
        textAt(rx + 15, ry + 5, "CLOSED", C(255,100,100), 1, C(20,20,30));
    }
}

void drawMiniTrain(bool closed) {
    lineThick(400, 510, 900, 510, C(85,75,65), 5);
    lineThick(400, 520, 900, 520, C(85,75,65), 5);
    for (int x = 400; x <= 900; x += 24) {
        lineThick(x, 505, x, 525, C(185,155,115), 3);
    }

    if (!closed) {
        int baseX = 400 + (frameNo * 2) % 400;
        for (int car = 0; car < 3; car++) {
            int x = baseX - car * 58;
            if (x < 380) x += 500;
            int col = (car == 0) ? C(225,65,65) : (car == 1) ? C(65,145,225) : C(255,190,55);
            roundedBox(x, 480, x + 48, 506, col);
            fillRect(x + 7, 468, x + 39, 485, C(230,240,250));
            ellipseFill(x + 10, 508, 6, 6, C(35,35,40));
            ellipseFill(x + 38, 508, 6, 6, C(35,35,40));
            if (car == 0) {
                ellipseFill(x + 23, 475, 5, 5, C(238,185,145));
                fillRect(x + 3, 488, x + 9, 495, C(255,235,100));
            }
        }
    } else {
        roundedBox(600, 480, 648, 506, C(140,140,140));
        fillRect(607, 468, 639, 485, C(190,190,190));
        ellipseFill(610, 508, 6, 6, C(35,35,40));
        ellipseFill(638, 508, 6, 6, C(35,35,40));
        textAt(620, 525, "TRAIN CLOSED", C(255,100,100), 1, C(55,140,75));
    }
}

void drawCarousel(int cx, int cy, bool closed) {
    setcolor(WHITE); ellipse(cx, cy + 55, 0, 360, 75, 16);
    fillRect(cx - 5, cy - 5, cx + 5, cy + 60, C(210,205,215));
    setcolor(C(255,220,95)); setfillstyle(SOLID_FILL, C(230,76,135)); pieslice(cx, cy, 0, 360, 65); circle(cx, cy, 65);
    for (int i = 0; i < 8; i++) {
        double a = (closed ? 0.0 : frameNo * 0.025) + i * 2 * PI / 8;
        int x = cx + (int)(45 * cos(a)); int y = cy + (int)(45 * sin(a));
        lineThick(x, y - 15, x, y + 13, WHITE, 2);
        int col = (i % 2) ? C(255,219,80) : C(74,190,220);
        ellipseFill(x, y, 9, 13, col); ellipseFill(x, y - 4, 3, 3, C(238,185,145));
    }
    textAt(cx - 35, cy + 75, "CAROUSEL", WHITE, 1, C(65,150,80));
    if (closed) {
        int rx = cx - 35, ry = cy - 10, rw = 70, rh = 20;
        fillRect(rx, ry, rx + rw, ry + rh, C(20,20,30));
        textAt(rx + 15, ry + 5, "CLOSED", C(255,100,100), 1, C(20,20,30));
    }
}

void drawRollerCoaster(bool closed) {
    int xs[10] = {560, 600, 640, 680, 720, 760, 800, 840, 880, 920};
    int ys[10] = {300, 250, 210, 230, 290, 330, 280, 210, 230, 300};
    for (int i = 0; i < 9; i++) {
        lineThick(xs[i], ys[i], xs[i + 1], ys[i + 1], C(255,210,65), 7);
        lineThick(xs[i], ys[i] + 8, xs[i + 1], ys[i + 1] + 8, C(220,235,245), 2);
    }
    for (int i = 0; i < 9; i += 2) lineThick(xs[i], ys[i] + 7, xs[i], 380, C(120,95,70), 4);
    if (!closed) {
        int t = frameNo % 360;
        for (int c = 0; c < 3; c++) {
            int idx = (t / 40 + c * 2) % 9; int sub = t % 40;
            int x = xs[idx] + (xs[idx + 1] - xs[idx]) * sub / 40; int y = ys[idx] + (ys[idx + 1] - ys[idx]) * sub / 40;
            roundedBox(x - 21, y - 22, x + 21, y + 4, (c % 2) ? C(65,145,220) : C(232,75,75));
            for (int p = -1; p <= 1; p++) { ellipseFill(x + p * 12, y - 26, 5, 5, C(238,185,145)); lineThick(x + p * 12, y - 21, x + p * 12, y - 10, C(35,45,75), 3); }
            ellipseFill(x - 13, y + 5, 5, 5, C(35,35,45)); ellipseFill(x + 13, y + 5, 5, 5, C(35,35,45));
        }
    } else { roundedBox(xs[2] - 21, ys[2] - 22, xs[2] + 21, ys[2] + 4, C(140,140,140)); }
    textAt(740, 370, "ROLLER COASTER", WHITE, 1, C(65,150,80));
    if (closed) {
        int rx = 740 - 35, ry = 280, rw = 90, rh = 20;
        fillRect(rx, ry, rx + rw, ry + rh, C(20,20,30));
        textAt(rx + 15, ry + 5, "CLOSED", C(255,100,100), 1, C(20,20,30));
    }
}

void drawFountain() {
    setcolor(C(130,220,235)); setfillstyle(SOLID_FILL, C(55,151,190)); fillellipse(480, 380, 60, 20);
    setcolor(C(200,245,255)); ellipse(480, 380, 0, 360, 60, 20);
    fillRect(472, 340, 488, 381, C(205,205,215)); ellipseFill(480, 340, 12, 5, C(225,225,235));
    for (int i = 0; i < 7; i++) {
        int x = 455 + i * 8; int h = 20 + (int)(15 * (0.5 + 0.5 * sin(frameNo * 0.08 + i)));
        lineThick(480, 340, x, 340 - h, C(125,225,255), 2); ellipseFill(x, 340 - h, 3, 4, C(195,245,255));
    }
    textAt(450, 360, "MAGIC FOUNTAIN", WHITE, 1, C(65,150,80));
}

void drawFairyLights() {
    int posts[6] = {180, 360, 560, 750, 950, 1150};
    for (int i = 0; i < 5; i++) {
        lineThick(posts[i], 120, posts[i + 1], 120, C(65,70,75), 1);
        for (int j = 0; j < 7; j++) {
            int x = posts[i] + (posts[i + 1] - posts[i]) * j / 7; int y = 120 + 12 * (j % 2);
            int phase = (frameNo / 8 + j + i) % 3;
            int col = (timeOfDay == 0) ? C(255,225,120) : (phase == 0) ? C(255,180,80) : (phase == 1) ? C(255,100,80) : C(100,230,255);
            ellipseFill(x, y, (timeOfDay == 2 && lightsOn) ? 6 : 3, (timeOfDay == 2 && lightsOn) ? 6 : 3, col);
            if (timeOfDay == 2 && lightsOn && phase == 0) { setcolor(C(255,150,190)); circle(x, y, 10); }
        }
    }
}

void drawKidsPlayArea() {
    fillRect(740, 500, 1250, 680, C(250,220,145));
    setcolor(C(150,105,55)); rectangle(740, 500, 1250, 680);
    fillRect(750, 505, 1240, 520, C(75,155,85));
    textAt(930, 508, "KIDS PLAYGROUND", WHITE, 1, C(75,155,85));

    lineThick(780, 660, 810, 610, C(160,95,45), 5); lineThick(810, 610, 850, 660, C(235,65,80), 7);
    lineThick(1130, 610, 1100, 660, C(120,75,45), 4); lineThick(1130, 610, 1160, 660, C(120,75,45), 4);
    lineThick(1115, 615, 1145, 615, C(120,75,45), 4);

    for (int i = 0; i < MAX_KIDS; i++) {
        int x = kids[i].x; int y = kids[i].y; int phase = frameNo / 4 + kids[i].phase;
        if (kids[i].mode == 0) x += (int)(sin(frameNo * 0.03 + i) * 15);
        else if (kids[i].mode == 1) y -= (int)(fabs(sin(frameNo * 0.07 + i)) * 10);
        else x += (int)(cos(frameNo * 0.03 + i) * 15);

        if (x < 820) x = 820; if (x > 1180) x = 1180;
        if (y < 540) y = 540; if (y > 630) y = 630;

        ellipseFill(x, y + 5, 16, 25, C(255,250,220));
        if (season == 2) {
            drawChildWithRaincoat(x, y, kids[i].shirt, kids[i].pants, phase);
        } else {
            drawHuman(x, y, kids[i].shirt, kids[i].pants, phase, true, false);
        }

        if (i == 0) {
            int bx = x + 20 + (int)(sin(frameNo * 0.16) * 10); int by = y + 3 - (int)(fabs(cos(frameNo * 0.16)) * 15);
            ellipseFill(bx, by, 7, 7, C(245,55,55));
        }
    }
}

void drawWeather() {
    if (season == 1) {
        for (int i = 0; i < MAX_PARTICLES; i++) {
            snow[i].y += snow[i].vy; snow[i].x += snow[i].vx;
            if (snow[i].y > H) { snow[i].y = 0; snow[i].x = rand() % W; }
            if (snow[i].x < 0) snow[i].x = W; if (snow[i].x > W) snow[i].x = 0;
            ellipseFill(snow[i].x, snow[i].y, 2, 2, WHITE);
        }
    } else if (season == 2) {
        for (int i = 0; i < MAX_PARTICLES; i++) {
            rain[i].y += rain[i].vy; rain[i].x += rain[i].vx;
            if (rain[i].y > H) { rain[i].y = 0; rain[i].x = rand() % W; }
            if (rain[i].x < 0) rain[i].x = W;
            lineThick(rain[i].x, rain[i].y, rain[i].x - 4, rain[i].y + 10, C(155,195,240), 1);
        }
    }
}

const char *getZoneMessage() {
    if (playerX >= 230 && playerX <= 340 && playerY >= 190 && playerY <= 400) return "TICKET BOOTH - Buy your tickets!";
    if (playerX >= 50 && playerX <= 200 && playerY >= 200 && playerY <= 400) return "PARK ENTRANCE - Welcome to FunVerse!";
    if (playerX >= 400 && playerX <= 550 && playerY >= 230 && playerY <= 380) return "BUMPER CARS ZONE - Let us ride!";
    if (playerX >= 770 && playerX <= 890 && playerY >= 330 && playerY <= 450) return "HORSE RIDE ZONE - Ride the horses!";
    if (playerX >= 420 && playerX <= 540 && playerY >= 330 && playerY <= 450) return "MAGIC FOUNTAIN - Make a wish!";
    if (playerX >= 460 && playerX <= 660 && playerY >= 180 && playerY <= 450) return "FERRIS WHEEL ZONE - Enjoy the view!";
    if (playerX >= 670 && playerX <= 870 && playerY >= 230 && playerY <= 450) return "CAROUSEL ZONE - Ride the horses!";
    if (playerX >= 560 && playerX <= 960 && playerY >= 180 && playerY <= 450) return "ROLLER COASTER ZONE - Scream time!";
    if (playerX >= 740 && playerX <= 1250 && playerY >= 500 && playerY <= 680) return "KIDS PLAYGROUND";
    if (playerX >= 50 && playerX <= 190 && playerY >= 500 && playerY <= 610) return "TEA STALL - Take a break!";
    if (playerX >= 240 && playerX <= 410 && playerY >= 500 && playerY <= 610) return "HOT DOG STALL - Have a snack!";
    if (playerX >= 1020 && playerY >= 120 && playerY <= 370) return "RIVER BOATING - Enjoy the water!";
    if (playerX >= 1080 && playerX <= 1200 && playerY >= 350 && playerY <= 420) return "FISHING SPOT - Catch some fish!";
    if (playerY >= 380 && playerY <= 490) return "WALKING PATH - Explore the park!";
    return "FUNVERSE THEME PARK";
}

void drawHUD() {
    roundedBox(15, 12, 465, 82, C(24,43,69));
    textAt(30, 24, "FUNVERSE - THEME PARK", WHITE, 2, C(24,43,69));
    const char *tod = (timeOfDay == 0) ? "Day" : (timeOfDay == 1) ? "Evening" : "Night";
    const char *sea = (season == 0) ? "Summer" : (season == 1) ? "Winter" : "Rainy";
    char info[220]; sprintf(info, "Tickets: %d  Visitors: %d  Speed: %d  %s  %s", ticketsSold, visitorsEntered, speedValue, tod, sea);
    textAt(30, 54, info, C(220,235,255), 1, C(24,43,69));

    roundedBox(W / 2 - 255, 105, W / 2 + 255, 137, C(30,50,80));
    textAt(W / 2 - 235, 115, getZoneMessage(), C(255,240,150), 1, C(30,50,80));

    if (helpOpen) {
        roundedBox(850, 575, 1270, 790, C(24,43,69));
        textAt(875, 590, "CONTROLS", WHITE, 2, C(24,43,69));
        textAt(875, 620, "Arrow Keys: Move player", C(200,240,255), 1, C(24,43,69));
        textAt(875, 642, "SPACE: Pause / Resume", WHITE, 1, C(24,43,69));
        textAt(875, 664, "D: Day   E: Evening   N: Night", WHITE, 1, C(24,43,69));
        textAt(875, 686, "S: Change season   L: Lights", WHITE, 1, C(24,43,69));
        textAt(875, 708, "+ / -: Speed   T: Add ticket", WHITE, 1, C(24,43,69));
        textAt(875, 730, "R: Reset player   H: Help   Q: Quit", C(255,220,120), 1, C(24,43,69));
        textAt(875, 752, "Walk near a ride or stall for zone info.", C(160,255,180), 1, C(24,43,69));
    }
    if (paused) {
        roundedBox(535, 345, 745, 405, C(20,35,60));
        textAt(585, 375, "GAME PAUSED", C(255,230,100), 2, C(20,35,60));
        textAt(575, 405, "Press SPACE to continue", WHITE, 1, C(20,35,60));
    }
}

void drawWelcomeScreen() {
    fillRect(0, 0, W, H, C(17,30,65));
    for (int i = 0; i < 45; i++) {
        int x = (i * 127 + 40) % W; int y = (i * 53 + 25) % H;
        ellipseFill(x, y, 2, 2, C(255,240,180));
    }
    ellipseFill(640, 185, 82, 82, C(255,211,82));
    ellipseFill(640, 185, 65, 65, C(255,230,125));
    textAt(390, 300, "FUNVERSE", C(255,226,105), 6, C(17,30,65));
    textAt(330, 405, "A DAY OF RIDES, MAGIC AND ADVENTURE", WHITE, 2, C(17,30,65));

    roundedBox(500, 480, 780, 540, C(60,140,200));
    textAt(550, 495, "START GAME", WHITE, 2, C(60,140,200));
}

void updatePlayer(int dx, int dy) {
    playerX += dx; playerY += dy;
    if (playerX < 25) playerX = 25; if (playerX > W - 25) playerX = W - 25;
    if (playerY < 390) playerY = 390; if (playerY > 470) playerY = 470;
    if (dx < 0) playerDir = 1; else if (dx > 0) playerDir = 2;
    else if (dy < 0) playerDir = 3; else if (dy > 0) playerDir = 0;
}

void drawPark() {
    drawSkyAndGround();
    drawEntryGate();
    drawTicketBooth();
    drawTeaStall();
    drawHotDogStall();

    bool ridesClosed = (season == 2);

    drawBumperCars(420, 250, ridesClosed);
    drawFountain();
    drawFerrisWheel(560, 250, 80, ridesClosed);
    drawCarousel(760, 250, ridesClosed);
    drawRollerCoaster(ridesClosed);
    drawHorseRide(880, 300, ridesClosed);
    drawRiverBoating();
    drawFishingArea();

    drawMiniTrain(ridesClosed);

    drawQueueAndVisitors();
    drawFairyLights();
    drawKidsPlayArea();
    drawWeather();
    drawPlayer(playerX, playerY, frameNo / 5);
    drawHUD();
}

int main() {
    srand((unsigned int)time(0));

    initwindow(W, H, "FunVerse - Perfect Theme Park", 0, 0, true, true);
    setactivepage(0);
    setvisualpage(0);

    initPeople();
    initKids();
    initWeather();

    drawWelcomeScreen();

    while (true) {
        if (ismouseclick(WM_LBUTTONDOWN)) {
            int mx, my;
            getmouseclick(WM_LBUTTONDOWN, mx, my);
            if (mx >= 500 && mx <= 780 && my >= 480 && my <= 540) {
                break;
            }
        }
        if (kbhit()) {
            int key = getch();
            if (key == 13) break;
            if (key == 'q' || key == 'Q' || key == 27) { closegraph(); return 0; }
        }
        delay(20);
    }

    bool running = true;
    int lastTicketCycle = -1;

    while (running) {
        int dx = 0, dy = 0;

        if (kbhit()) {
            int key = getch();
            if (key == 0 || key == 224) {
                int arrow = getch();
                if (arrow == 72) dy = -6;
                else if (arrow == 80) dy = 6;
                else if (arrow == 75) dx = -6;
                else if (arrow == 77) dx = 6;
            } else {
                if (key == 'q' || key == 'Q' || key == 27) running = false;
                else if (key == ' ') paused = !paused;
                else if (key == 'd' || key == 'D') timeOfDay = 0;
                else if (key == 'e' || key == 'E') timeOfDay = 1;
                else if (key == 'n' || key == 'N') timeOfDay = 2;
                else if (key == 's' || key == 'S') season = (season + 1) % 3;
                else if (key == 'h' || key == 'H') helpOpen = !helpOpen;
                else if (key == 'l' || key == 'L') lightsOn = !lightsOn;
                else if (key == 't' || key == 'T') ticketsSold++;
                else if ((key == '+' || key == '=') && speedValue < 8) speedValue++;
                else if (key == '-' && speedValue > 1) speedValue--;
                else if (key == 'r' || key == 'R') { playerX = 640; playerY = 430; }
            }
        }

        if (dx != 0 || dy != 0) updatePlayer(dx, dy);

        if (!paused) {
            frameNo += speedValue;
            int cycle = frameNo / 300;
            if (cycle != lastTicketCycle) {
                ticketsSold++; visitorsEntered++; lastTicketCycle = cycle;
            }
        }

        setactivepage(pageNo);
        cleardevice();
        drawPark();
        setvisualpage(pageNo);
        pageNo = 1 - pageNo;

        delay(25);
    }

    closegraph();
    return 0;
}
