#pragma once
#include <iostream>
#include <map>
#include "SnakeBody.h"
#include "Ui.h"

using namespace std;

//Player->플레이어의 뱀의 이동 등을 총괄할 클래스
class Player{
	private:
	int headxpos;	//뱀 머리 x좌표
	int headypos;	//뱀 머리 y좌표
	bool direction;	//축 이동 플래그
	bool whichward;	//축 기반 세부 방향 플래그
	char head_visual;	//머리 모양
	char body_visual;	//몸통 모양
	Snake snake;	//뱀 몸통을 관리하기 위한 인스턴스
	char up;	//윗 방향 조작키
	char down;	//아래 방향 조작키
	char right;	//우측 방향 조작키
	char left;	//좌측 방향 조작키
	

	public:
	//생성자->조작키 및 뱀의 모양 초기화
	Player(char up,char down,char right,char left,char head_visual,char body_visual);

	//PlacePlayer()->뱀 초기 세팅 담당(논리적 맵에 뱀 생성 및 이동 방향 플래그 초기화)
	void PlacePlayer(map<int, map<int, char> >&frame,int headxpos,int headypos);

	//ChangeDirection()->사용자 입력에 따른 이동 방향 플래그 변환
	void ChangeDirection(char input_key);
	
	//Remove()->뱀의 꼬리 부분 제거 및 논리/물리적 맵에 동기화
	void Remove(int &bodyxpos,int &bodyypos,map<int, map<int, char> > &frame,UI &ui);

	//MoveHead()->뱀의 실질적 이동 처리
	void MoveHead(map<int, map<int, char> > &frame,UI &ui);

	//AddBody()->뱀 몸통 추가
	void AddBody(map<int, map<int, char> > &frame,UI &ui);
	
	//CheckCollision()->충돌 감지(false->true)
	bool CheckCollision(map<int, map<int, char> >& frame,int next_x,int next_y);

	//GetHead(x/y)->머리 좌표에 대한 접근자
	int GetHeadx();
	int GetHeady();

	//Get(Direction/Whichward)->이동 방향 플래그에 대한 접근자
	int GetDirection();
	int GetWhichward();

	//SetHead()->머리 좌표에 대한 설정자
	void SetHead(int &headxpos,int &headypos);
};
