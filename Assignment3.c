//Assignment 3 .
//Objective — Develop Your Own Game.
//Its a typing game.
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <conio.h>
#include <time.h>
#include <string.h>

#define LEFT 2
#define TOP 2
#define RIGHT 62
#define BOTTOM 24

char* words[] = {
    "ani","gla","cpp","code","dell","sir","cat","dog","ball","code",
    "fast","jump","tiger","lion","water","speed","java","sharp",
    "snake","storm","fire","rain","sky","earth","galaxy","flash",
    "power","hard","mode","neon","laser","brick","drive","boost","logic","cpp"
};
int totalWords=30;

void gotoXY(int x,int y){
    COORD p={x,y};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE),p);
}

void setColor(int c){
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),c);
}

void drawBorder(){
    static int col=0;
    int colors[]={12,14,13,11};
    setColor(colors[col]);
    col=(col+1)%4;
    for(int i=LEFT;i<=RIGHT;i++){ gotoXY(i,TOP); printf("¦"); gotoXY(i,BOTTOM); printf("¦"); }
    for(int i=TOP;i<=BOTTOM;i++){ gotoXY(LEFT,i); printf("¦"); gotoXY(RIGHT,i); printf("¦"); }
    setColor(15);
}

void showHeader(int score,int lvl){
    gotoXY(2,1); setColor(11); printf("LEVEL: %d",lvl); setColor(15);
    gotoXY(20,1); printf("SCORE: %d",score);
}

void showTitleScreen(){
    system("cls");
    setColor(14);
    gotoXY(20,8); printf("=== TYPING GAME ===");
    gotoXY(16,10); printf("Press any key to start...");
    setColor(15);
    getch();
}

int main(){
    srand(time(0));
    showTitleScreen();

    system("cls");
    int score=0,lvl=1,speed=120;
    char curWord[32],typed[32]="";
    int wordX=(LEFT+RIGHT)/2,wordY=TOP+3;
    strcpy(curWord,words[rand()%totalWords]);

    while(1){
        system("cls");
        showHeader(score,lvl);
        drawBorder();

        setColor(14);
        gotoXY(wordX - strlen(curWord)/2, wordY);
        printf("%s",curWord);
        setColor(15);

        gotoXY(4,BOTTOM+2);
        printf("Type: %-20s",typed);

        if(kbhit()){
            char ch=getch();
            if(ch==8 && strlen(typed)>0) typed[strlen(typed)-1]='\0';
            else if(ch>=32 && ch<=126){
                int l=strlen(typed);
                typed[l]=ch;
                typed[l+1]='\0';
            }
        }

        if(strcmp(typed,curWord)==0){
            score+=10;
            if(score%50==0) lvl++;
            int idx;
            do{ idx=rand()%totalWords; }while(strcmp(words[idx],curWord)==0);
            strcpy(curWord,words[idx]);
            wordY=TOP+3;
            wordX=(LEFT+RIGHT)/2;
            typed[0]='\0';
        }

        wordY++;
        if(wordY>=BOTTOM){
            system("cls");
            printf("\n\nGAME OVER!\nScore: %d\nLevel: %d\n\n",score,lvl);
            break;
        }

        int frameSpeed=speed-(lvl*10);
        if(frameSpeed<60) frameSpeed=60;
        Sleep(frameSpeed);
    }

    return 0;
}