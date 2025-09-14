#include "ckernel.h"
#include"QDebug"
#include"TcpClientMediator.h"
#include<QMessageBox>
#include"md5.h"
//获得MD5函数 网上搜索
#define MD5_KEY 1234
static std::string getMd5(QString val)
{
    QString tmp = QString("%1_%2").arg(val).arg(MD5_KEY);
    MD5 md(tmp.toStdString());
    return md.toString();
}

//宏定义简化
#define NetPackMap(a) m_netPackFunMap[(a) - _DEF_PROTOCOL_BASE]
//协议对应关系
void CKernel::setNetPackFunMap()
{
//    m_netPackFunMap[_DEF_PACK_LOGIN_RS-_DEF_PACK_BASE] = &CKernel::slot_dealLoginRs;
    NetPackMap(_DEF_PACK_LOGIN_RS) = &CKernel::slot_dealLoginRs;
    NetPackMap(_DEF_PACK_REGISTER_RS) = &CKernel::slot_dealRegisterRs;
    //返回房间
    NetPackMap(DEF_JOIN_ROOM_RS) = &CKernel::slot_dealJoinRoomRs;
    NetPackMap(DEF_ROOM_MEMBER) = &CKernel::slot_dealRoomMemberRq;
    //离开房间
    NetPackMap(DEF_LEAVE_ROOM_RQ) = &CKernel::slot_dealLeaveRoomRq;
    /*游戏相关处理*/
    NetPackMap(DEF_FIL_ROOM_READY)       = &CKernel::slot_dealFilGameReadyRq;
    NetPackMap(DEF_FIL_GAME_START)       = &CKernel::slot_dealFilGameStartRq;

//    NetPackMap(DEF_FIL_DISCARD_THIS)     = &CKernel::slot_deal
//    NetPackMap(DEF_FIL_SURREND)          = &CKernel::slot_deal

    NetPackMap(DEF_FIL_WIN)              = &CKernel::slot_dealFilWinRq;

    NetPackMap(DEF_FIL_PIECEDOWN)        = &CKernel::slot_dealFilPieceDownRq;
    /*AI托管*/
    NetPackMap(DEF_FIL_AI_BEGIN)         = &CKernel::slot_dealFilPlayByCpuBegin;
    NetPackMap(DEF_FIL_AI_END)           = &CKernel::slot_dealFilPlayByCpuEnd;

    //房间人数
    NetPackMap(DEF_ZONE_ROOM_INFO)           = &CKernel::slot_dealZoneRoomInfo;
}


#include<QSettings>
#include<QCoreApplication>
#include<QFileInfo>
//获取配置文件信息
void CKernel::ConfigSet()
{
    //获取配置文件（.ini）信息 以及 设置
    //.ini 配置文件
    //[net] 组名  GroupName
    //key = value

    //1.ip默认
    strcpy(m_serverIP,_DEF_SERVER_IP);

    //2.设置获取配置文件 有无，在哪 设置和exe同一级的目录
    //exe的目录:D:\KLProject\GoBangPRJ\PlayHall\PHall\build-PlayHall-Desktop_Qt_5_12_11_MinGW_32_bit-Release\release
    //路径
    QString path = QCoreApplication::applicationDirPath()+"/config.ini";

    //3.查看是否存在
    QFileInfo info(path);
    //存在
    if(info.exists())
    {
        QSettings setting(path,QSettings::IniFormat,nullptr);
        //[net] 组写入值
        setting.beginGroup("net");
        QVariant var = setting.value("ip");
        QString strip = var.toString();
        if(!strip.isEmpty())
        {
            strcpy(m_serverIP,strip.toStdString().c_str());
        }
        setting.endGroup();
    }
    //不存在
    else
    {
        //
        QSettings setting(path,QSettings::IniFormat,nullptr);

        //[net] 组写入值
        setting.beginGroup("net");
        setting.setValue("ip",QString::fromStdString(m_serverIP));
        setting.endGroup();
    }
    qDebug()<<"ip:"<<m_serverIP;
}


void CKernel::DestroyInstance()
{
    qDebug()<<__func__;
    if(m_client)
    {
        m_client->CloseNet();
        delete m_client;
        m_client = nullptr;
    }
    delete m_mainDialog;

    //登录回收
    delete m_loginDialog;
}

