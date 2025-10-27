#include "Ui.h"

//SetCursor()->변동사항이 존재하는 곳으로 커서를 이동
void UI::SetCursor(int x,int y){
	COORD pos;
	pos.X=x;
	pos.Y=y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE),pos);
}

//HideCursor()->커서의 깜빡임을 숨겨줌줌
void UI:: HideCursor(){
	//커서 숨기기
	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE); // 콘솔 핸들 가져오기
	CONSOLE_CURSOR_INFO cursorInfo;

	GetConsoleCursorInfo(hOut, &cursorInfo); // 커서 정보 가져오기
	cursorInfo.bVisible = FALSE;             // 커서 숨기기 설정
	SetConsoleCursorInfo(hOut, &cursorInfo); // 다시 적용
}

//PrintMap()->플레이어에게 보여질 게임 화면 세팅
void UI:: PrintMap(map<int, map<int, char> > &frame,int height,int width,int player_count){

    //맵 기본 구성(벽 생성)
    system("cls");
    for(int i = 0; i < width; i++){
	    frame[0][i] = '-';
	    SetCursor(i,0);
		cout<<'-';
	}
	for(int i = 1; i < height-1; i++) {
		frame[i][0] = '|';
		SetCursor(0,i);
		cout<<'|';
		for(int j = 1; j < width-1; j++){
			frame[i][j] = ' ';
			SetCursor(j,i);
			cout<<' ';
		}
		frame[i][width-1] = '|';
		SetCursor(width-1,i);
		cout<<'|';
	}
	for(int i = 0; i < width; i++){
		frame[height-1][i] = '-';
		SetCursor(i,height-1);
		cout<<'-';
	}

	//플레이어 수(player_count)에 따른 조작 관련 UI 출력
	switch(player_count){
		case 1:{
			SetCursor(width+4,3);
			cout<<"Use WASD keys";
			SetCursor(width+9,4);
			cout<<"W";
			SetCursor(width+7,5);
			cout<<"A + D";
			SetCursor(width+9,6);
			cout<<"S";
			SetCursor(width+6,10);
			cout<<"Socre: 0";

		
		break;
		}
		case 2:{
			SetCursor(width+4,3);
			cout <<"Use WASD keys(P1)";
			SetCursor(width+25,3);
			cout<<"Use IJKL keys(P2)";
			SetCursor(width+9,4);
			cout << "W";
			SetCursor(width+30,4);
			cout << "I";
			SetCursor(width+7,5);
			cout << "A + D";
			SetCursor(width+28,5);
			cout << "J + L";
			SetCursor(width+9,6);
			cout << "S";
			SetCursor(width+30,6);
			cout << "K";
			SetCursor(width+6,10);
			cout << "Score(P1): 0";
			SetCursor(width+6,11);
			cout<<"Score(P2): 0";
		break;
		}
	}
	}

//StartScreen()->게임 시작 화면 출력
int UI:: StartScreen(){
	
	int k=0;
	system("cls");
	cout<<"Welcome To SnakeGame"<<endl;
	cout<<"Single Play->Press 1"<<endl;
	cout<<"Multi Play->Press 2"<<endl;

	while (_kbhit()) _getch();	//입력 전 버퍼 비워주기
	
	//옵션에 따른 입력 받기
	while(1){
	cin>>k;
	if(k==1 || k==2){
		break;
	}
	cout<<"Try again."<<endl;
	}

	return k;
}



//EndScrren_1()->싱글 플레이시 종료 화면 출력
int UI:: EndScreen_1(ScoreManage &sm){

	system("cls");
	cout<<"Game Over!"<<endl;
	cout<<"Final score"<<endl;
	cout<<"Player1 >>"<<sm.score[0]<<endl;
	int n=0;
	cout<<"\nEnter the number of rankings you want to view.(1~10)"<<endl;
	while (_kbhit()) _getch();	//입력 전 버퍼 비워주기
	
	//옵션에 따른 입력 받기
	while(1){
	cin>>n;
	if(n<=10 && n>=1){
		break;
	}
	cout<<"Try again."<<endl;
	}
	
	cout<<"\nTop "<<n<<" Previous SCores"<<endl;
	sm.PrintScore(n);	//이전 상위 n개 점수 출력
	sm.SaveScore();		//진행한 게임의 점수 저장

	int k=0;
	cout<<"Restart->Press 1"<<endl;
	cout<<"Exit->Press 2"<<endl;
	while (_kbhit()) _getch();	//입력 전 버퍼 비워주기

	//옵션에 따른 입력 받기
	while(1){
	cin>>k;
	if(k==1 || k==2){
		break;
	}
	cout<<"Try again."<<endl;
	}

	return k;
	}

//EndScrren_2()->멀티 플레이시 종료 화면 출력
int UI:: EndScreen_2(ScoreManage &sm,int winner){
	system("cls");
	cout<<"Game Over!"<<endl;
	cout<<"Final score"<<endl;

	//winner에 따른 승자 출력
	for(int i=0;i<2;i++){
		cout<<"Player"<<i+1<<" >>"<<sm.score[i]<<endl;
	}
	cout<<"\n\n";
	if(winner==1){
		cout<<"Player"<<winner<<" win!"<<endl;
	}	
	else if(winner==2){
		cout<<"Player"<<winner<<" win!"<<endl;
	}
	else if(winner==0){
		cout<<"Draw!"<<endl;
	}

	int n=0;
	cout<<"\nEnter the number of rankings you want to view.(1~10)"<<endl;
	while (_kbhit()) _getch();	//입력 전 버퍼 비워주기
	
	//옵션에 따른 입력 받기
	while(1){
	cin>>n;
	if(n<=10 && n>=1){
		break;
	}
	cout<<"Try again."<<endl;
	}

	cout<<"\nTop "<<n<<" Previous SCores"<<endl;
	sm.PrintScore(n);	//이전 상위 n개 점수 출력
	sm.SaveScore();		//진행한 게임의 점수 저장

	int k=0;
	cout<<"Restart->Press 1"<<endl;
	cout<<"Exit->Press 2"<<endl;
	while (_kbhit()) _getch();	//입력 전 버퍼 비워주기
	
	//옵션에 따른 입력 받기
	while(1){
	cin>>k;
	if(k==1 || k==2){
		break;
	}
	cout<<"Try again."<<endl;
	}

	return k;	
}

//SelectDifficulty()->난이도 선택 화면 출력
int UI:: SelectDifficulty(){
	system("cls");
	int k=0;
	cout<<"Slect Difficulty!"<<endl;
	cout<<"The higher the difficulty level, the faster the speed becomes."<<endl;
	cout<<"Easy->Press 1"<<endl;
	cout<<"Normal->Press 2"<<endl;
	cout<<"Hard->Press 3"<<endl;

	while (_kbhit()) _getch();	//입력 전 버퍼 비워주기
	
	//옵션에 따른 입력 받기
	while(1){
	cin>>k;
	if(k==1 || k==2 ||k==3){
		break;
	}
	cout<<"Try again."<<endl;
	}

	return k;
}
