#include "roomdialog.h"
#include "ui_roomdialog.h"
#include<QMessageBox>
#include<QPixmap>
#include"packdef.h"
#include"QDebug"
roomDialog::roomDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::roomDialog),m_roomid(0),m_status(_player)
{
    ui->setupUi(this);
    //锁住开局按键
    ui->pb_start->setEnabled(false);

    //关于开局按键 kernel判断 然后room发送 可以点击开局

    //点击开局 返回开局信号

    //五子棋类 落子信号 转发Kernel
    connect(ui->wdg_play , SIGNAL(SIG_pieceDown(int,int,int))
            ,this , SIGNAL(SIG_pieceDown(int,int,int)));

    //五子棋类 判断输赢信号 转发Kernel
    connect(ui->wdg_play , SIGNAL(SIG_playerWin(int))
            ,this , SIGNAL(SIG_playerWin(int)));
    //修改1
    //connect(this, SIGNAL(SIG_playerWin(int))
            //, this, SLOT(resetAllPushButton()));
}

roomDialog::~roomDialog()
{
    delete ui;
}

void roomDialog::setInfo(int roomid)
{
    m_roomid = roomid;

    QString txt = QString("五子棋-%1房").arg(roomid,2,10,QChar('0'));
    this->setWindowTitle(txt);
}

//设置玩家身份
void roomDialog::setUserStatus(int status)
{
    m_status = status;
    //只有房主可以开始
    //设置房主 玩家 棋子颜色
    ui->wdg_play->setSelfStatus(m_status == _host?FiveInLine::Black:FiveInLine::White);

}
//设置主机
void roomDialog::setHostInfo(int id,QString name)
{
    ui->lb_player1_name->setText(name);
    ui->lb_icon_player1->setPixmap(QPixmap(":/icon/avatar_12.png").copy(0,0,230,280));
    m_roomUserList.push_back(id);
}
//设置玩家
void roomDialog::setPlayerInfo(int id,QString name)
{
    ui->lb_player2_name->setText(name);
    ui->lb_icon_player2->setPixmap(QPixmap(":/icon/avatar_12.png").copy(0,0,230,280));
    m_roomUserList.push_back(id);
}
    //离开房间
void roomDialog::closeEvent(QCloseEvent *event)
{
    if(QMessageBox::question(this,"退出房间提示","是否退出房间") == QMessageBox::Yes)
    {
        Q_EMIT SIG_close();
        event->accept();
    }
    else
    {
        event->ignore();
    }
}
//清空房间
void roomDialog::clearRoom()
{
    //界面
    ui->lb_player1_name->setText("");
    ui->lb_player2_name->setText("");
    ui->lb_icon_player1->setPixmap(QPixmap(":/icon/slotwait.png"));
    ui->lb_icon_player2->setPixmap(QPixmap(":/icon/slotwait.png"));

    //游戏界面清空
    ui->pb_start->setEnabled(false);
    ui->pb_player1_ready->setEnabled(true);
    ui->pb_player2_ready->setEnabled(true);
    ui->pb_player1_ready->setCheckable(false);
    ui->pb_player2_ready->setCheckable(false);
    ui->pb_player1_ready->setText("未准备");
    ui->pb_player2_ready->setText("未准备");

    ui->pb_player1_cpu->setCheckable(false);
    ui->pb_player2_cpu->setCheckable(false);
    ui->pb_player1_cpu->setText("待托管");
    ui->pb_player2_cpu->setText("待托管");

    //聊天窗口清空

    //后台数据
    m_status = _player;
    m_roomUserList.clear();
    m_roomid = 0;

}
//玩家退出
void roomDialog::playerLeave(int id)
{
    //界面
    ui->lb_player2_name->setText("");
    ui->lb_icon_player2->setPixmap(QPixmap(":/icon/slotwait.png"));
    //数据 列表减少一个人
    for(auto ite = m_roomUserList.begin();ite != m_roomUserList.end();++ite)
    {
        if(id == *ite)
        {
            //删除
            ite = m_roomUserList.erase(ite);
            break;
        }
    }
}
//谁准备
void roomDialog::setPlayerReady(int id)
{
    qDebug()<<__func__;
    if(m_roomUserList.front() == id)
    {
        ui->pb_player1_ready->setChecked(true);
        ui->pb_player1_ready->setText("已准备");
    }
    if(m_roomUserList.back() == id && m_roomUserList.size() == 2)
    {
        ui->pb_player2_ready->setChecked(true);
        ui->pb_player2_ready->setText("已准备");
    }
    if(ui->pb_player1_ready->isChecked() && ui->pb_player2_ready->isChecked())
    {
        //都准备 解开开局按键
        if(m_status == _host)
        {
            ui->pb_start->setEnabled(true);
        }
    }
}