//登录  窗口处理
void CKernel::slot_loginCommit(QString tel, QString password)
{
    //应该加密

    //封包 发送
    STRU_LOGIN_RQ rq;
    strcpy(rq.tel,tel.toStdString().c_str());
    qDebug()<<password<<"MD5: "<<getMd5(password).c_str();
    strcpy(rq.password,getMd5(password).c_str());
    //发送
    SendData((char*)&rq,sizeof(rq));

}
//注册 窗口处理
void CKernel::slot_registerCommit(QString tel, QString password, QString name)
{
    //加密

    //封包 发送
    STRU_REGISTER_RQ rq;
    strcpy(rq.tel,tel.toStdString().c_str());
    //通过MD5加密
    strcpy(rq.password,getMd5(password).c_str());
    //兼容中文
    std::string strName=name.toStdString();
    strcpy(rq.name,strName.c_str());
    //发送
    SendData((char*)&rq,sizeof(rq));
}

//专区处理，提交加入分区
void CKernel::slot_joinZone(int zoneid)
{
    //获取房间人数定时器
    m_rqTimer.start(1000);
    //成员改变属性
    m_zoneid = zoneid;
    //请求包
    STRU_JOIN_ZONE rq;
    rq.userid = m_id;
    rq.zoneid = zoneid;

    SendData((char*)&rq,sizeof(rq));
    //ui跳转
    //显示专区
    switch(zoneid)
    {
    case Five_In_Line:
        m_fiveInLineZone->show();
        break;
    }
}
//离开专区
void CKernel::slot_leaveZone()
{
    m_rqTimer.stop();
    //属性修改
    m_zoneid = 0;
    //请求
    STRU_LEAVE_ZONE rq;
    rq.userid = m_id;
    SendData((char*)&rq,sizeof(rq));

    //ui跳转
    m_mainDialog->show();
}
//提交加入房间
void CKernel::slot_jionRoom(int roomid)
{
    if(m_roomid != 0)
    {
        QMessageBox::about(nullptr,"提示","已经在房间,无法加入");
        return;
    }
    //在加入成功后隐藏
//    m_fiveInLineZone->hide();
    //提交请求
    STRU_JOIN_ROOM_RQ rq;
    rq.userid = m_id;
    rq.roomid = roomid;
    SendData((char *)&rq,sizeof(rq));
}


//接收处理
void CKernel::slot_ReadyData(unsigned int lSendIP, char *buf, int nlen)
{
    //协议映射表
    PackType type =*(int*)buf;   //*(int*) 按整型 取数据
    if(type>= _DEF_PROTOCOL_BASE && type<_DEF_PROTOCOL_BASE+_DEF_PROTOCOL_COUNT)
    {
        //根据协议头·跳转到对应函数
        //协议映射
        PFUN pf = NetPackMap(type);
        //执行
        //*pf(lSendIP, buf, nlen);
        (this->*pf)(lSendIP, buf, nlen);

    }
    //回收buf
    delete[] buf;
}

//处理登录回复
void CKernel::slot_dealLoginRs(unsigned int lSendIP, char *buf, int nlen)
{
    qDebug()<<__func__;
    //拆包 根据不同结果显示
    STRU_LOGIN_RS * rs = (STRU_LOGIN_RS*)buf;
    switch(rs->result)
    {
    case user_not_exist:
        QMessageBox::about(m_loginDialog,"提示","用户不存在，登录失败");
        break;
    case password_error:
        QMessageBox::about(m_loginDialog,"提示","密码错误，登录失败");
        break;
    case login_success:
        //UI切换
        m_loginDialog->hide();
        m_mainDialog->show();
        //存储
        m_id =rs->userid;
        m_userName = QString::fromStdString(rs->name);
        break;
    default:
        QMessageBox::about(m_loginDialog,"提示","登录异常");
        break;
    }
}

