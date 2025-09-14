#include "maindialog.h"

#include <QApplication>
//1.
#include"CKernel.h"
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
//    MainDialog w;
//    w.show();

    //创建核心类
    //1.包含核心类
    //2.获取
    CKernel::GetInstance();
    //3.显示窗体
    return a.exec();
}
