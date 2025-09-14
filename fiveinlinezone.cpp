#include "fiveinlinezone.h"
#include "ui_fiveinlinezone.h"
#include<QMessageBox>
FiveInLineZone::FiveInLineZone(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::FiveInLineZone)
{
    ui->setupUi(this);

    this->setWindowTitle("五子棋专区");
    m_layout = new QGridLayout;

    m_layout->setContentsMargins(0,0,0,0);
    ui->wdg_roomGrid->setLayout(m_layout);

    m_vecRoomItemList.push_back(nullptr);

    for(int i = 0;i < 120 ; i++)
    {
        RoomItem* item = new RoomItem;
        item->setInfo(i+1);
        //房间加入容器
        m_vecRoomItemList.push_back(item);
        //加入房间
        connect(item,SIGNAL(SIG_joinRoom(int))
                ,this,SIGNAL(SIG_joinRoom(int)));
        m_layout->addWidget(item,i/2,i%2);
    }
}

FiveInLineZone::~FiveInLineZone()
{
    delete ui;
}

void FiveInLineZone::closeEvent(QCloseEvent * event)
{
    if(QMessageBox::question(this , "退出提示","是否退出专区？") == QMessageBox::Yes)
    {
        Q_EMIT SIG_close();
        event->accept();
    }
    else
    {
        event->ignore();
    }
}
//获取m_vecRoomItemList:使用引用
vector<RoomItem *> &FiveInLineZone::getVecRoomItem()
{
    return m_vecRoomItemList;
}
