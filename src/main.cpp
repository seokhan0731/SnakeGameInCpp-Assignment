/*-----------------------------------------------------------------
                    
                        헤더 파일 및 초기 설정

-------------------------------------------------------------------*/
#include <iostream>
#include <conio.h> //kbhit(), getch()
#include <stdlib.h> //srand(), rand()
#include <map> //map
#include <time.h> //time()
#include <windows.h> //Sleep()
#include <cstdlib>  //abs()
//class
#include "SnakeBody.h"
#include "ScoreManage.h"
#include "Ui.h"
#include "Item.h"
#include "Player.h"
using namespace std;

/*-----------------------------------------------------------------
                    
                            전역 변수 선언부

-------------------------------------------------------------------*/
float speed;    //frame 갱신 속도를 위한 변수
bool game_over; //game_over 판별을 위한 플래그
char bomb_visual='X';   //뱀 몸통 모양
char fruit_visual='+';  //과일 모양
map<int, std::map<int, char>> frame;    //게임이 진행되는 논리적 공간
int start_option=0; //시작화면에서 사용자 입력을 반영하기 위한 변수(싱글 플레이, 멀티 플레이 여부)
int difficulty_option=0;    //난이도 선택 변수
int height=20;  //frame의 세로 길이
int width=50;   //frame의 가로 길이
int item_xpos;  //아이템(폭탄, 과일) 임의 장소 생성을 위한 x좌표
int item_ypos;  //아이템(폭탄, 과일) 임의 장소 생성을 위한 y좌표
int end_option; //종료화면에서 사용자 입력을 반영하기 위한 변수
int next_x1;    //충돌, 아이템 먹기 등의 이벤트를 판별하기 위한 뱀 머리 P1의 x좌표
int next_y1;    //충돌, 아이템 먹기 등의 이벤트를 판별하기 위한 뱀 머리 P1의 y좌표
int next_x2;    //충돌, 아이템 먹기 등의 이벤트를 판별하기 위한 뱀 머리 P2의 x좌표
int next_y2;    //충돌, 아이템 먹기 등의 이벤트를 판별하기 위한 뱀 머리 P2의 y좌표
bool p1_crash=false;    //멀티 플레이시 충돌 감지 반영을 위한 P1의 플래그
bool p2_crash=false;    //멀티 플레이시 충돌 감지 반영을 위한 P2의 플래그
int winner=-1;  //멀티 플레이시 게임 승자를 의미하는 변수
int standard_distance=20;   //아이템 임의 생성시, 뱀 머리와의 일정 거리 설정을 위한 변수
int headx_1;    //P1 머리 x좌표
int headx_2;    //P1 머리 y좌표
int heady_1;    //P2 머리 x좌표
int heady_2;    //P2 머리 y좌표
int tail_xpos;  //꼬리 x좌표
int tail_ypos;  //꼬리 y좌표
int direction;  //축 이동 방향 플래그
int whichward;  //세부 이동 방향 플래그

/*-----------------------------------------------------------------
                    
                            함수 선언부

-------------------------------------------------------------------*/
void ItemLocate(int &xpos,int &ypos,int distance,int startoption);   //과일과 폭탄이 플레이어와 일정 거리를 기준으로 임의 장소의 생성
void GetNextLocate(Player *player,int &x,int &y);   //충돌, 아이템 먹기 등의 이벤트를 판별하기 위해 뱀 머리의 이동좌표 구하기
void MultiInput(Player *player1,Player *player2);   //멀티 플레이시, 플레이어들의 이동을 입력받는 함수
void ClearMap(map<int, std::map<int, char>> &frame);    //게임 재시작시, 논리적인 공간 frame을 초기상태로 초기화해주는 함수

