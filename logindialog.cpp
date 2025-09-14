#include "logindialog.h"
#include "ui_logindialog.h"
#include<QMessageBox>
loginDialog::loginDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::loginDialog)
{
    ui->setupUi(this);
    setUI();
}

loginDialog::~loginDialog()
{
    delete ui;
}

void loginDialog::setUI()
{
    //设置 标题栏
    this->setWindowTitle("登录&注册");
    //加载图片 资源路径
    QPixmap pixmap(":/images/background.jpg");
    //画板 添加背景
    QPalette pal(this->palette());
    pal.setBrush(QPalette::Background,pixmap);
    this->setPalette(pal);
    //默认登录界面
    ui->tw_page->setCurrentIndex(0);
}


//正则表达式匹配
#include<QRegExp>

//注册 注册按钮
void loginDialog::on_pb_register_clicked()
{
    //注册信息过滤
    QString name = ui->le_name_register->text();
    QString tel =ui->le_tel_register->text();
    QString password = ui->le_password_register->text();
    QString confirm = ui->le_confirm_register->text();

    //弹窗提示
    //不为 空 QString isEmpty()->""
    if(name.isEmpty()||tel.isEmpty()||password.isEmpty()||confirm.isEmpty())
    {
        QMessageBox::about(this,"提示","内容不能为空");
        return;
    }

    //手机号码 合法 正则 1 3-8 0-9 9位 开头^ 结尾$
    //创建正则对象
    QRegExp exp("^1[345678][0-9]\{9\}$");//表达式传参
    if(!exp.exactMatch(tel))
    {
        QMessageBox::about(this,"提示","手机号不合法，11位手机号");
        return;
    }

    //密码不能过长
    if(password.length()>20)
    {
        QMessageBox::about(this,"提示","密码过长，不能超过20");
        return;
    }

    //昵称不全是空格 不能过长
    QString tmpName = name;
    tmpName = tmpName.remove(' ');  //remove会改变原字符串
    if(name.length()>20||tmpName.isEmpty())
    {
        QMessageBox::about(this,"提示","昵称为空或者昵称过长，不能超过20");
        return;
    }

    //两次输入密码一致
    if(password!=confirm)
    {
        QMessageBox::about(this,"提示","密码两次输入不一致");
        return;
    }

    //发送信号
    Q_EMIT SIG_registerCommit(tel,password,name);
}


//登录 登录按钮
void loginDialog::on_pb_login_clicked()
{
    //登录信息过滤
    QString tel =ui->le_tel->text();
    QString password = ui->le_password->text();

    //弹窗提示
    //不为 空 QString isEmpty()->""
    if(tel.isEmpty()||password.isEmpty())
    {
        QMessageBox::about(this,"提示","内容不能为空");
        return;
    }

    //手机号码 合法 正则 1 3-8 0-9 9位 开头^ 结尾$
    //创建正则对象
    QRegExp exp("^1[345678][0-9]\{9\}$");//表达式传参
    if(!exp.exactMatch(tel))
    {
        QMessageBox::about(this,"提示","手机号不合法，11位手机号");
        return;
    }

    //密码不能过长
    if(password.length()>20)
    {
        QMessageBox::about(this,"提示","密码过长，不能超过20");
        return;
    }

    //发送信号
    Q_EMIT SIG_loginCommit(tel,password);
}

//登录 清空按钮
void loginDialog::on_pb_clear_clicked()
{
    //清空
    ui->le_password->setText("");
    ui->le_tel->setText("");
}

//注册 清空按钮
void loginDialog::on_pb_clear_register_clicked()
{
    //清空
    ui->le_password_register->setText("");
    ui->le_tel_register->setText("");
    ui->le_name_register->setText("");
    ui->le_confirm_register->setText("");
}



//关闭
void loginDialog::closeEvent(QCloseEvent *e)
{
    if(QMessageBox::question(this,"退出","是否退出")
            == QMessageBox::Yes)
    {
        //发信号
        Q_EMIT SIG_close();
        //同意关闭事件
        e->accept();
    }
    else
    {
        //忽略关闭事件
        e->ignore();
    }
}


void loginDialog::on_cb_rembpass_stateChanged(int arg1)
{

}

