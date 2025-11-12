#include<stdio.h>
#include<string.h>
#include<winsock2.h>
#include<iostream>
#pragma comment(lib,"ws2_32.lib")

using namespace std;

class Serviver
{
public:
	Serviver();
	~Serviver();

private:

};

int main() {
	//windows系统需要在网络使用功能上开启网络权限
	WSADATA wsaData;
	WSAStartup(MAKEWORD(2, 2), &wsaData);
	//服务端的创建流程
	//1、创建socket套字节
	/*
	socket{
		int af;			//协议地址族 IPV4/IPV6 AF_INET/AF_INET6
		int type;		//类型 流式协议 帧式协议 SOCKET_STREAM/SOCKET_DGRAM
		int protocol;	//保护协议 0
	}
	*/
	SOCKET listen_socket = socket(AF_INET, SOCK_STREAM, 0);
	if (listen_socket==INVALID_SOCKET)
	{
		cerr << "create listen_socket is failed!" << GetLastError()<<endl;
		return -1;
	}
	//2、给socket绑定端口号
	/*
	struct sockaddr_in {
		ADDRESS_FAMILY sin_family;		//协议地址族 IPV4/IPV6 AF_INET/AF_INET6
		USHORT sin_port;				//端口号
		IN_ADDR sin_addr;				//IP地址
		CHAR sin_zero[8];				//保留字节
	}
	*/
	struct sockaddr_in local = { 0 };
	local.sin_family = AF_INET;					//协议地址族 IPV4/IPV6 AF_INET/AF_INET6
	local.sin_port = htons(8888);				//端口号 有一个大小端的问题（中间设备使用的是一个大端序（路由器））
	local.sin_addr.S_un.S_addr = htonl(INADDR_ANY); //IP地址
	/*bind(
		SOCKET s,
		const struct sockaddr FAR * name,
		int namelen
    );*/
	if (-1== bind(listen_socket, (struct sockaddr*)&local, sizeof(local)))
	{
		cerr << "bind socket is failed!" << GetLastError() << endl;
		return -1;
	}
	//3、为socket开启监听属性
	/*int listen(
		SOCKET s,
		int backlog
	);*/ 
	if (-1 == listen(listen_socket, 5)) {
		cerr << "listen socket is failed!" << GetLastError() << endl;
		return -1;
	}//最大连接数5

	//4、等待客户端
	//返还客户端的socket才是可以跟客户端通讯的socket
	//阻塞函数，等待客户端连接，客户端连接进来就接受连接
	/*SOCKET accept(
		SOCKET s,				//监听的socket
		struct sockaddr * addr, //客户端的IP地址和端口号
		int * addrlen			//地址长度（结构大小）
	);*/
	while(true){
		SOCKET client_socket = accept(listen_socket, NULL, NULL);
		if (client_socket == INVALID_SOCKET)
		{
			continue;
		}
		//5、开始通讯
		char buffer[1024] = { 0 };
		/*recv(
			SOCKET s,		//客户端的socket
			char FAR * buf, //接收缓冲区(接受的数据存在哪里)
			int len,		//缓冲区大小（接收的长度）
			int flags		//标志位 0
		);*/
		recv(client_socket, buffer, sizeof(buffer), 0);

		cout << buffer << endl;
		//6、关闭连接
		closesocket(client_socket);
	}
	
	return 0;
}