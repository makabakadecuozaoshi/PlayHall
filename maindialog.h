#ifndef MAINDIALOG_H
#define MAINDIALOG_H

#include <QDialog>
#include<QCloseEvent>


QT_BEGIN_NAMESPACE
namespace Ui { class MainDialog; }
QT_END_NAMESPACE

class MainDialog : public QDialog
{
    Q_OBJECT
signals:
    void SIG_close();

    //跳转进入分区信号
    void SIG_joinZone(int zoneid);
public:
    MainDialog(QWidget *parent = nullptr);
    ~MainDialog();
    //关闭事件
    void closeEvent(QCloseEvent * e);

private slots:
    void on_pb_fiveInLin_clicked();

private:
    Ui::MainDialog *ui;
};
#endif // MAINDIALOG_H
