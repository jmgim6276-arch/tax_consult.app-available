#include "workauthorization.h"
#include <QCoreApplication>
#include <QThread>
#include <cstdio>
int main(int argc,char**argv){
 QCoreApplication app(argc,argv);WorkAuthorization auth;
 if(auth.BeginSession()||auth.Allows("smart-tax"))return 1;
 auth.Grant({"smart-tax"},30);
 if(!auth.BeginSession())return 2;
 QThread::msleep(60);
 if(!auth.Allows("smart-tax")||auth.Allows("financial-statements"))return 3;
 auth.Deny();if(auth.Allows("smart-tax")||auth.BeginSession())return 4;
 auth.Grant({"smart-tax"},1);QThread::msleep(5);
 if(auth.BeginSession())return 5;
 WorkAuthorization restarted;if(restarted.Allows("smart-tax"))return 6;
 puts("PASS: unverified denied; verified snapshot survives deadline; module scope retained; logout revokes; expired grant cannot freeze; restart denied");return 0;
}
