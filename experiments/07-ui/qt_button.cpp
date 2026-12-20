#include <QApplication>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>
int main(int argc,char **argv){
    QApplication app(argc,argv);QWidget w;w.setWindowTitle("Qt counter");
    auto *layout=new QVBoxLayout(&w);auto *button=new QPushButton("Clicks: 0",&w);
    layout->addWidget(button,0,Qt::AlignCenter);int n=0;
    QObject::connect(button,&QPushButton::clicked,[&]{button->setText(QString("Clicks: %1").arg(++n));});
    w.resize(320,200);w.show();return app.exec();
}
