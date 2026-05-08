#define _WINSOCK_DEPRECATED_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>

#include <WinSock2.h>

#pragma comment(lib, "ws2_32")

using namespace std;

int main()
{
	//winsock.dll 로딩 //소켓쓸 수 있게 로딩
	//winsock -> bsd socket 윈도우에서 구현체
	WSAData wsaData;

	int Result = WSAStartup(MAKEWORD(2, 2), &wsaData);//

	//예외처리 해준거 
	if (Result != 0)
	{
		cout << "WSAStartup Error" << WSAGetLastError() << endl;
		exit(-1);//이렇게 쓰면 안된다

	}
	//벽에 박을 소켓 생성 문지기역할
	SOCKET ServerSocket = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP); //마지막은 0으로 해도 된다

	if (ServerSocket == INVALID_SOCKET)
	{
		cout << "socket Error" << WSAGetLastError() << endl;
		exit(-1);
	}



	SOCKADDR_IN ServerSockAddr;//이렇게 대문자로 쓰면 struct 안써도 됨
	//초기화 하는거
	memset(&ServerSockAddr, 0, sizeof(ServerSockAddr)); //0으로 채워줘
	ServerSockAddr.sin_family = AF_INET;
	//ServerSockAddr.sin_addr.s_addr = inet_addr("127.0.0.1"); //자기자신 
	ServerSockAddr.sin_addr.s_addr = inet_addr("127.0.0.1");
	ServerSockAddr.sin_port = htons(1234);


	//Blocking
	Result = connect(ServerSocket, (SOCKADDR*)&ServerSockAddr, sizeof(ServerSockAddr));
	if (Result == SOCKET_ERROR)
	{
		cout << "bind  Error" << WSAGetLastError() << endl;
		exit(-1);
	}
	

//	//덧셈 실습 로직------------
//	//2자리 덧셈을 서버로 보내서 서버가 계산해서 답을 해줌
////패킷은 5자리로 고정
	char packet[6] = { 0, };
	int num1, num2;

	//숫자 입력 받기
	cout << "첫 번째 2자리 숫자 입력: ";
	cin >> num1;

	cout << "두 번째 2자리 숫자 입력: ";
	cin >> num2;

	//패킷 제작
	sprintf(packet, "%02d+%02d", num1, num2);

	//패킷 전송
	send(ServerSocket, packet, 5, 0);

	//결과 받기
	char resultBuffer[10] = { 0, };
	recv(ServerSocket, resultBuffer, sizeof(resultBuffer), 0);

	cout << "서버의 계산 결과: " << resultBuffer << endl;
//---------------------------
//1~4자리 숫자 사칙연산
//패킷은 9자리로 고정

	char packet[10] = { 0, };
	int num1, num2;
	char oper;

	cout << "첫 번째 1~4자리 숫자 입력: ";
	cin >> num1;

	cout << "+,-,*,/ 중 하나 입력: ";
	cin >> oper;

	cout << "두 번째 1~4자리 숫자 입력: ";
	cin >> num2;

	//패킷 제작
	sprintf(packet, "%04d%c%04d", num1, oper, num2);


	//패킷 전송
	send(ServerSocket, packet, 9, 0);

	//결과 받기
	char resultBuffer[30] = { 0, };
	recv(ServerSocket, resultBuffer, sizeof(resultBuffer), 0);

	cout << "서버의 계산 결과: " << resultBuffer << endl;





	//------------------------------------
	//char Buffer[1024];

	//// --- 파일 전송 로직 실습---

	//FILE* OutputFile = fopen("flower2.png", "wb"); //파일 쓰기

	//char Buffer[1] = { 0, };

	//size_t WriteSize = 0;
	//int Count = 0;



	//do
	//{
	//	cout << ++Count << endl;

	//	int RecvBytes = recv(ServerSocket, Buffer, sizeof(Buffer), 0);
	//	if (RecvBytes <= 0)
	//	{
	//		break;
	//    }
	//	WriteSize = fwrite(Buffer, sizeof(char), RecvBytes, OutputFile);


	//} while (WriteSize > 0);

	//fclose(OutputFile);
	

	//-----------------------------
	//int SentLength = send(ServerSocket, Buffer, sizeof(Buffer), 0);
	//if (SentLength == 0)//상대방이 전화 끊었을 때
	//{
	//	cout << "send disconnect" << WSAGetLastError() << endl;
	//	exit(-1);
	//}
	//else if (SentLength < 0)
	//{
	//	cout << "send Error" << WSAGetLastError() << endl;
	//	exit(-1);
	//}

	////blocking
	//int RecvLength = recv(ServerSocket, Buffer, sizeof(Buffer), 0);
	//if (RecvLength == 0)//상대방이 전화 끊었을 때
	//{
	//	cout << "recv disconnect " << WSAGetLastError() << endl;
	//	exit(-1);
	//}
	//else if (RecvLength < 0)
	//{
	//	cout << "recv Error" << WSAGetLastError() << endl;
	//	exit(-1);
	//}

	//cout << "server send data : " << Buffer << endl;



	closesocket(ServerSocket);
	WSACleanup();

	return 0;

}