/*-----------------------------------------------------------------
                    
                            main()

-------------------------------------------------------------------*/
int main(){

while(1){
ClearMap(frame);    //게임 재시작하는 경우를 위한 frame 초기화

//변수 초기화
start_option=0;
difficulty_option=0;
game_over=false;

//시작 화면(싱글/멀티 플레이 여부 판별)
UI ui;
start_option=ui.StartScreen();
ScoreManage sm(start_option);

/*-----------------------------------------
난이도 선택 화면
easy->case 1
normal->case 2
hard -> case 3

각 난이도별로 프레임 갱신 속도를 speed로 조절
-------------------------------------------*/
difficulty_option=ui.SelectDifficulty();
switch(difficulty_option){
    case 1:
    speed=3.0;
    break;
    case 2:
    speed=5.0;
    break;
    case 3:
    speed=8.0;
    break;
}

/*-----------------------------------------
Player 객체 생성
start_option값에 따라 조작키, 머리/몸통 모양을 생성자로 지정
start_option=1 ->싱글 플레이
start_option=2 ->멀티 플레이
-------------------------------------------*/
Player *p1=NULL;
Player *p2=NULL;

p1=new Player('w','s','d','a','1','o');
if(start_option==2){
    p2=new Player('i','k','l','j','2','o');
}


/*-----------------------------------------
게임 맵 출력
1. HideCursor()를 통해 커서 숨기기
2. PrintMap()을 통해 플레이어 수에 해당하는 물리적인 맵을 생성 및 출력

물리적인 맵이란, 사용자에게 보여지는 맵을 의미한다.
즉, frame을 사용자에게 보여지게 하는 작업이라 생각하면 된다.
-------------------------------------------*/
ui.HideCursor();
ui.PrintMap(frame,height,width,start_option);

/*-----------------------------------------
게임 내 초기 위치 설정
1. 임의 생성한 P1 좌표 frame에 반영 및 커서로 동기화
2. 아이템(과일, 폭탄) 객체 생성 및 임의 생성 좌표 frame에 반영 및 커서로 동기화

싱글/멀티 플레이 여부와 상관 없이, P1은 필요하기 때문에, P1만 우선 초기 설정
-------------------------------------------*/
srand((unsigned)time(NULL));
int headxpos_1=(rand() % (width - 7)) + 4;
int headypos_1=(rand() % (height - 5)) + 2;
p1->PlacePlayer(frame,headxpos_1,headypos_1);
p1->SetHead(headxpos_1,headypos_1);

headx_1=p1->GetHeadx();
headx_2=p1->GetHeady();

ItemLocate(item_xpos,item_ypos,standard_distance,start_option);
Fruit fruit(item_xpos,item_ypos,fruit_visual);
fruit.PlaceOnMap(frame,ui);


ItemLocate(item_xpos,item_ypos,standard_distance,start_option);
Bomb bomb(item_xpos,item_ypos,bomb_visual,speed);
bomb.PlaceOnMap(frame,ui);

/*-----------------------------------------------------------------
                    
                            싱글 플레이

-------------------------------------------------------------------*/
if(start_option==1){

    //사용자 입력 처리
    while(!game_over){
        if(_kbhit()){
            char input=_getch();
            p1->ChangeDirection(input);
        }

        //이벤트(충돌, 아이템 먹기)발생 처리
        GetNextLocate(p1,next_x1,next_y1);
        //충돌 발생 처리
        if(p1->CheckCollision(frame,next_x1,next_y1)){
            game_over=true;
        }
        //과일 획득 처리
        if(frame[next_y1][next_x1]==fruit_visual){
            p1->AddBody(frame,ui);
            headx_1=p1->GetHeadx();
            heady_1=p1->GetHeady();
            sm.AddScore(0);
            ui.SetCursor(width+13,10);
            cout<<sm.score[0];
            ItemLocate(item_xpos,item_ypos,standard_distance,start_option);
            fruit.SetPosition(item_xpos,item_ypos);
            fruit.PlaceOnMap(frame,ui);
        }
        //이벤트 발생 X->단순 이동 처리
        else{
            p1->MoveHead(frame,ui);
            headx_1=p1->GetHeadx();
            heady_1=p1->GetHeady();
            p1->Remove(tail_xpos,tail_ypos,frame,ui);
        }        
        //폭탄 임의 위치 재생성
        ItemLocate(item_xpos,item_ypos,standard_distance,start_option);
        bomb.Regenerate(item_xpos,item_ypos,frame,ui);
        //프레임 갱신
        Sleep(1000/speed);
    }


Sleep(100); //EndScreen이 끝까지 출력안되는 경우를 방지하기 위한 일정 시간 대기

/*-----------------------------------------
게임 종료 화면
사용자 1 입력->게임 초기화면부터 재시작
사용자 2 입력->프로그램 종료
-------------------------------------------*/
end_option=ui.EndScreen_1(sm);
if(end_option==1){
    continue;
}
else if(end_option==2){
    break;
}
}

/*-----------------------------------------------------------------
                    
                           멀티 플레이

-------------------------------------------------------------------*/
if(start_option==2){
/*-----------------------------------------
2P 초기 설정
임의 생성한 P2 좌표 frame에 반영 및 커서로 동기화
-------------------------------------------*/    
    while(1){
        headx_2=(rand() % (width - 8)) + 4;
        heady_2=(rand() % (height - 5)) + 2;
        if(frame[heady_2][headx_2]!='1'&&frame[heady_2][headx_2]!='o'){
            break;
        }
    }
    p2->PlacePlayer(frame,headx_2,heady_2);
    p2->SetHead(headx_2,heady_2);
    headx_2=p2->GetHeadx();
    heady_2=p2->GetHeady();

    while(!game_over){
    //멀티 입력 처리
    MultiInput(p1,p2);
    GetNextLocate(p1,next_x1,next_y1);
    GetNextLocate(p2,next_x2,next_y2);

/*-----------------------------------------
충돌 처리
1. 충돌 처리(벽/폭탄/몸통)
2. 누가 먼저 충돌했는지에 따른 승자 설정
winner=0->무승부(서로가 같은 타이밍에 충돌한 경우)
winner=1->P1 승리
winner=2->P2 승리
-------------------------------------------*/    
    p1_crash=p1->CheckCollision(frame,next_x1,next_y1);
    p2_crash=p2->CheckCollision(frame,next_x2,next_y2);

    if(!p1_crash&&p2_crash){
        game_over=true;
        winner=1;
    }
    else if(p1_crash&&!p2_crash){
        game_over=true;
        winner=2;
    }
    else if(p1_crash&&p2_crash){
        game_over=true;
        winner=0;
    }

    //충돌이 없을 때의 과일 획득 처리
    if(!game_over){

    //P1 과일 획득 처리
    if(frame[next_y1][next_x1]==fruit_visual){
        p1->AddBody(frame,ui);
        headx_1=p1->GetHeadx();
        heady_1=p1->GetHeady();
        sm.AddScore(0);
        ui.SetCursor(width+17,10);
        cout<<sm.score[0];
        ItemLocate(item_xpos,item_ypos,standard_distance,start_option);
        fruit.SetPosition(item_xpos,item_ypos);
        fruit.PlaceOnMap(frame,ui);
    }
    //이벤트 발생 X->P1 단순 이동 처리
    else{
        p1->MoveHead(frame,ui);
        headx_1=p1->GetHeadx();
        heady_1=p1->GetHeady();
        p1->Remove(tail_xpos,tail_ypos,frame,ui);
    }

    //P2 과일 획득 처리
    if(frame[next_y2][next_x2]==fruit_visual){
        p2->AddBody(frame,ui);
        headx_2=p2->GetHeadx();
        heady_2=p2->GetHeady();
        sm.AddScore(1);
        ui.SetCursor(width+17,11);
        cout<<sm.score[1];
        ItemLocate(item_xpos,item_ypos,standard_distance,start_option);
        fruit.SetPosition(item_xpos,item_ypos);
        fruit.PlaceOnMap(frame,ui);
    }
    //이벤트 발생 X->P2 단순 이동 처리
    else{
        p2->MoveHead(frame,ui);
        headx_2=p2->GetHeadx();
        heady_2=p2->GetHeady();
        p2->Remove(tail_xpos,tail_ypos,frame,ui);
    }

    //폭탄 임의 위치 재생성
    ItemLocate(item_xpos,item_ypos,standard_distance,start_option);
    bomb.Regenerate(item_xpos,item_ypos,frame,ui);

    //프레임 갱신
    Sleep(1000/speed);
}
    }

Sleep(100);	//EndScreen이 끝까지 출력안되는 경우를 방지하기 위한 일정 시간 대기

/*-----------------------------------------
게임 종료 화면
사용자 1 입력->게임 초기화면부터 재시작
사용자 2 입력->프로그램 종료
-------------------------------------------*/
end_option=ui.EndScreen_2(sm,winner);
if(end_option==1){
    continue;
}
else if(end_option==2){
    break;
}

}
}
return 0;
}


