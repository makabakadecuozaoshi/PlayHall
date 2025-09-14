#include "roomitem.h"
#include "ui_roomitem.h"

RoomItem::RoomItem(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::RoomItem),m_roomid(0)
{
    ui->setupUi(this);
    //添加背景创建边界
    setUI();

}

RoomItem::~RoomItem()
{
    delete ui;
}

void RoomItem::setUI()
{
    //设置 标题栏
    this->setWindowTitle("登录&注册");
    //加载图片 资源路径
    QPixmap pixmap(":/images/background.jpg");
    //画板 添加背景
    QPalette pal(this->palette());
    pal.setBrush(QPalette::Background,pixmap);
    this->setPalette(pal);
}

void RoomItem::setInfo(int roomid)
{
    //
    m_roomid = roomid;
    QString txt = QString("五子棋-%1房").arg(roomid,2,10,QChar('0'));
    ui->lb_tittle->setText(txt);
}

void RoomItem::on_pb_join_clicked()
{
    Q_EMIT SIG_joinRoom(m_roomid);
}
//设置房间
void RoomItem::setRoomItem(int num)
{
    QPixmap ready = QPixmap(":/icon/avatar_12.png").copy(0,0,230,280);
    QPixmap wait = QPixmap(":/icon/slotwait.png");
    switch (num) {
    case 0:
        ui->lb_player1->setPixmap(wait);
        ui->lb_player2->setPixmap(wait);
        break;
    case 1:
        ui->lb_player1->setPixmap(ready);
        ui->lb_player2->setPixmap(wait);
        break;
    case 2:
        ui->lb_player1->setPixmap(ready);
        ui->lb_player2->setPixmap(ready);
        break;
    default:
        break;
    }
}

