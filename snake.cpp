#include <iostream>
#include "clui.h"
#include <time.h>
#include <cstring>
using namespace std;

#define width2  70
#define height  30
#define swidth 20
#define sheight 10
#define max  10 
#define width 30

bool gameover;
int dir;
int x1 , y1 , x2 , y2 ;
int aplx , aply ;
int bomx , bomy ;
int speed , index=0;
int tailx1[max] , taily1[max] , tailx2[max] , taily2[max] , ntail1=4 , ntail2=4;
int jahat1 , jahat2;


struct info{
    char player[max];
    int score=0;
};

struct gamer{
    info gamer1;
    info gamer2;
}gamers[max];


void setup(){
    ntail1=3 , ntail2=3;
    jahat1=0 , jahat2=0;
    gameover=false;
    x1=width/2 , y1=height/2;
    x2=x1+width+9 , y2=height/2;
    aplx=rand()%width2 , aply=rand()%height;
    bomx=rand()%width2 , bomy=rand()%height;
     tailx1[0] = x1;
     taily1[0] = y1-1;
     tailx1[1] = x1;
     taily1[1] = y1 -1 ;  
     tailx1[2] = x1 ;
     taily1[2] = y1 -2;
     tailx2[0] = x2 ;
     taily2[0] = y2 -1;
     tailx2[1] = x2;
     taily2[1] = y2 -2;
     tailx2[2] = x2 ;
     taily2[2] = y2-2;
}



void hint(){
    change_color(11);
    cout<<"HINTS!"<<endl;
    cout<<"A --> Apple"<<endl;
    cout<<"B --> Bomb"<<endl;
    cout<<"If you hit Bombs or walls you will loose."<<endl;
    cout<<"every apple you eat , your score increase by ten."<<endl;
}



void game_screen(){
    reset_color();
    for(int i=0 ; i<width2; i++)
       cout<<"*";
    cout<<endl;

    for(int i=0 ; i<height ; i++){
     for(int j=0 ; j<width2 ; j++){
         if(j==0 || j==width2-1)
             cout<<"*";
         if((i==y1 && j==x1) || (i==y2 && j==x2))
             cout<<"O";
         else if ((i==aply && j==aplx))
             cout<<"A";
         else if((i==bomy && j==bomx))
             cout<<"B";
         else {
            bool print=false;
            for(int k=0 ; k<ntail1 ; k++)
              if(tailx1[k]==j && taily1[k]==i){
                 cout<<"o";
                 print=true;}
            for(int z=0 ; z<ntail2 ; z++)
              if(tailx2[z]==j && taily2[z]==i){
                 cout<<"o";
                 print=true;}
            
            if(!print)
              cout<<" ";    
         }
          
     }
     cout<<endl;
    }

    for(int i=0 ; i<width2 ; i++){
         cout<<"*";}
    cout<<endl;
    cout<<"score "<<gamers[index].gamer1.player<<" : "<<gamers[index].gamer1.score<<endl;
    cursor_to_pos(33 ,61);
    cout<<"score "<<gamers[index].gamer2.player<<" : "<<gamers[index].gamer2.score<<endl;
    hint();
}



void input(){


    int jahat;

    if(is_keyboard_hit())
    {
        jahat = getch();
        if(jahat == 224 || jahat==0)
           jahat2 = getch();
        else
            jahat1 = jahat;
    }

    switch (jahat1)
    {
        case 'w':
           y1--;
            break;
        case 's':
            y1++;
            break;
        case 'd':
            x1++;
            break;
        case 'a':
            x1--;
            break;
        default :
            break;
    }
    switch (jahat2){
     case 72 :
         y2--; break;
     case 80 :
          y2++; break;
     case 75 :
         x2--; break;
     case 77 :
          x2++; break;
    default :
         break;
    }
    
    for(int i=ntail1-1 ; i>0 ;i--){
         tailx1[i] = tailx1[i - 1];
         taily1[i] = taily1[i - 1];
     }
     tailx1[0] = x1;
     taily1[0] = y1 - 1;
     tailx1[1] = x1;
     taily1[1] = y1 - 2;  
     tailx1[2] = x1 ;
     taily1[2] = y1 -3 ;
     
     for(int i=ntail2-1 ; i>0 ;i--){
     tailx2[i] = tailx2[i - 1];
     taily2[i] = taily2[i - 1];
     }
     tailx2[0] = x2  ;
     taily2[0] = y2 -1;
     tailx2[1] = x2;
     taily2[1] = y2 -2;
     tailx2[2] = x2 ;
     taily2[2] = y2 -3;

    if(x1==0 || x1==width2-1 || y1==0 || y1==height || x2==width2-1 || x2==0 || y2==0 || y2==height){
         gameover=true;
         cout<<"game Over!"<<endl;
         cout<<"You Hit the WALL";
          delay(1000);
    }
    if((x1==bomx && y1==bomy) || (x2==bomx && y2==bomy)){
         gameover=true;
         cout<<"game Over!"<<endl;
         cout<<"You Hit the BOMB";
          delay(1000);
    }
    for(int i=0 ; i<ntail1 ; i++){
         if((tailx1[i] == x1 && taily1[i]==y1)|| (tailx1[i] == x2 && taily1[i]==y2)){
             gameover=true;
             cout<<"game Over!"<<endl;
             cout<<"You Hit the TAIL";
              delay(1000);
         }
    }
    for(int i=0 ; i<ntail2 ; i++){
         if((tailx2[i] == x2 && taily2[i]==y2) || (tailx2[i]==x1 && taily2[i]==y1)){
             gameover=true;
             cursor_to_pos(40 , 1);
             cout<<"game Over!"<<endl;
             cout<<"You Hit the tail";
              delay(1000);
         }
    }
    
    if(x1==aplx && y1==aply){
        gamers[index].gamer1.score+=10;
        ntail1++;
        aplx=rand()%width , aply==rand()%height;
    }

    if(x2==aplx && y2==aply){
        gamers[index].gamer2.score+=10;
        ntail2++;
        aplx=rand()%width2, aply==rand()%height;  
}
}