/*-----------------------------------------------------------------
                    
                            함수 정의부

-------------------------------------------------------------------*/
/*-----------------------------------------
ClearMap()
게임 재시작시, 논리적인 맵 frame을 원상태로 초기화
-------------------------------------------*/
void ClearMap(map<int, std::map<int, char>> &frame){
for(int i=0;i<height;i++){
    for(int k=0;k<width;k++){
        frame[i][k]=' ';
    }
}
}

/*-----------------------------------------
ItemLocate()
과일과 폭탄이 플레이어와 일정 거리를 기준으로 임의 장소의 생성
1. 아이템이 들어갈 임의 좌표 생성
2. 플레이어와 거리 계산
3. 2.의 거리가 기준 만족시, 좌표값 확정 설정

폭탄의 임의 생성 위치가, 뱀의 머리와 일치하는 경우를 방지하기위한 거리 계산 도입
-------------------------------------------*/
void ItemLocate(int &xpos,int &ypos,int std_distance,int start_option){
    while(1){
        //아이템 좌표 임의 생성
        xpos=(rand()%(width-2))+1;
        ypos=(rand()%(height-2))+1;
        if(frame[ypos][xpos]!=' '){
            continue;
        }

        //플레이어와의 거리 계산(맨해튼 거리)
        int distance_1=abs(xpos-headx_1)+abs(ypos-heady_1);
        if(distance_1<=std_distance){
            continue;
        }
        
        if(start_option==2){
            int distance_2=abs(xpos-headx_2)+abs(ypos-heady_2);
            if(distance_2<=std_distance){
                continue;
            }
        }

        break;
    }
}

