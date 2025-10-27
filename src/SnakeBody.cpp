#include "SnakeBody.h"

//생성자(front, rear 동적할당 후, NULL로 초기화)
Snake::Snake() {
	front = new Node();
	rear = new Node();
	front = NULL;
	rear = NULL;
}

//항목 추가관련(rear)
void Snake:: enqueue(int x, int y) {
	//새로운 노드 필드 채우기
	Node* newNode = new Node();
	newNode->xpos = x;
	newNode->ypos = y;
	newNode->nextNode = NULL;

	//공백리스트일때, rear,front 조정
	if (rear == NULL) {
		rear = newNode;
		front = newNode;
	}
	//공백리스트가 아닐때, rear 조정
	else {
		rear->nextNode = newNode;
		rear = newNode;
	}
}

//삭제할 데이터가 존재하는 경우(front!=NULL), 데이터 삭제
void Snake:: dequeue(int& x, int& y) {
	if (!(this->isEmpty())) {
		x = front->xpos;
		y = front->ypos;

		Node *temp = front;
		front = front->nextNode;

		delete temp;

		//방금 삭제한 데이터가, 마지막 데이터인 경우
		if(this->isEmpty())
			rear = NULL;
	}
	//삭제할 데이터가 애초에 존재하지 않은 경우(front==NULL)
	else cout << "Queue is Empty.\n";
}

//접근자 함수
void Snake:: getFront(int& x, int& y) {
	//front!=NULL일 때, x, y좌표 꺼내주기
	if (!(this->isEmpty())) {
		x = front->xpos;
		y = front->ypos;
	}
	//front==NULL
	else cout << "Queue is empty.\n";
}

//front에 데이터가 존재하는지 확인
bool Snake::isEmpty() {
	return (front == NULL);
}
