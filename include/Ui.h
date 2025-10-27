#pragma once
#include <windows.h>
#include <map>
#include <iostream>
#include <conio.h>
#include "ScoreManage.h"
using namespace std;

//UI->시작/난이도/종료/초기 게임 화면의 세팅을 총괄할 클래스
class UI{
	public:
	//SetCursor()->변동사항이 존재하는 곳으로 커서를 이동
	void SetCursor(int x,int y);

	//HideCursor()->커서의 깜빡임을 숨겨줌줌
	void HideCursor();

	//PrintMap()->플레이어에게 보여질 게임 화면 세팅
	void PrintMap(map<int, map<int, char> > &frame,int height,int width,int player_count);

	//StartScreen()->게임 시작 화면 출력
	int StartScreen();


	//EndScrren_1()->싱글 플레이시 종료 화면 출력
	int EndScreen_1(ScoreManage &sm);

	//EndScrren_2()->멀티 플레이시 종료 화면 출력
	int EndScreen_2(ScoreManage &sm,int winner);

    //SelectDifficulty()->난이도 선택 화면 출력
	int SelectDifficulty();

};
