#ifndef ROOMDIALOG_H
#define ROOMDIALOG_H

#include <QDialog>
#include<QCloseEvent>

namespace Ui {
class roomDialog;
}

class roomDialog : public QDialog
{
    Q_OBJECT
signals:
    //退出房间
    void SIG_close();

    //准备和开局
    void SIG_gameReady(int zoneid , int roomid , int userid);
    void SIG_gameStart(int zoneid , int roomid );

    //落子信号 颜色 位置
    void SIG_pieceDown(int blackorwhite , int x ,int y);

    //胜利信号
    void SIG_playerWin(int blackorwhite );

    //电脑托管信号（开始）
    void SIG_playerAiBegin(int zoneid , int roomid , int userid);

    //电脑托管信号（结束）
    void SIG_playerAiEnd(int zoneid , int roomid , int userid);
public:
    explicit roomDialog(QWidget *parent = nullptr);
    ~roomDialog();

    void setInfo(int roomid);
    //设置玩家身份
    void setUserStatus(int status);
    //设置主机
    void setHostInfo(int id,QString name);
    //设置玩家
    void setPlayerInfo(int id,QString name);
    //关闭房间
    void closeEvent(QCloseEvent * event);
    //清空房间(房主退出)
    void clearRoom();
    //玩家退出
    void playerLeave(int id);
    //Ckernel 调用开局函数
    void setPlayerReady(int id);
    //Ckernel 设置开局函数
    void setGameStart();

    //重置所有按钮
    void resetAllPushButton();

    //设置房主托管按钮
    void setHostAiPb(bool yes);
    //设置玩家托管按钮
    void setPlayerAiPb(bool yes);
private slots:
    //玩家1（房主）准备按钮
    void on_pb_player1_ready_clicked(bool checked);
    //玩家2准备按钮
    void on_pb_player2_ready_clicked(bool checked);
    //点击开局
    void on_pb_start_clicked();
    //玩家1 房主AI托管
    void on_pb_player1_cpu_clicked(bool checked);
    //玩家2 AI托管
    void on_pb_player2_cpu_clicked(bool checked);

public slots:
    //落子槽函数 颜色 位置
    void slot_pieceDown(int blackorwhite , int x ,int y);
private:
    Ui::roomDialog *ui;
    int m_roomid;
    std::list<int> m_roomUserList;
    int m_status;//身份
};


#endif // ROOMDIALOG_H
