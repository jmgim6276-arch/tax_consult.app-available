#include "workauthorization.h"
#include <QCoreApplication>
#include <QTest>
#include <cstdio>
#include <thread>

int main(int argc,char** argv) {
    QCoreApplication app(argc,argv);
    WorkAuthorization authorization;
    QObject observer;
    int callbacks=0;
    authorization.Watch(&observer,[&]{++callbacks;});
    authorization.Grant({"smart-tax"},60);
    QTest::qWait(20);
    if(!authorization.Allows("smart-tax") || !callbacks)return 1;
    const auto initial=authorization.Revision();
    QTest::qWait(85);
    if(authorization.Allows("smart-tax") || authorization.Revision()==initial || callbacks<2)return 2;
    std::thread grant([&]{authorization.Grant({"smart-tax"},50);});
    grant.join();
    if(!authorization.BeginSession())return 3;
    QTest::qWait(80);
    const int frozen=callbacks;
    QTest::qWait(150);
    if(!authorization.Allows("smart-tax") || callbacks!=frozen)return 4;
    {
        QObject disposable;
        authorization.Watch(&disposable,[]{std::abort();});
    }
    authorization.Deny();
    QTest::qWait(30);
    if(authorization.Allows("smart-tax") || callbacks<=frozen)return 5;
    std::puts("PASS grant, expiry revision, cross-thread grant, frozen session, idle quiet, destroyed receiver, explicit revoke");
}
