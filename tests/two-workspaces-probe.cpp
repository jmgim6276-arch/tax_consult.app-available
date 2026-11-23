#include "accountsessionflow.h"
#include "accountlogindialog.h"
#include "mainwindow.h"
#include <QApplication>
#include <QFile>
#include <QDir>
#include <QLineEdit>
#include <QCheckBox>
#include <QPushButton>
#include <QStackedWidget>
#include <QTimer>
int main(int argc,char** argv) {
    QApplication app(argc,argv);
    const auto args=app.arguments();
    if(args.size()!=5)return 1;
    const QString marker=args.at(3);
    bool submitted=false, ready=false;
    QTimer poll;
    QObject::connect(&poll,&QTimer::timeout,[&]{
        for(auto* widget:app.topLevelWidgets()){
            if(!widget->isVisible())continue;
            if(auto* login=qobject_cast<AccountLoginDialog*>(widget)){
                if(!submitted){
                    submitted=true;
                    login->findChild<QCheckBox*>("accountRememberPassword")->setChecked(false);
                    login->findChild<QLineEdit*>("accountPhone")->setText("13800138000");
                    login->findChild<QLineEdit*>("accountPassword")->setText("isolated-test");
                    login->findChild<QStackedWidget*>("accountLoginPages")->widget(0)->findChild<QPushButton*>("accountPrimary")->click();
                }
            }
            if(auto* window=qobject_cast<MainWindow*>(widget)){
                if(!ready){QFile file(marker);if(!file.open(QIODevice::WriteOnly))std::exit(4);file.write("workspace");ready=true;}
                if(QFile::exists(marker+".close"))window->close();
            }
        }
    });
    poll.start(100);
    QTimer::singleShot(90000,[]{std::exit(5);});
    const int result=args[4]=="legacy"?RunAccountApplication(app,QUrl(args[1]),args[2],true):
        RunAccountWindows(app,QUrl(args[1]),args[2],true);
    return result==0 && ready?0:6;
}
