#ifndef WORDRENDERSOURCE_H
#define WORDRENDERSOURCE_H
#include <QFile>
#include <QRegularExpression>
#include <QVector>

namespace {
bool WriteUtf8(QFile& file,const QString& input,int begin,int end) {
    while(begin<end){
        int next=qMin(end,begin+65536);
        if(next<end&&input.at(next-1).isHighSurrogate()&&input.at(next).isLowSurrogate())--next;
        const auto bytes=input.mid(begin,next-begin).toUtf8();
        if(file.write(bytes)!=bytes.size())return false;
        begin=next;
    }
    return true;
}
// Inspect attribute names and delimiters without materializing a chapter-sized srcdoc.
int InlineFrameEnd(const QString& html,int pos) {
    bool inlineSource=false;
    while(pos<html.size()){
        while(pos<html.size()&&html.at(pos).isSpace())++pos;
        if(pos==html.size())return -1;
        if(html.at(pos)=='>')return inlineSource?pos+1:-1;
        const int begin=pos;
        while(pos<html.size()&&(html.at(pos).isLetterOrNumber()||html.at(pos)=='-'||html.at(pos)=='_'||html.at(pos)==':'))++pos;
        if(pos==begin||pos-begin>128)return -1;
        const auto name=html.midRef(begin,pos-begin);
        if(name.compare(QLatin1String("src"),Qt::CaseInsensitive)==0)return -1;
        if(name.compare(QLatin1String("srcdoc"),Qt::CaseInsensitive)==0){
            if(inlineSource)return -1;
            inlineSource=true;
        }
        while(pos<html.size()&&html.at(pos).isSpace())++pos;
        if(pos==html.size()||html.at(pos++)!='=')return -1;
        while(pos<html.size()&&html.at(pos).isSpace())++pos;
        if(pos==html.size()||(html.at(pos)!='"'&&html.at(pos)!='\''))return -1;
        const QChar quote=html.at(pos++);
        const int closing=html.indexOf(quote,pos);
        if(closing<0)return -1;
        pos=closing+1;
    }
    return -1;
}
bool PrepareSource(const QString& path,const QString& html,bool native,const QByteArray& collector,
                   const QByteArray& visuals,QString& error) {
    const int head=html.indexOf("<head>"),body=html.lastIndexOf("</body>");
    if(head<0||body<head+6){error=QStringLiteral("Word输入不是有效的综合报告。");return false;}
    int appendixStart=-1,appendixEnd=-1;
    if(native){
        const QRegularExpression chapter("<section\\b(?=[^>]*\\bdata-report-key=['\"]appendix['\"])[^>]*>",QRegularExpression::CaseInsensitiveOption);
        const auto match=chapter.match(html);
        appendixStart=match.hasMatch()?match.capturedEnd():-1;
        appendixEnd=appendixStart<0?-1:html.indexOf("</section",appendixStart,Qt::CaseInsensitive);
        if(appendixEnd<0){error=QStringLiteral("Word附件章节缺失，未使用HTML转写替代。");return false;}
    }
    QVector<QPair<int,int>> omit;
    const QRegularExpression frame("<iframe\\b",QRegularExpression::CaseInsensitiveOption);
    const QRegularExpression closing("</iframe\\s*>",QRegularExpression::CaseInsensitiveOption);
    for(int pos=0;;){
        const auto found=frame.match(html,pos);
        if(!found.hasMatch())break;
        const int start=found.capturedStart(),end=InlineFrameEnd(html,found.capturedEnd());
        if(end<0){error=QStringLiteral("Word输入包含外部框架资源，未启动转换。");return false;}
        pos=end;
        if(native&&start>=appendixStart&&end<=appendixEnd){
            const auto close=closing.match(html,end);
            if(!close.hasMatch()||close.capturedEnd()>appendixEnd){error=QStringLiteral("Word附件章节无效。");return false;}
            omit.append(qMakePair(start,close.capturedEnd()));
            pos=close.capturedEnd();
        }
    }
    QFile file(path);
    const QByteArray policy="<meta http-equiv=\"Content-Security-Policy\" content=\"default-src 'none'; script-src data: 'unsafe-inline' 'unsafe-eval'; style-src data: 'unsafe-inline'; img-src data:; font-src data:; frame-src 'self' data:; connect-src 'none'\">";
    const QByteArray scripts="<script>"+visuals+"</script><script>"+collector+"</script>";
    bool ok=file.open(QIODevice::WriteOnly)&&WriteUtf8(file,html,0,head+6)&&file.write(policy)==policy.size();
    int offset=head+6;
    for(const auto& range:omit){
        if(!ok||range.first<offset||range.second>body){ok=false;break;}
        ok=WriteUtf8(file,html,offset,range.first);
        offset=range.second;
    }
    ok=ok&&WriteUtf8(file,html,offset,body)&&file.write(scripts)==scripts.size()
            &&WriteUtf8(file,html,body,html.size())&&file.flush();
    if(!ok)error=QStringLiteral("无法写入Word临时内容。");
    return ok;
}
class RenderOutput {
    const QByteArray marker="<pre id=\"report-word-result\">";
    QByteArray tail, payload;
    bool found=false,ended=false;
    qint64 received=0;
public:
    bool Feed(const QByteArray& chunk){
        received+=chunk.size();
        if(received>160LL*1024*1024)return false;
        if(ended)return true;
        QByteArray part=tail+chunk;tail.clear();
        if(!found){
            const int begin=part.indexOf(marker);
            if(begin<0){tail=part.right(marker.size()-1);return true;}
            part.remove(0,begin+marker.size());found=true;
        }
        const QByteArray close="</pre>";
        const int end=part.indexOf(close);
        if(end>=0){payload.append(part.constData(),end);ended=true;}
        else{
            const int retained=qMin(part.size(),close.size()-1);
            payload.append(part.constData(),part.size()-retained);
            tail=part.right(retained);
        }
        return payload.size()<=128*1024*1024;
    }
    bool Decode(QByteArray& bytes){
        if(!ended||payload.isEmpty()||payload.size()%4)return false;
        const int pad=payload.endsWith("==")?2:payload.endsWith('=')?1:0;
        for(int i=0;i<payload.size()-pad;++i){
            const char c=payload.at(i);
            if(!((c>='A'&&c<='Z')||(c>='a'&&c<='z')||(c>='0'&&c<='9')||c=='+'||c=='/'))return false;
        }
        bytes=QByteArray::fromBase64(payload);payload.clear();return !bytes.isEmpty();
    }
};
}
#endif
