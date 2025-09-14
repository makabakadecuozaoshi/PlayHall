#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>
#include<QCloseEvent>
namespace Ui {
class loginDialog;
}

class loginDialog : public QDialog
{
    Q_OBJECT

public:
    explicit loginDialog(QWidget *parent = nullptr);
    ~loginDialog();

    //设置UI
    void setUI();



    //信号
signals:
    //登录
    void SIG_loginCommit(QString tel,QString password);
    //注册
    void SIG_registerCommit(QString tel,QString password,QString name);

    //关闭
    void SIG_close();
private slots:
    void on_pb_register_clicked();

    void on_pb_clear_register_clicked();

    void on_pb_login_clicked();

    void on_pb_clear_clicked();

    //关闭事件
    void closeEvent(QCloseEvent * e);

    //记住密码
    void on_cb_rembpass_stateChanged(int arg1);

private:
    Ui::loginDialog *ui;

};

#endif // LOGINDIALOG_H
