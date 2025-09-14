#pragma once

#include<memory.h>

#define _DEF_BUFFER         (4096)
#define _DEF_CONTENT_SIZE	(1024)
#define _MAX_PATH           (260)
#define _MAX_SIZE           (40)
//自定义协议   先写协议头 再写协议结构
//登录 注册 获取好友信息 添加好友 聊天 发文件 下线请求
#define _DEF_PROTOCOL_BASE	(10000)
#define _DEF_PROTOCOL_COUNT (100)

//注册
#define _DEF_PACK_REGISTER_RQ	(_DEF_PROTOCOL_BASE + 0 )
#define _DEF_PACK_REGISTER_RS	(_DEF_PROTOCOL_BASE + 1 )
//登录
#define _DEF_PACK_LOGIN_RQ	(_DEF_PROTOCOL_BASE + 2 )
#define _DEF_PACK_LOGIN_RS	(_DEF_PROTOCOL_BASE + 3 )


//返回的结果
//注册请求的结果
#define tel_is_exist		(0) //用户存在
#define register_success	(1) //注册成功
#define name_is_exist       (2) //昵称存在（注册时带昵称）
//登录请求的结果
#define user_not_exist		(0)
#define password_error		(1)
#define login_success		(2)
//添加好友
#define no_this_user        (0)
#define user_refuse         (1)
#define user_offline        (2)
#define add_success         (3)


typedef int PackType;

//协议结构
//注册
typedef struct STRU_REGISTER_RQ
{
	STRU_REGISTER_RQ():type(_DEF_PACK_REGISTER_RQ)
	{
		memset( tel  , 0, sizeof(tel));
		memset( name  , 0, sizeof(name));
		memset( password , 0, sizeof(password) );
	}
	//需要手机号码 , 密码, 昵称
	PackType type;
	char tel[_MAX_SIZE];
	char name[_MAX_SIZE];
	char password[_MAX_SIZE];

}STRU_REGISTER_RQ;

//注册请求的结果
typedef struct STRU_REGISTER_RS
{
	//回复结果
    STRU_REGISTER_RS(): type(_DEF_PACK_REGISTER_RS)
      , result(register_success)
	{
	}
	PackType type;
    int result;

}STRU_REGISTER_RS;

//登录
typedef struct STRU_LOGIN_RQ
{
	//登录需要: 手机号 密码 
	STRU_LOGIN_RQ():type(_DEF_PACK_LOGIN_RQ)
	{
		memset( tel , 0, sizeof(tel) );
		memset( password , 0, sizeof(password) );
	}
	PackType type;
	char tel[_MAX_SIZE];
	char password[_MAX_SIZE];
    //char name[_MAX_SIZE];

}STRU_LOGIN_RQ;

//回复
typedef struct STRU_LOGIN_RS
{
	// 需要 结果 , 用户的id
	STRU_LOGIN_RS(): type(_DEF_PACK_LOGIN_RS) , result(login_success),userid(0)
	{
        memset(name,0,sizeof(name));
	}
	PackType type;
	int result;
	int userid;
    char name[_MAX_SIZE];

}STRU_LOGIN_RS;

//----游戏相关---------------------------------------------------------------------------------------
#define DEF_PACK_JOIN_ZONE      (_DEF_PROTOCOL_BASE + 4 )
#define DEF_PACK_LEAVE_ZONE     (_DEF_PROTOCOL_BASE + 5 )
enum ENUM_PLAY_ZONE{ Five_In_Line = 0x10, E_L_S, D_D_Z};
//加入专区
struct STRU_JOIN_ZONE//解决这是什么包,谁加入哪个专区
{
    STRU_JOIN_ZONE():type(DEF_PACK_JOIN_ZONE),userid(0),zoneid(0)
    {

    }
    PackType type;
    int userid;
    int zoneid;
};
//退出专区
struct STRU_LEAVE_ZONE//解决这是什么包,谁退出专区
{
    STRU_LEAVE_ZONE():type(DEF_PACK_LEAVE_ZONE),userid(0)
    {

    }
    PackType type;
    int userid;
};

//专区房间信息
#define DEF_ZONE_ROOM_INFO        (_DEF_PROTOCOL_BASE + 10 )
#define DEF_ZONE_ROOM_COUNT        121
#define DEF_ZONE_INFO_RQ        (_DEF_PROTOCOL_BASE + 11 )
//专区信息请求
struct STRU_ZONE_INFO_RQ//解决这是什么包,请求人数
{
    STRU_ZONE_INFO_RQ():type(DEF_ZONE_INFO_RQ),zoneid(0)
    {

    }
    PackType type;
    int zoneid;     //专区id
};

