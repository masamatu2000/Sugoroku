#define WIN32_LEAN_AND_MEAN
#include "DxLib.h"
#include <WinSock2.h>
#include <ws2tcpip.h>
#include <vector>
#include <ctime>
#include <string>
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

struct HAND
{
	 int hand;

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

	if (connect(Sock, (SOCKADDR*)&serverSockAddress, sizeof(serverSockAddress)) == SOCKET_ERROR)
	{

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

	JyankenState_ = rand() % 3;

	while (TRUE)
	{

		ClearDrawScreen();

		

		////マウス位置を取得して更新
		GetMousePoint(&myCircle.centerX, &myCircle.centerY);

		////サーバに送信する構造体をネットワークバイトオーダーで作成
		//CIRCLE sendData = myCircle;

		//sendData.centerX = htonl(sendData.centerX);
		//sendData.centerY = htonl(sendData.centerY);
		//sendData.radius = htonl(sendData.radius);
		//sendData.color = htonl(sendData.color);

		HAND sendData;
		sendData.hand = htonl(JyankenState_);

		int sendRet = send(Sock, (char*)&sendData, sizeof(sendData), 0);



		/*int sendRet = send(Sock, (char*)&sendData, sizeof(sendData), 0);
		CIRCLE recvData;
		int ret = recv(Sock, (char*)&recvData, sizeof(recvData), 0);

		if (ret == sizeof(recvData))
		{
			recvData.centerX = ntohl(recvData.centerX);
			recvData.centerY = ntohl(recvData.centerY);
			recvData.radius = ntohl(recvData.radius);
			recvData.color = ntohl(recvData.color);

			circles.push_back(recvData);
		}*/

		/*for (int i = 0;i < circles.size();i++)
		{
			DrawCircle(circles[i].centerX,
				circles[i].centerY,
				circles[i].radius,
				circles[i].color,
				TRUE);
		}*/

		//勝敗判定に関係するもの
		switch (JyankenState_)
		{
		case ROCK:
			break;
		case SCISSORS:
			break;
		case PAPER:
			break;
		}

		//円の描画
		DrawCircle(myCircle.centerX, myCircle.centerY, myCircle.radius, myCircle.color, TRUE);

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