
#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include <time.h>

#define width 40
#define height 20
#define maxlen (width*height)

int sX[maxlen], sY[maxlen];
int l;
int fx,fy;
int dx,dy;
int score;
int gameover;

void resetcursor() {
    COORD pos={0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

void hidecursor() {
    CONSOLE_CURSOR_INFO info;
    info.dwSize=1;
    info.bVisible=FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
}

int onsnake(int x,int y) {
    for (int i=0; i<l; i++){
        if (sX[i]==x&&sY[i]==y){
            return 1;
        }
    }
    return 0;
}

void placefood() {
    do {
        fx=rand() % width;
        fy=rand() % height;
    } while (onsnake(fx, fy));
}

void init() {
    l=3;
    sX[0]=width / 2;    sY[0]=height / 2;   
    sX[1]=width / 2 - 1;  sY[1]=height / 2;
    sX[2]=width / 2 - 2;  sY[2]=height / 2;
    dx=1;
    dy=0;
    score=0;
    gameover=0;
    placefood();
}

void draw() {
    resetcursor();

    for (int i=0; i< width + 2; i++){
         putchar('#');
    }
    putchar('\n'); 

    for (int y=0; y<height; y++) {
        putchar('#');
        for (int x=0; x< width; x++) {
            if(x==sX[0] && y==sY[0]){
                putchar('O');             
            }    
            else if(x==fx && y==fy){
                putchar('*');            
            }     
            else if(onsnake(x, y)){
                putchar('o');       
            }          
            else{
                putchar(' ');
        }
    }
        putchar('#');
        putchar('\n');
    
    }       
    for (int i=0; i<width + 2; i++){ 
        putchar('#');}
    printf("\nScore: %d   (Arrows/WASD to move, X to quit)\n", score);
}

void input() {
    if (!_kbhit()){
         return;}

    int ch=_getch();
    int extended=0;

    if (ch==0 || ch==224) {
        ch = _getch();
        extended=1;
    }

    int newX=dx, newY=dy;

    if (extended) {
        switch (ch) {
            case 72: newX=0; newY=-1;
            break;  
            case 80: newX=0; newY=1;
            break;  
            case 75: newX=-1; newY=0;  
            break;  
            case 77: newX=1; newY=0;  
            break;  
        }
    } else {
        switch (ch) {
            case 'w': case 'W': newX=0; newY=-1; 
            break;
            case 's': case 'S': newX=0; newY=1;  
            break;
            case 'a': case 'A': newX=-1; newY=0;  
            break;
            case 'd': case 'D': newX=1; newY=0;  
            break;
            case 'x': case 'X': gameover=1; 
            return;
        }
    }

    if (newX != -dx || newY != -dy) {
        dx=newX;
        dy=newY;
    }
}

void update() {
    int tailx=sX[l-1];
    int taily=sY[l-1];

    for (int i=l-1; i>0; i--) {
        sX[i]=sX[i - 1];
        sY[i]=sY[i - 1];
    }

    sX[0] =sX[0]+dx;
    sY[0] =sY[0]+dy;

    if (sX[0]<0 || sX[0]>=width ||
        sY[0]<0 || sY[0]>=height) {
        gameover=1;
        return;
    }

    for (int i=1; i<l; i++) {
        if (sX[i]==sX[0] && sY[i]==sY[0]) {
            gameover=1;
            return;
        }
    }

    if (sX[0]==fx && sY[0]==fy) {
        sX[l]=tailx;
        sY[l]=taily;
        l++;
        score=score+10;
        placefood();
    }
}

int main() {
    srand((unsigned)time(NULL));
    system("cls");
    hidecursor();
    init();

    while (!gameover) {
        draw();
        input();
        update();
        int delay=150 - l * 3;
        if (delay<50){ 
            delay=50;
        }
        Sleep(delay);
    }

    system("cls");
    printf("\n  GAME OVER  Final score: %d\n\n", score);
    printf("  Press any key to exit.");
    _getch();
    return 0;
}