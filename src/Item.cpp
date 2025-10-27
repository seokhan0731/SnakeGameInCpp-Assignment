#include "Item.h"

//생성자->초기 아이템의 좌표,모양 초기화
Item::Item(int xpos,int ypos,char visual){
	this->xpos=xpos;
	this->ypos=ypos;
	this->visual=visual;
}


//SetPosition()->아이템 재생성시, 기존 좌표값을 갱신
void Item::SetPosition(int new_xpos,int new_ypos){
	xpos=new_xpos;
	ypos=new_ypos;
}


//생성자->부모 클래스의 생성자를 그대로 사용
Fruit::Fruit(int xpos,int ypos,char visual): Item(xpos,ypos,visual){}

//PlaceOnMap()->논리적 맵 frame의 좌표 대입 후, 물리적 맵에 커서를 통한 동기화
void Fruit:: PlaceOnMap(map<int, map<int, char> > &frame,UI &ui){
	frame[ypos][xpos]=visual;
	ui.SetCursor(xpos,ypos);
	cout<<" ";
	ui.SetCursor(xpos,ypos);
	cout<<visual;
}

//생성자->기본 좌표와 모양은 그대로 사용+폭탄 재생성을 위한 chrono 라이브러리 속 변수 초기화
Bomb::Bomb(int xpos,int ypos,char visual,int interval_time):
	Item(xpos,ypos,visual){
		last_time=steady_clock::now();
		interval_standard=seconds(interval_time);
	}

//PlaceOnMap()->논리적 맵 frame의 좌표 대입 후, 물리적 맵에 커서를 통한 동기화
void Bomb:: PlaceOnMap(map<int, map<int, char> > &frame,UI &ui){
	frame[ypos][xpos]=visual;
	ui.SetCursor(xpos,ypos);
	cout<<" ";
	ui.SetCursor(xpos,ypos);
	cout<<visual;
}

//Regenerate()->시간의 경과를 일정 시간의 기준값(interval_standard)와 비교하여, 폭탄 좌표 임의 수정
void Bomb:: Regenerate(int new_xpos,int new_ypos,map<int, map<int, char> > &frame,UI &ui){
	steady_clock::time_point curr_time=steady_clock::now();	//시간을 측정하기 위한 변수2
		
	//시간 측정 후, 조건 만족->기존 폭탄 좌표 초기화 및 새로운 좌표에 폭탄 생성
	if(curr_time-last_time>=interval_standard){
		frame[ypos][xpos]=' ';
		ui.SetCursor(xpos,ypos);
		cout<<" ";
		SetPosition(new_xpos,new_ypos);
		PlaceOnMap(frame,ui);
		last_time=curr_time;
	}
}

