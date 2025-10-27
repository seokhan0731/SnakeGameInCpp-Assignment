#pragma once
#include <chrono>
#include <iostream>
#include <map>
#include "Ui.h"
using namespace std::chrono;
using namespace std;


//Item->아이템(폭탄/과일)의 관리를 총괄할 부모 클래스
class Item{
protected:
int xpos;	//아이템의 x좌표
int ypos;	//아이템의 y좌표
char visual;	//아이템의 모양

public:
//생성자->초기 아이템의 좌표,모양 초기화
Item(int xpos,int ypos,char visual);

//virtual PlaceOnMap()->순수 가상함수로 자식클래스에서 정의
virtual void PlaceOnMap(map<int, map<int, char> > &frame,UI &ui)=0;

//SetPosition()->아이템 재생성시, 기존 좌표값을 갱신
void SetPosition(int new_xpos,int new_ypos);
};

//Fruit->과일의 관리를 총괄할 Item의 자식 클래스
class Fruit: public Item{
	public:
	//생성자->부모 클래스의 생성자를 그대로 사용
	Fruit(int xpos,int ypos,char visual);

	//PlaceOnMap()->논리적 맵 frame의 좌표 대입 후, 물리적 맵에 커서를 통한 동기화
	void PlaceOnMap(map<int, map<int, char> > &frame,UI &ui) override;
};

//Bomb->폭탄의 관리를 총괄할 Item의 자식 클래스
class Bomb: public Item{
	private:
	steady_clock:: time_point last_time;	//시간을 측정하기 위한 변수1
	seconds interval_standard;	//일정시간에 기준을 담당할 변수

	public:
	//생성자->기본 좌표와 모양은 그대로 사용+폭탄 재생성을 위한 chrono 라이브러리 속 변수 초기화
	Bomb(int xpos,int ypos,char visual,int interval_time);

	//PlaceOnMap()->논리적 맵 frame의 좌표 대입 후, 물리적 맵에 커서를 통한 동기화
	void PlaceOnMap(map<int, map<int, char> > &frame,UI &ui) override;

	//Regenerate()->시간의 경과를 일정 시간의 기준값(interval_standard)와 비교하여, 폭탄 좌표 임의 수정
	void Regenerate(int new_xpos,int new_ypos,map<int, map<int, char> > &frame,UI &ui);
};