void CKernel::slot_dealRegisterRs(unsigned int lSendIP, char *buf, int nlen)
{
    qDebug()<<__func__;
    //解析数据包
    STRU_REGISTER_RS * rs = (STRU_REGISTER_RS*)buf;
    //根据结果弹窗
    switch(rs->result)
    {
        case tel_is_exist:
            QMessageBox::about(this->m_loginDialog,"注册提示","注册失败，手机号已存在");
            break;
        case name_is_exist:
            QMessageBox::about(this->m_loginDialog,"注册提示","注册失败，昵称已存在");
            break;
        case register_success:
            QMessageBox::about(this->m_loginDialog,"注册提示","注册成功");
            break;
        default:
            QMessageBox::about(this->m_loginDialog,"注册提示","注册异常");
            break;
    }
}

//加入房间回复
void CKernel::slot_dealJoinRoomRs(unsigned int lSendIP, char *buf, int nlen)
{
    //加入房间
    //拆包
    STRU_JOIN_ROOM_RS *rs = (STRU_JOIN_ROOM_RS*)buf;
    if(rs->result == 0)
    {
        QMessageBox::about(m_fiveInLineZone,"提示","加入房间失败");
        return;
    }
    if(rs->status == _host)
    {
        m_isHost = true;
    }
    m_roomid = rs->roomid;
    //成功跳转（前台） 成员赋值（后台）
    m_fiveInLineZone->hide();

    m_roomDialog->setInfo(m_roomid);
    m_roomDialog->show();

}
//成员
void CKernel::slot_dealRoomMemberRq(unsigned int lSendIP, char *buf, int nlen)
{
    //拆包 id name
    STRU_ROOM_MEMBER * rq = (STRU_ROOM_MEMBER*)buf;
    if(rq->status == _host)
    {
        m_roomDialog->setHostInfo(rq->userid , QString::fromStdString(rq->name));
    }
    if(rq->status == _player)
    {
        m_roomDialog->setPlayerInfo(rq->userid , QString::fromStdString(rq->name));
    }
    //设置当前身份
    m_roomDialog->setUserStatus(m_isHost?_host:_player);
}
//离开房间请求
void CKernel::slot_dealLeaveRoomRq(unsigned int lSendIP, char *buf, int nlen)
{
    //拆包
    STRU_LEAVE_ROOM_RQ * rq = (STRU_LEAVE_ROOM_RQ *)buf;
    if(rq->status == _host)
    {
        //离开为房主，全部退出
        //界面
        m_roomDialog->clearRoom();
        m_roomDialog->hide();
        m_fiveInLineZone->show();
        //数据
        m_roomid = 0;
        m_isHost = false;
    }
    else
    {
        //离开为玩家，全部退出
        m_roomDialog->playerLeave(rq->userid);
    }
}
//准备和开局
void CKernel::slot_fil_gameReady(int zoneid, int roomid, int userid)
{

    STRU_FIL_RQ rq(DEF_FIL_ROOM_READY);
    rq.roomid = roomid;
    rq.zoneid = zoneid;
    rq.userid = userid;

    SendData((char*)&rq,sizeof(rq));

}
//准备和开局
void CKernel::slot_fil_gameStart(int zoneid, int roomid)
{
    STRU_FIL_RQ rq(DEF_FIL_GAME_START);
    rq.roomid = roomid;
    rq.zoneid = zoneid;
    rq.userid = m_id;


    SendData((char*)&rq,sizeof(rq));

}
//落子
void CKernel::slot_fil_pieceDown(int blackorwhite, int x, int y)
{
    //封包
    STRU_FIL_PIECEDOWN rq;
    rq.color = blackorwhite;
    rq.x=x;
    rq.y=y;
    rq.userid = m_id;
    rq.roomid = m_roomid;
    rq.zoneid = m_zoneid;

    SendData((char*)&rq,sizeof(rq));

}
#include"fiveinline.h"
//输赢
void CKernel::slot_fil_win(int blackorwhite)
{
    //弹窗
    QString res;
    if(m_isHost)
    {
        if(blackorwhite == FiveInLine::Black)
            res= QString("胜利");
        else
            res= QString("败北");
    }
    else
    {
        if(blackorwhite == FiveInLine::White)
            res= QString("胜利");
        else
            res= QString("败北");
    }

    QMessageBox::about(m_roomDialog,"提示",res);
    //可以点击准备（进行下一次开局）
    m_roomDialog->resetAllPushButton();
}
//游戏 准备
void CKernel::slot_dealFilGameReadyRq(unsigned int lSendIP, char *buf, int nlen)
{
    //拆包
    STRU_FIL_RQ* rq = (STRU_FIL_RQ*) buf;
    //专区 房间 谁 什么事情
    if(rq->roomid == m_roomid)
    {
        m_roomDialog->setPlayerReady(rq->userid);
    }
}
//开局
void CKernel::slot_dealFilGameStartRq(unsigned int lSendIP, char *buf, int nlen)
{
    //拆包
    STRU_FIL_RQ* rq = (STRU_FIL_RQ*) buf;
    //专区 房间 谁 什么事情
    if(rq->roomid == m_roomid)
    {
        m_roomDialog->setGameStart();
    }
}
//输赢
void CKernel::slot_dealFilWinRq(unsigned int lSendIP, char *buf, int nlen)
{

}

