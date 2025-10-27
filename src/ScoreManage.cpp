#include "ScoreManage.h"

//생성자->플레이어 수의 따른 동적 배열 생성 및 초기화
ScoreManage::ScoreManage(int player_count){
    score=new int [player_count];
	for(int i=0;i<player_count;i++){
		score[i]=0;
	}
	this->player_count=player_count;
	score_file="score.txt";
}

//소멸자->동적 배열 메모리 반환
ScoreManage::~ScoreManage(){
	delete []score;
}

//AddScore()->과일 획득시, 점수 증가
void ScoreManage:: AddScore(int player_idx){
	score[player_idx]++;
}

//SaveScore()->파일 입출력을 통한 현재 게임의 점수 저장 및 기존 점수와의 정렬(상위 10개 점수)
void ScoreManage:: SaveScore(){

	//파일 열기(읽기 모드)
	ifstream fin(score_file);
	if(!fin.is_open()){
		cout<<"파일 열기 실패(읽기)";
		return;
	}

	vector<int> all_scores;	//모든 점수 정렬 및 저장을 위한 vector클래스
	int score_in_file;	//기존 파일에 존재하던 점수

	//기존 점수 all_scores에 불러오기
	while(fin>>score_in_file){
		all_scores.push_back(score_in_file);
	}
	fin.close();


	//진행한 게임 점수 저장하기
	for(int i=0;i<player_count;i++){
		all_scores.push_back(score[i]);
	}

	//진행한 게임 점수+이전 점수들 내림차순 정렬
	sort(all_scores.begin(),all_scores.end(),greater<int>());

	//파일 열기(쓰기 모드)
	ofstream fout(score_file);
	if(!fout.is_open()){
		cout<<"파일 열기 실패(쓰기)";
		return;
	}

	//상위 10개 점수 저장(if 10개 안되면 기존의 존재하는 개수만큼 저장)		
	for(int i=0;i<10 && i<all_scores.size();i++){
		fout<<all_scores[i]<<"\n";
	}
	fout.close();
}

//PrintScore()->기존의 기록된 상위 10개 점수 출력
void ScoreManage:: PrintScore(int n){

	//파일 열기(읽기 모드)
	ifstream fin(score_file);
	if(!fin.is_open()){
		cout<<"파일 열기 실패(읽기)"<<endl;
		return;
	}

	vector<int> all_scores;	//모든 점수를 불러오기 위한 vector클래스
	int score_in_file;	//기존 파일에 존재하던 점수

	//기존 점수 all_scores에 불러오기
	while(fin>>score_in_file){
		all_scores.push_back(score_in_file);
	}
	fin.close();

	//파일에 아무 내용도 없을 때때
	if(all_scores.empty()){
		cout<<"None"<<endl;
		return;
	}

	//점수 출력
	for(int i=0;i<n && i<all_scores.size();i++){
		cout<<i+1<<". "<<all_scores[i]<<endl;
	}
	cout<<endl;
}

