#define WIN32_LEAN_AND_MEAN
#include "DxLib.h"
#include <WinSock2.h>
#include <ws2tcpip.h>
#include <vector>
#include <ctime>
#include <string>
#include <iostream>
#pragma comment( lib, "ws2_32.lib" )
using namespace std;

struct CIRCLE
{
	int centerX;
	int centerY;
	int radius;
	int color;
};

enum JYANKEN//じゃんけんの結果によってマスを進む長さを変えるもの
{
	ROCK,
	SCISSORS,
	PAPER,
	JYANKEN_MAX
};

enum MATCH_RESULT
{
	WIN,
	LOSE,
	DRAW,
	MATCH_RESULT_MAX
};

namespace
{
	int JyankenState_ = -1;
	bool IsSend = false;
	bool IsRecv = false;
	char tmp = -1;
	int prevInput = 0;

	struct Size
	{
		int sizeW = 0;
		int sizeH = 0;
	};
}


const int WINDOW_WIDTH = 960; //3つに分けて考えるとしたら…　幅は300で20空けで行きたい
const int WINDOW_HEIGHT = 640;

const char* SERVER_IPADDRESS = "192.168.43.105";//相手側や自分のサーバのポイントが入るんじゃないかな
const unsigned short SERVER_PORT = 58888;

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	// WinSock2.2初期化
	WSADATA	wsaData;
	if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
	{

		return 1;
	}


	// TCPリスンソケットの作成
	SOCKET Sock = socket(AF_INET, SOCK_STREAM, 0);
	if (Sock == INVALID_SOCKET)
	{

		return 1;
	}

	//ノンブロッキング設定
	unsigned long cmdarg = 0x01;
	ioctlsocket(Sock, FIONBIO, &cmdarg);

	//サーバアドレス設定
	SOCKADDR_IN serverSockAddress;
	memset(&serverSockAddress, 0, sizeof(serverSockAddress));
	serverSockAddress.sin_family = AF_INET;
	serverSockAddress.sin_port = htons(SERVER_PORT);
	inet_pton(AF_INET, SERVER_IPADDRESS, &serverSockAddress.sin_addr.s_addr);

	//サーバへの接続
	if (connect(Sock, (SOCKADDR*)&serverSockAddress, sizeof(serverSockAddress)) == SOCKET_ERROR)
	{
		int error = WSAGetLastError();
		cout << "Connect Error:" << error << endl;
	}

	SetWindowText("じゃんけん");
	SetGraphMode(WINDOW_WIDTH, WINDOW_HEIGHT, 32);
	ChangeWindowMode(TRUE);

	if (DxLib_Init() == -1)
	{
		return 0;
	}

	SetBackgroundColor(0, 0, 0);
	SetDrawScreen(DX_SCREEN_BACK);

	CIRCLE myCircle = { 0,0,15,GetColor(0,255,255) };
	srand((unsigned)time(NULL));

	vector<JYANKEN> playerHands;

	int RockModel = LoadGraph("Assets\\Guu_Circle.png");
	int ScissorsModel = LoadGraph("Assets\\Tyoki_Circle.png");
	int PaperModel = LoadGraph("Assets\\Paa_Circle.png");

	Size RockSize;
	Size ScissorSize;
	Size PaperSize;

	GetGraphSize(RockModel, &RockSize.sizeW, &RockSize.sizeH);
	GetGraphSize(ScissorsModel, &ScissorSize.sizeW, &ScissorSize.sizeH);
	GetGraphSize(PaperModel, &PaperSize.sizeW, &PaperSize.sizeH);

	/*JyankenState_ = rand() % 3;*/

	while (TRUE)
	{
		ClearDrawScreen();
		////マウス位置を取得して更新
		GetMousePoint(&myCircle.centerX, &myCircle.centerY);

		int currentInput = GetMouseInput();

		//じゃんけんの出した手を送る
		char Send = rand() % 3;

		int triggerInput = currentInput & ~prevInput;

		if (triggerInput & MOUSE_INPUT_LEFT)
		{
			//押されている
			//送信処理
			if (!IsSend)
			{
				int SendRet = send(Sock, (char*)&Send, sizeof(Send), 0);

				if (SendRet > 0)
				{

					IsSend = true;
					tmp = Send;
				}
			}

		}
		else
		{
			cout << "Send Failure" << endl;
		}
		prevInput = currentInput;

		if (IsSend)
		{
			if (tmp == 0)
			{
				DrawString(400, 50, "グー", GetColor(255, 255, 255), TRUE);

			}
			else if (tmp == 1)
			{
				DrawString(400, 50, "チョキ", GetColor(255, 255, 255), TRUE);
			}
			else if (tmp == 2)
			{
				DrawString(400, 50, "パー", GetColor(255, 255, 255), TRUE);
			}
			else
			{
				DrawString(400, 50, "それ以外を出しました", GetColor(255, 255, 255), TRUE);
			}
		}

		//受信処理
		char Recv[256];
		if (!IsRecv)
		{
			int RecvRet = recv(Sock, (char*)&Recv, sizeof(Recv), 0);

			if (RecvRet > 0)
			{
				IsRecv = false;
				IsSend = false;
			}
		}
		else
		{
			cout << "Recv Failure" << endl;
		}



		//最終的には画像で
		DrawExtendGraph(250, 300, 250 + RockSize.sizeW / 2, 250 + RockSize.sizeH / 2, RockModel, TRUE);
		DrawExtendGraph(500, 300, 500 + ScissorSize.sizeW / 2, 500 + ScissorSize.sizeH / 2, ScissorsModel, TRUE);
		DrawExtendGraph(750, 300, 750 + PaperSize.sizeW / 2, 750 + PaperSize.sizeH / 2, PaperModel, TRUE);

		//仮文字配置
		SetFontSize(24);
		DrawString(400, 100, "じゃんけん…", GetColor(255, 255, 255), TRUE);
		DrawString(200, 300, "グー", GetColor(255, 255, 255), TRUE);
		DrawString(450, 300, "チョキ", GetColor(255, 255, 255), TRUE);
		DrawString(700, 300, "パー", GetColor(255, 255, 255), TRUE);


		//勝敗判定に関係するもの
		switch (JyankenState_)
		{
		case ROCK:
			//3マス進む処理を返す
			break;
		case SCISSORS:
			//6マス進む処理を返す
			break;
		case PAPER:
			//6マス進む処理を返す
			break;
		}

		//円の描画
		//DrawCircle(myCircle.centerX, myCircle.centerY, myCircle.radius, myCircle.color, TRUE);

		ScreenFlip();
		Sleep(16);

		if (ProcessMessage() == -1 || CheckHitKey(KEY_INPUT_ESCAPE))
		{
			break;
		}
	}
	DxLib_End();
	closesocket(Sock);
	WSACleanup();


	return 0;
}