//落子处理
void CKernel::slot_dealFilPieceDownRq(unsigned int lSendIP, char *buf, int nlen)
{
    STRU_FIL_PIECEDOWN * rq = (STRU_FIL_PIECEDOWN*)buf;

    m_roomDialog->slot_pieceDown(rq->color,rq->x,rq->y);
}
//电脑托管信号（开始）
void CKernel::slot_fil_playerAiBegin(int zoneid, int roomid, int userid)
{
    //发包
    STRU_FIL_RQ rq(DEF_FIL_AI_BEGIN);
    rq.roomid = roomid;
    rq.userid = userid;
    rq.zoneid = zoneid;

    SendData((char*)&rq,sizeof(rq));
}
//电脑托管信号（结束）
void CKernel::slot_fil_playerAiEnd(int zoneid, int roomid, int userid)
{
    //发包
    STRU_FIL_RQ rq(DEF_FIL_AI_END);
    rq.roomid = roomid;
    rq.userid = userid;
    rq.zoneid = zoneid;

    SendData((char*)&rq,sizeof(rq));
}

//AI
void CKernel::slot_dealFilPlayByCpuBegin(unsigned int lSendIP, char *buf, int nlen)
{
    //拆包
    STRU_FIL_RQ * rq = (STRU_FIL_RQ*)buf;
    //查看身份
    rq->zoneid; //根据专区 看房间
    rq->roomid; //根据房间 看ui
    if(m_id == rq->userid)
    {
        if(m_isHost)
        {
            m_roomDialog->setHostAiPb(true);
        }
        else
        {
            m_roomDialog->setPlayerAiPb(true);
        }
    }
    else
    {
        if(m_isHost)
        {
            m_roomDialog->setPlayerAiPb(true);
        }
        else
        {
            m_roomDialog->setHostAiPb(true);
        }
    }

}
//AI
void CKernel::slot_dealFilPlayByCpuEnd(unsigned int lSendIP, char *buf, int nlen)
{
    //拆包
    STRU_FIL_RQ * rq = (STRU_FIL_RQ*)buf;
    //查看身份
    rq->zoneid; //根据专区 看房间
    rq->roomid; //根据房间 看ui
    if(m_id == rq->userid)
    {
        if(m_isHost)
        {
            m_roomDialog->setHostAiPb(false);
        }
        else
        {
            m_roomDialog->setPlayerAiPb(false);
        }
    }
    else
    {
        if(m_isHost)
        {
            m_roomDialog->setPlayerAiPb(false);
        }
        else
        {
            m_roomDialog->setHostAiPb(false);
        }
    }
}
//获取专区每个房间人数 发送函数
void CKernel::slot_roomInfoInZone()
{
    //超时发送请求 获取专区内每个玩家数
    STRU_ZONE_INFO_RQ rq;
    rq.zoneid = m_zoneid;

    SendData((char*)&rq,sizeof(rq));
}


//房间人数处理
void CKernel::slot_dealZoneRoomInfo(unsigned int lSendIP, char *buf, int nlen)
{
    //拆包
    STRU_ZONE_ROOM_INFO * rq = (STRU_ZONE_ROOM_INFO*) buf;
    //根据专区处理 找到对应窗口 --》 fiveininedialog

    //根据数组 取 跟新 ui
    std::vector<RoomItem*>& vec = m_fiveInLineZone->getVecRoomItem();
    for(int i = 1 ; i < vec.size() ; ++i)
    {
        vec[i]->setRoomItem(rq->roomInfo[i]);
    }
}


