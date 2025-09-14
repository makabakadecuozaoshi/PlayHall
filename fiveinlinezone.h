#ifndef FIVEINLINEZONE_H
#define FIVEINLINEZONE_H

#include <QDialog>
#include"roomitem.h"
#include"QGridLayout"
#include<QCloseEvent>
#include<vector>
using namespace std;

namespace Ui {
class FiveInLineZone;
}

class FiveInLineZone : public QDialog
{
    Q_OBJECT
signals:
    //关闭信号
    void SIG_close();
    //加入哪个房间信号
    void SIG_joinRoom(int roomid);

public:
    explicit FiveInLineZone(QWidget *parent = nullptr);
    ~FiveInLineZone();

    //关闭事件
    void closeEvent(QCloseEvent * event);

    //获取m_vecRoomItemList:使用引用
    vector<RoomItem*>& getVecRoomItem();
private:
    Ui::FiveInLineZone *ui;
    QGridLayout* m_layout;

    //房间
    vector<RoomItem*> m_vecRoomItemList;
};

#endif // FIVEINLINEZONE_H
