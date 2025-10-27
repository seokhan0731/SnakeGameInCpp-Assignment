#pragma once
#include <iostream>	//cout
using namespace std;



//Node->연결리스트를 통한 뱀몸통 관리를 위한 클래스
class Node {
	friend class Snake;	//Snake에서 Node 접근 가능

	private:
		int xpos, ypos;	//데이터 필드
		Node *nextNode;	//링크 필드
};

//Snake->뱀 몸통을 관리해줄 클래스
class Snake {
	private:
		Node *front, *rear;	//멤버 변수(큐의 전/후면 담당)

	public:
		//생성자(front, rear 동적할당 후, NULL로 초기화)
		Snake();
		//항목 추가관련(rear)
		void enqueue(int x, int y);

		//삭제할 데이터가 존재하는 경우(front!=NULL), 데이터 삭제
		void dequeue(int& x, int& y);

		//접근자 함수
		void getFront(int& x, int& y);

		//front에 데이터가 존재하는지 확인
		bool isEmpty();
};