struct STRU_ZONE_ROOM_INFO//解决这是什么包,专区房间人数
{
    STRU_ZONE_ROOM_INFO():type(DEF_ZONE_ROOM_INFO),zoneid(0)
    {
        memset(roomInfo , 0 ,sizeof(roomInfo));
    }
    PackType type;
    int zoneid;     //专区id
    int roomInfo[DEF_ZONE_ROOM_COUNT];
};


//房间避免0（未初始化 或 房间号0）所以不使用0 1-120 121个元素
//加入房间
#define DEF_JOIN_ROOM_RQ        (_DEF_PROTOCOL_BASE + 6 )
struct STRU_JOIN_ROOM_RQ//解决这是什么包,谁加入哪个房间
{
    STRU_JOIN_ROOM_RQ():type(DEF_JOIN_ROOM_RQ),userid(0),roomid(0)
    {

    }
    PackType type;
    int userid;
    int roomid;
};//发给服务器,服务器会同步房间成员信息

//加入房间回复
#define DEF_JOIN_ROOM_RS        (_DEF_PROTOCOL_BASE + 7 )
enum ENUM_ROOM_STATUS{_host,_player,_watcher };//房主 玩家 观战者
struct STRU_JOIN_ROOM_RS//解决这是什么包,谁加入哪个房间是否成功 自己什么身份
{
    STRU_JOIN_ROOM_RS():type(DEF_JOIN_ROOM_RS),userid(0),roomid(0),status(_host),result(1)
    {

    }
    PackType type;
    int userid;
    int roomid;
    int status;
    int result; // 0 -- fail 1 -- success
};



#define DEF_ROOM_MEMBER     (_DEF_PROTOCOL_BASE + 8 )
//房间成员
struct STRU_ROOM_MEMBER//解决这是什么包,谁,哪个房间,叫什么名字
{
    STRU_ROOM_MEMBER():type(DEF_ROOM_MEMBER),userid(0),status(_player)
    {
        memset(name , 0 ,sizeof(name));
    }
    PackType type;
    int userid;
    int status;//房间内身份
    char name[_MAX_SIZE];
};

#define DEF_LEAVE_ROOM_RQ   (_DEF_PROTOCOL_BASE + 9 )
//退出房间
struct STRU_LEAVE_ROOM_RQ//解决这是什么包,谁,退出了房间
{
    STRU_LEAVE_ROOM_RQ():type(DEF_LEAVE_ROOM_RQ),userid(0),status(_player),roomid(0)
    {

    }
    PackType type;
    int userid;
    int status;
    int roomid;
};// -- 会被转发,如果自己不是房主,房主退出,自己也跟着退出

//--------------------------------------------------------------------------------------------------

//----------五子棋游戏相关----
//共用一个结构体 可以共用一个函数
#define DEF_FIL_ROOM_READY      (_DEF_PROTOCOL_BASE + 12)
#define DEF_FIL_GAME_START      (_DEF_PROTOCOL_BASE + 13)
#define DEF_FIL_AI_BEGIN        (_DEF_PROTOCOL_BASE + 14)
#define DEF_FIL_AI_END          (_DEF_PROTOCOL_BASE + 15)
#define DEF_FIL_DISCARD_THIS    (_DEF_PROTOCOL_BASE + 16)
#define DEF_FIL_SURREND         (_DEF_PROTOCOL_BASE + 17)
#define DEF_FIL_WIN             (_DEF_PROTOCOL_BASE + 19)


#define DEF_FIL_PIECEDOWN       (_DEF_PROTOCOL_BASE + 18)
//游戏准备
//准备 开始 胜利 托管 弃权 投降 落子（谁什么位置 什么颜色棋子）
struct STRU_FIL_RQ
{
    STRU_FIL_RQ(PackType _type):type(_type),userid(0),zoneid(0),roomid(0)
    {

    }
    PackType type;//准备 开始 胜利 托管 弃权 投降 复用
    int userid;
    int zoneid;
    int roomid;
};//通过什么专区 什么房间 找到响应得人

//另一种方式，利用客户端知道 准备个数以及开始信息

////当所有人都准备好需要开始 都准备才能开始 --- 根据客户端判断 服务器包发给你
//struct STRU_FIL_RS
//{
//    STRU_FIL_RS(PackType_type):type(_type),userid(0),zoneid(0),roomid(0)
//    {

//    }
//    PackType type;//准备 开始 胜利 托管 弃权 投降 复用
//    int userid;
//    int zoneid;
//    int roomid;
//};

//落子 什么专区什么房间 谁 在哪落子 什么颜色
struct STRU_FIL_PIECEDOWN
{
    STRU_FIL_PIECEDOWN():type(DEF_FIL_PIECEDOWN),userid(0),zoneid(0),roomid(0)
      ,color(0),x(-1),y(-1)
    {

    }
    PackType type;//准备 开始 胜利 托管 弃权 投降 复用
    int userid;
    int zoneid;
    int roomid;
    int color;
    int x;
    int y;
};