//Ckernel 设置开局函数
void roomDialog::setGameStart()
{
    //设置开局
    //开始 准备 按键不可用
    ui->pb_player1_ready->setEnabled(false);
    ui->pb_player2_ready->setEnabled(false);
    ui->pb_start->setEnabled(false);
    //五子棋开始操作(开局不可以操作，在五子棋构造中禁止)
    ui->wdg_play->slot_startGame();


}
//重置所有按钮
void roomDialog::resetAllPushButton()
{
    //游戏界面清空
    ui->pb_start->setEnabled(false);
    ui->pb_player1_ready->setEnabled(true);
    ui->pb_player2_ready->setEnabled(true);
    ui->pb_player1_ready->setChecked(false);
    ui->pb_player2_ready->setChecked(false);
    ui->pb_player1_ready->setText("未准备");
    ui->pb_player2_ready->setText("未准备");
    ui->pb_player1_cpu->setChecked(false);
    ui->pb_player2_cpu->setChecked(false);
    ui->pb_player1_cpu->setText("待托管");
    ui->pb_player2_cpu->setText("待托管");


}

//设置房主托管按钮
void roomDialog::setHostAiPb(bool yes)
{
    if(yes)
    {
        ui->pb_player1_cpu->setText("托管中");
    }
    else
    {
        ui->pb_player1_cpu->setText("待托管");
    }
}
//设置玩家托管按钮
void roomDialog::setPlayerAiPb(bool yes)
{
    if(yes)
    {
        ui->pb_player2_cpu->setText("托管中");
    }
    else
    {
        ui->pb_player2_cpu->setText("待托管");
    }
}

//房主准备按钮  bool checked是否按下
void roomDialog::on_pb_player1_ready_clicked(bool checked)
{
    qDebug()<<__func__;
    //点击准备按钮
    //验证身份
    if(m_status != _host)
    {
        return ;
    }

    //是 切换状态
    if(ui->pb_player1_ready->isChecked())
    {
        ui->pb_player1_ready->setText("已准备");
        //发送信号
        Q_EMIT SIG_gameReady(0x10,m_roomid,m_roomUserList.front());
    }
    else
    {
        ui->pb_player1_ready->setText("未准备");
    }
}

//玩家2准备按钮  bool checked是否按下
void roomDialog::on_pb_player2_ready_clicked(bool checked)
{
    qDebug()<<__func__;
    //点击准备按钮
    //验证身份
    if(m_status != _player)
    {
        return ;
    }
    //是 切换状态
    if(ui->pb_player2_ready->isChecked())
    {
        ui->pb_player2_ready->setText("已准备");
        //发送信号
        Q_EMIT SIG_gameReady(0x10,m_roomid,m_roomUserList.back());
    }
    else
    {
        ui->pb_player2_ready->setText("未准备");
    }
}

//点击开局
void roomDialog::on_pb_start_clicked()
{
    qDebug()<<__func__;
    //点击准备按钮
    //验证身份
    if(m_status != _host)
    {
        return ;
    }
    Q_EMIT SIG_gameStart(0x10,m_roomid);
}
//落子槽函数 颜色 位置
void roomDialog::slot_pieceDown(int blackorwhite, int x, int y)
{
    ui->wdg_play->slot_pieceDown(blackorwhite,x,y);

}

//玩家1 房主AI托管
void roomDialog::on_pb_player1_cpu_clicked(bool checked)
{
    //第一次 托管 第二次 取消托管
    if(m_status == _host)
    {
        if(ui->pb_player1_cpu->isChecked())
        {
            //通过网络发送（信号）
            Q_EMIT SIG_playerAiBegin(0x10,m_roomid,m_roomUserList.front());
            //托管信息发到服务器 再转回来 改变文字 待托管改为托管(不在这完成)

            //电脑自动下棋
            ui->wdg_play->setCpuColor(FiveInLine::Black);
            //调用一次电脑下棋
            ui->wdg_play->pieceDownByCpu();
        }
        else
        {
            //通过网络发送（信号）
            Q_EMIT SIG_playerAiEnd(0x10,m_roomid,m_roomUserList.front());
            //托管信息发到服务器 再转回来 改变文字 托管改为待托管

            //停止电脑自动下棋
            ui->wdg_play->setCpuColor(FiveInLine::None);
        }
    }
}

//玩家2 AI托管
void roomDialog::on_pb_player2_cpu_clicked(bool checked)
{
    if(m_roomUserList.size() != 2) return;
    //第一次 托管 第二次 取消托管
    if(m_status == _player)
    {
        if(ui->pb_player2_cpu->isChecked())
        {
            //通过网络发送（信号）
            Q_EMIT SIG_playerAiBegin(0x10,m_roomid,m_roomUserList.back());
            //托管信息发到服务器 再转回来 改变文字 待托管改为托管(不在这完成)

            //电脑自动下棋
            ui->wdg_play->setCpuColor(FiveInLine::White);
            //调用一次电脑下棋
            ui->wdg_play->pieceDownByCpu();
        }
        else
        {
            //通过网络发送（信号）
            Q_EMIT SIG_playerAiEnd(0x10,m_roomid,m_roomUserList.back());
            //托管信息发到服务器 再转回来 改变文字 托管改为待托管

            //停止电脑自动下棋
            ui->wdg_play->setCpuColor(FiveInLine::None);
        }
    }
}

