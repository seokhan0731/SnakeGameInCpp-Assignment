#pragma once
#include <vector>   //vector<int>
#include <iostream> //cout
#include <fstream>  //fin,fout
#include <algorithm>    //sort

using namespace std;

//ScoreManage->플레이어의 점수 전체를 총괄할 클래스
class ScoreManage{
	public:
	int *score; //플레이어의 점수를 담을 배열
	int player_count;	//플레이어의 수
	string score_file;	//파일 입출력의 대상이 되는 파일 이름

	public:	
	//생성자->플레이어 수의 따른 동적 배열 생성 및 초기화
	ScoreManage(int player_count);

	//소멸자->동적 배열 메모리 반환
	~ScoreManage();

	//AddScore()->과일 획득시, 점수 증가
	void AddScore(int player_idx);

	//SaveScore()->파일 입출력을 통한 현재 게임의 점수 저장 및 기존 점수와의 정렬(상위 10개 점수)
	void SaveScore();

	//PrintScore()->기존의 기록된 상위 10개 점수 출력
	void PrintScore(int n);
};