char show_menu()
{
    clear_screen();
    change_color(11);
    cursor_to_pos(1,79);
    cout<<"~ MENU ~"<<endl<<endl;
    cursor_to_pos(3,77);
    cout<<"1:start game"<<endl<<endl;
    cursor_to_pos(5,77);
    cout<<"2:score's table"<<endl<<endl;
    cursor_to_pos(7,77);
    cout<<"3:change player"<<endl<<endl;
    cursor_to_pos(9,77);
    cout<<"4:quit"<<endl;
    char choice = getch();
    return choice;
}

void swap(info& A , info& B){
    char temp[max];
   strcpy(temp , A.player);
   strcpy(A.player , B.player);
   strcpy(B.player , temp);
   int sum = A.score;
   A.score = B.score;
   B.score = sum;
}


void sort(gamer& A){
    if(A.gamer1.score<A.gamer2.score){
         swap(A.gamer1 , A.gamer2);
    }
}


void score_table(){
     change_color(11);
     clear_screen();
     cursor_to_pos(1 , 40);
     cout<<"SCORE  TABLE"<<endl<<endl;
     for(int j=3 , i=0 ; i<index ; i++ , j=j+2){
        sort(gamers[i]);
        cout<<i+1<<" : ";
        cursor_to_pos(j , 5);
        cout<<gamers[i].gamer1.player;
        cursor_to_pos(j , 10);
        cout<<gamers[i].gamer1.score<<endl;
        cursor_to_pos(j+1, 5);
        cout<<gamers[i].gamer2.player;
        cursor_to_pos(j+1 , 10);
        cout<<gamers[i].gamer2.score<<endl;
     }

}


gamer players(){
    gamer gamers;
    cout<<"Player 1"<<endl;
    cout<<"please enter your name"<<endl;
    cursor_to_pos(5 , 0);
    cout<<"Player 2"<<endl;
    cout<<"please enter your name"<<endl;
    cursor_to_pos(3 , 0);
    cin.getline(gamers.gamer1.player , max);
    cursor_to_pos(7 , 0);
    cin.getline(gamers.gamer2.player, max);
    return gamers;
}

void speeds(){
    cout<<"choose speeed"<<endl;
    cout<<"1=Slow    2=Meduim   3=Fast"<<endl;
    int m;
    cin>>m;
    switch(m){
        case 1 : speed = 200; break;
        case 2 : speed = 100 ; break;
        case 3 : speed = 10 ; break;
    }
}

void copy_player(){
     if(index!=0){
         strcpy(gamers[index].gamer1.player , gamers[index-1].gamer1.player);
         strcpy(gamers[index].gamer2.player , gamers[index-1].gamer2.player);
         gamers[index].gamer1.score=0 , gamers[index].gamer2.score=0;
        }
}


int main(){
    init_clui();
    gamers[0]=players();
    clear_screen();
    char choice = show_menu();
    while(!gameover){
     switch(choice){
         case '1' :
              setup();
              speeds();
              copy_player();
              while(!gameover){
                 clear_screen();
                 game_screen();
                 input();
                 delay(speed);
                 }
                if(gameover){
                     index++;
                     clear_screen();
                     score_table();
                     delay(1000);
                     setup();
                     choice=show_menu();
                }
                break;

        case '2' : 
         clear_screen();
         score_table();
         delay(1000);
         setup();
         choice=show_menu();
         break;

        case '3' :
         clear_screen();
         setup();
         gamers[index]=players();
         speeds();
         while(!gameover){
                 clear_screen();
                 game_screen();
                 input();
                 delay(speed);
                 }
         if(gameover){
                 index++;
                 setup();
                  clear_screen();
                  score_table();
                  choice=show_menu();}
        break;

        case '4' : 
         clear_screen();
         setup();
         quit();  
         break;

        default : 
         cout<<"please choose from menu"<<endl;
         choice=show_menu();
         break;
     }
    }
    return 0;
} 