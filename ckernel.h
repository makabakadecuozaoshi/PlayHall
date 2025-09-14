#ifndef CKERNEL_H
#define CKERNEL_H
/*
打包：windeployqt D:\KLProject\GoBangPRJ\PlayHall\PHall\build-PlayHall-Desktop_Qt_5_12_11_MinGW_32_bit-Release\release\PlayHall.exe
*/
#include <QObject>

#include"INetMediator.h"
#include"packdef.h"
#include"maindialog.h"
#include"logindialog.h"
#include"fiveinlinezone.h"
#include"roomdialog.h"
#include<QTimer>

//成员函数指针类型
#include"vector"
class CKernel;
typedef void (CKernel::*PFUN)( unsigned int lSendIP , char* buf , int nlen );
//单例
class CKernel : public QObject
{
    Q_OBJECT
public:
    static CKernel* GetInstance()
    {
        static CKernel kernel;
        return &kernel;
    }
public slots:
    //关闭
    void DestroyInstance();

    //登录 注册 窗口处理
    void slot_loginCommit(QString tel,QString password);
    void slot_registerCommit(QString tel,QString password,QString name);
    //专区处理
    void slot_joinZone(int zoneid);
    //离开专区
    void slot_leaveZone();
    //房间
    void slot_jionRoom(int zoomid);

    //网络处理
    //登录回复
    void slot_ReadyData( unsigned int lSendIP , char* buf , int nlen );
    void slot_dealLoginRs( unsigned int lSendIP , char* buf , int nlen );
    void slot_dealRegisterRs(unsigned int lSendIP, char *buf, int nlen);
    //加入房间
    void slot_dealJoinRoomRs(unsigned int lSendIP, char *buf, int nlen);
    void slot_dealRoomMemberRq(unsigned int lSendIP, char *buf, int nlen);
    //离开房间
    void slot_leaveRoom();
    //封包 发送
    void SendData(char* buf,int nlen);
    //离开房间请求
    void slot_dealLeaveRoomRq(unsigned int lSendIP, char *buf, int nlen);

    //准备和开局
    void slot_fil_gameReady(int zoneid , int roomid , int userid);
    void slot_fil_gameStart(int zoneid , int roomid );
    //落子
    void slot_fil_pieceDown(int blackorwhite , int x ,int y);
    //输赢
    void slot_fil_win(int blackorwhite);
    //游戏
    void slot_dealFilGameReadyRq(unsigned int lSendIP, char *buf, int nlen);
    void slot_dealFilGameStartRq(unsigned int lSendIP, char *buf, int nlen);
    void slot_dealFilWinRq(unsigned int lSendIP, char *buf, int nlen);
    void slot_dealFilPieceDownRq(unsigned int lSendIP, char *buf, int nlen);

    //电脑托管信号（开始）
    void slot_fil_playerAiBegin(int zoneid , int roomid , int userid);

    //电脑托管信号（结束）
    void slot_fil_playerAiEnd(int zoneid , int roomid , int userid);
    //AI
    void slot_dealFilPlayByCpuBegin(unsigned int lSendIP, char *buf, int nlen);
    void slot_dealFilPlayByCpuEnd(unsigned int lSendIP, char *buf, int nlen);


    //获取专区每个房间人数 发送函数
    void slot_roomInfoInZone();
    //房间人数处理
    void slot_dealZoneRoomInfo(unsigned int lSendIP, char *buf, int nlen);
signals:



private:
    //初始化协议头数组
    void setNetPackFunMap();
    //配置文件
    void ConfigSet();
    explicit CKernel(QObject *parent = nullptr);
    ~CKernel(){/*DestroyInstance();*/}
    CKernel(const CKernel& kernel){  }
    CKernel& operator = (const CKernel& kernel)
    {
        return *this;
    }
    //成员属性 网络 ui类对象
    //3.
    MainDialog * m_mainDialog;
    INetMediator * m_client;

    //协议映射表    协议头 与 处理函数 的对应关系
    //协议头 数据前4字节存放协议
    std::vector<PFUN> m_netPackFunMap;

    //登录窗口
    loginDialog * m_loginDialog;
    FiveInLineZone * m_fiveInLineZone;
    roomDialog * m_roomDialog;


    //个人信息
    int m_id;
    int m_roomid;
    int m_zoneid;
    bool m_isHost;  //房主
    QString m_userName;
    char m_serverIP[20];


    //单位时间内获取专区内玩家个数
    QTimer m_rqTimer;
};

#endif // CKERNEL_H
