#ifndef WORDRENDERJOB_H
#define WORDRENDERJOB_H
#include <QProcess>
#include <QElapsedTimer>
#ifdef Q_OS_WIN
#include <windows.h>
#endif

// This is lifecycle ownership of one export, not an operating-system sandbox.
// Qt5.9 retains the native PROCESS_INFORMATION for its started QProcess.
class WordRenderJob {
    QProcess& process;
    bool stopped=false;
    bool stoppedResult=false;
#ifdef Q_OS_WIN
    HANDLE job=nullptr;
#endif
public:
    explicit WordRenderJob(QProcess& value):process(value){}
    bool Prepare(QString& error){
        if(process.state()!=QProcess::NotRunning){error=QStringLiteral("Word渲染任务必须在启动前建立进程组。");return false;}
#ifdef Q_OS_WIN
        job=CreateJobObjectW(nullptr,nullptr);JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits={};
        limits.BasicLimitInformation.LimitFlags=JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
        if(!job||!SetInformationJobObject(job,JobObjectExtendedLimitInformation,&limits,sizeof(limits))){
            error=QStringLiteral("无法建立Word渲染任务进程组，未启动转换。");return false;
        }
        // No child can spawn before the suspended root joins this job.
        process.setCreateProcessArgumentsModifier([](QProcess::CreateProcessArguments* args){args->flags|=CREATE_SUSPENDED;});
#else
        Q_UNUSED(error)
#endif
        return true;
    }
    bool AttachAndResume(QString& error){
#ifdef Q_OS_WIN
        const auto native=process.pid();
        if(!native||WaitForSingleObject(native->hProcess,0)!=WAIT_TIMEOUT||!AssignProcessToJobObject(job,native->hProcess)){
            error=QStringLiteral("Word渲染进程未能加入本轮任务，已停止转换。");Stop();return false;
        }
        if(ResumeThread(native->hThread)==DWORD(-1)){
            error=QStringLiteral("无法恢复Word渲染进程，已停止转换。");Stop();return false;
        }
#else
        Q_UNUSED(error)
#endif
        return true;
    }
    bool Stop(){
        if(stopped)return stoppedResult;
        stopped=true;bool empty=true;
#ifdef Q_OS_WIN
        if(job){
            TerminateJobObject(job,1);QElapsedTimer timer;timer.start();
            do{JOBOBJECT_BASIC_ACCOUNTING_INFORMATION accounting={};
                if(!QueryInformationJobObject(job,JobObjectBasicAccountingInformation,&accounting,sizeof(accounting),nullptr)){empty=false;break;}
                empty=accounting.ActiveProcesses==0;if(empty)break;Sleep(10);
            }while(timer.elapsed()<3000);
        }
#endif
        if(process.state()!=QProcess::NotRunning){process.kill();process.waitForFinished(5000);}
        stoppedResult=empty&&process.state()==QProcess::NotRunning;return stoppedResult;
    }
    ~WordRenderJob(){Stop();
#ifdef Q_OS_WIN
        if(job)CloseHandle(job);
#endif
    }
};

#endif
