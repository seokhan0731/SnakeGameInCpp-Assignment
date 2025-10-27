#include "Player.h"

//생성자->조작키 및 뱀의 모양 초기화
Player::Player(char up,char down,char right,char left,char head_visual,char body_visual){
	//조작키 초기화
	this->up=up;
	this->down=down;
	this->right=right;
	this->left=left;
	//뱀 모양 초기화
	this->head_visual=head_visual;
	this->body_visual=body_visual;
}

//PlacePlayer()->뱀 초기 세팅 담당(논리적 맵에 뱀 생성 및 이동 방향 플래그 초기화)
void Player:: PlacePlayer(map<int, map<int, char> >&frame,int headxpos,int headypos){
	//논리적 맵에 뱀 머리/몸통 생성
	frame[headypos][headxpos] = head_visual;
	snake.enqueue(headxpos-2, headypos);
	frame[headypos][headxpos-2] = body_visual;
	snake.enqueue(headxpos-1, headypos);
	frame[headypos][headxpos-1] = body_visual;
	//이동 방향 플래그 초기화
	direction = 0;
	whichward = 0;
}

//ChangeDirection()->사용자 입력에 따른 이동 방향 플래그 변환
void Player:: ChangeDirection(char input_key){
	if ((input_key == up || input_key == down) && direction == 0) {
		if (input_key ==up)
			whichward = 0;	//direction==1 && whichward==0 상
		else
			whichward = 1;	//direction==1 && whichward==1 하

		direction = 1;	//세로축 이동 중으로 플래그 전환
	}
	//direction==1 -> 세로축 이동 중
	else if ((input_key==left || input_key==right) && direction == 1) {
		if (input_key==left)
			whichward = 1;	//direction==0 && whichward==1 좌
		else
			whichward = 0;	//direction==0 && whichward==0 우

		direction = 0;	//가로축 이동 중으로 플래그 전환
    }

}
	
//Remove()->뱀의 꼬리 부분 제거 및 논리/물리적 맵에 동기화
void Player:: Remove(int &bodyxpos,int &bodyypos,map<int, map<int, char> > &frame,UI &ui){
		//뱀 꼬리 부분 제거
		snake.dequeue(bodyxpos,bodyypos);
		//맵(논리/물리) 동기화
		if (bodyxpos >= 0 && bodyypos >= 0 && frame.count(bodyypos) && frame[bodyypos].count(bodyxpos)){
		frame[bodyypos][bodyxpos]=' ';
		ui.SetCursor(bodyxpos,bodyypos);
		cout<<' ';
	}
}

//MoveHead()->뱀의 실질적 이동 처리
void Player:: MoveHead(map<int, map<int, char> > &frame,UI &ui){
	//기존 머리 좌표 몸통으로 교체
	snake.enqueue(headxpos, headypos);
	frame[headypos][headxpos] = body_visual;
	ui.SetCursor(headxpos,headypos);
	cout<<body_visual;
	
	//머리좌표 수정
	if (direction == 0 && whichward == 0)
		headxpos++;
	else if (direction == 0 && whichward == 1)
		headxpos--;
	else if (direction == 1 && whichward == 0)
		headypos--;
	else if (direction == 1 && whichward == 1)
		headypos++;
	
	//수정된 머리 좌표에 머리 출력
	frame[headypos][headxpos]=head_visual;
	ui.SetCursor(headxpos,headypos);
	cout<<head_visual;
}

//AddBody()->뱀 몸통 추가
void Player::AddBody(map<int, map<int, char> > &frame,UI &ui){
	MoveHead(frame,ui);
}
	
//CheckCollision()->충돌 감지(false->true)
bool Player:: CheckCollision(map<int, map<int, char> >& frame,int next_x,int next_y){
	if (frame[next_y][next_x] == '-' || frame[next_y][next_x] == '|' 
		|| frame[next_y][next_x] == body_visual || frame[next_y][next_x]=='X'){
			return true;
		}
		return false;
}

//GetHead(x/y)->머리 좌표에 대한 접근자
int Player::GetHeadx(){
	return headxpos;
}
int Player::GetHeady(){
	return headypos;
}
//Get(Direction/Whichward)->이동 방향 플래그에 대한 접근자
int Player::GetDirection(){
	return direction;
}
int Player::GetWhichward(){
	return whichward;
}

//SetHead()->머리 좌표에 대한 설정자
void Player::SetHead(int &headxpos,int &headypos){
	this->headxpos=headxpos;
	this->headypos=headypos;
}