//离开房间
void CKernel::slot_leaveRoom()
{
    //主动离开
    STRU_LEAVE_ROOM_RQ rq;
    rq.status = m_isHost?_host:_player;
    rq.userid = m_id;
    rq.roomid = m_roomid;
    SendData((char*)&rq,sizeof(rq));

    //界面
    m_roomDialog->clearRoom();
    m_roomDialog->hide();
    m_fiveInLineZone->show();
    //数据
    m_roomid = 0;
    m_isHost = false;

}
//封包 发送
void CKernel::SendData(char *buf, int nlen)
{
    m_client->SendData(0,buf,nlen);
}


CKernel::CKernel(QObject *parent) : QObject(parent)
  ,m_netPackFunMap(_DEF_PROTOCOL_COUNT,0),m_id(0),m_roomid(0),m_zoneid(0),m_isHost(false)
{
    //配置文件
    ConfigSet();
    setNetPackFunMap();
    //3.主窗口
    m_mainDialog = new MainDialog;
    //处理关闭事件
    connect(m_mainDialog,SIGNAL(SIG_close())
            ,this, SLOT(DestroyInstance()));
    //处理进入专区事件
    connect(m_mainDialog,SIGNAL(SIG_joinZone(int))
            ,this, SLOT(slot_joinZone(int)));
    //m_mainDialog->show();


    //登录 注册
    m_loginDialog = new loginDialog;
    //注册
    connect(m_loginDialog,SIGNAL(SIG_registerCommit(QString,QString,QString))
            ,this,SLOT(slot_registerCommit(QString,QString,QString)));
    //登录
    connect(m_loginDialog,SIGNAL(SIG_loginCommit(QString,QString))
            ,this,SLOT(slot_loginCommit(QString,QString)));
    //关闭
    connect(m_loginDialog,SIGNAL(SIG_close())
            ,this,SLOT(DestroyInstance()));
    m_loginDialog->show();

    //五子棋专区
    m_fiveInLineZone = new FiveInLineZone;
    //m_fiveInLineZone->show();
    connect(m_fiveInLineZone,SIGNAL(SIG_joinRoom(int))
            ,this,SLOT(slot_jionRoom(int)));
    //离开专区
    connect(m_fiveInLineZone,SIGNAL(SIG_close())
            ,this,SLOT(slot_leaveZone()));


    m_roomDialog = new roomDialog;
    //m_roomDialog->show();
    //离开房间
    connect(m_roomDialog,SIGNAL(SIG_close())
            ,this,SLOT(slot_leaveRoom()));


    //准备按键 连接
    connect(m_roomDialog,SIGNAL(SIG_gameReady(int,int,int))
            ,this,SLOT(slot_fil_gameReady(int,int,int)));
    //开始按键 连接
    connect(m_roomDialog,SIGNAL(SIG_gameStart(int,int))
            ,this,SLOT(slot_fil_gameStart(int,int)));

    m_client = new TcpClientMediator;
    m_client->OpenNet(m_serverIP,_DEF_TCP_PORT);
    //处理 信号槽
    connect(m_client,SIGNAL(SIG_ReadyData(uint,char*,int))
            ,this, SLOT(slot_ReadyData(uint,char*,int)));

    //房间发送落子信号
    connect(m_roomDialog,SIGNAL(SIG_pieceDown(int,int,int))
            ,this,SLOT(slot_fil_pieceDown(int,int,int)));


    //房间发送输赢信号
    connect(m_roomDialog,SIGNAL(SIG_playerWin(int))
            ,this,SLOT(slot_fil_win(int)));


    //托管AI
    connect(m_roomDialog,SIGNAL(SIG_playerAiBegin(int,int,int))
            ,this,SLOT(slot_fil_playerAiBegin(int,int,int)));
    //取消AI托管
    connect(m_roomDialog,SIGNAL(SIG_playerAiEnd(int,int,int))
            ,this,SLOT(slot_fil_playerAiEnd(int,int,int)));

    //获取专区人数
    connect(&m_rqTimer,SIGNAL(timeout())
            ,this,SLOT(slot_roomInfoInZone()));

//    //模拟连接服务器
//    STRU_LOGIN_RQ rq;
//    m_client->SendData(0,(char*)&rq,sizeof(rq));
}