/*-----------------------------------------
GetNextLocate()
direction, whichward 플래그에 따른 뱀 머리의 이동 좌표를 구해준다.

충돌, 아이템 먹기 등의 이벤트를 판별하기 위해 뱀 머리의 이동 좌표를 따로 구해줘야한다.
-------------------------------------------*/
void GetNextLocate(Player *player,int &x,int &y){    
x=player->GetHeadx();
y=player->GetHeady();
direction=player->GetDirection();
whichward=player->GetWhichward();

if (direction == 0 && whichward == 0)
	x++;
else if (direction == 0 && whichward == 1)
	x--;
else if (direction == 1 && whichward == 0)
	y--;
else if (direction == 1 && whichward == 1)
	y++;
}

/*-----------------------------------------
MultiInput()
멀티 플레이시, P1/P2의 입력 처리

싱글 플레이의 경우 _getch()를 이용해도 무방
멀티 플리이의 경우 _getch() 사용 후, 동시 입력 발생하면 한쪽의 입력이 무시되는 경우 발생
->GetAsyncKeyState() 이용
-------------------------------------------*/
void MultiInput(Player *player1,Player *player2){
if (GetAsyncKeyState('W') & 0x8001){
    player1->ChangeDirection('w');
}
if (GetAsyncKeyState('S') & 0x8001){
    player1->ChangeDirection('s');
}
if (GetAsyncKeyState('A') & 0x8001){
    player1->ChangeDirection('a');
}
if (GetAsyncKeyState('D') & 0x8001){
    player1->ChangeDirection('d');
}

if (GetAsyncKeyState('I') & 0x8001){
    player2->ChangeDirection('i');
}
if (GetAsyncKeyState('K') & 0x8001){
    player2->ChangeDirection('k');
}
if (GetAsyncKeyState('J') & 0x8001){
    player2->ChangeDirection('j');
}
if (GetAsyncKeyState('L') & 0x8001){
    player2->ChangeDirection('l');
}
}

