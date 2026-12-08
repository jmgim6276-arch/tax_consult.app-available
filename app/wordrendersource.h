#ifndef WORDRENDERSOURCE_H
#define WORDRENDERSOURCE_H
#include <QFile>
#include <QRegularExpression>
#include <QVector>
#include <QHash>
#include <QCryptographicHash>
#include <QUuid>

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
struct SourceAttribute { int name=-1, begin=-1, end=-1; };
int InlineFrameEnd(const QString& html,int pos,SourceAttribute& source) {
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
            source.name=begin;
        }
        while(pos<html.size()&&html.at(pos).isSpace())++pos;
        if(pos==html.size()||html.at(pos++)!='=')return -1;
        while(pos<html.size()&&html.at(pos).isSpace())++pos;
        if(pos==html.size()||(html.at(pos)!='"'&&html.at(pos)!='\''))return -1;
        const QChar quote=html.at(pos++);
        const int closing=html.indexOf(quote,pos);
        if(closing<0)return -1;
        if(source.name==begin){source.begin=pos;source.end=closing;}
        pos=closing+1;
    }
    return -1;
}
struct SourceEdit { int start, end; QByteArray replacement; };
struct FrameAssets {
    struct Asset { QByteArray mime, base64; int originalBegin; };
    QVector<Asset> unique;
    QMultiHash<int,int> byLength;

    static QByteArray wordStyles(const QByteArray& css) {
        // The three bundled Font Awesome styles ship duplicate IE/EOT/TTF/SVG fallbacks.
        // Retain each face, weight, range and its original Chromium-selected WOFF2.
        const auto hash=QCryptographicHash::hash(css,QCryptographicHash::Sha256).toHex();
        if(hash!="8856c3b19d217dc590dcf8ac277ad35407b2fc9caf599ca42194ad182c5a7f06"
                && hash!="bab736dde45e84c55df82658bc0f34a1ab3b4bbb99a0f3ae147a55ebded3ec0d"
                && hash!="61597e727795656a2f570f018fc1e96adeea5117c92f7648644a0629f3cdc5c1")return css;
        QByteArray result;
        int copied=0;
        for(int at=0;(at=css.indexOf("@font-face{",at))>=0;){
            const int close=css.indexOf('}',at);
            if(close<0)return css;
            const int src=css.indexOf("src:url(",at);
            if(src<0||src>=close)return css;
            int fmt=css.indexOf("format(\"woff2\")",src);
            if(fmt<0 || fmt>=close)fmt=css.indexOf("format('woff2')",src);
            if(fmt<0 || fmt>=close)return css;
            const int start=css.lastIndexOf("url(",fmt), end=fmt+15;
            if(start<src || css.mid(start,80).indexOf(";base64,d09GMg")<0)return css;
            int tail=end;
            while(tail<close && css.mid(tail,5)==",url("){
                const int paren=css.indexOf(')',tail+5), format=css.indexOf("format(",paren);
                if(paren<0||format<paren||format>=close)return css;
                tail=css.indexOf(')',format)+1;
                if(tail<=format||tail>close)return css;
            }
            if(tail!=close && css.at(tail)!=';')return css;
            result.append(css.constData()+copied,src+4-copied);
            result.append(css.constData()+start,end-start);
            copied=tail;at=close+1;
        }
        result.append(css.constData()+copied,css.size()-copied);
        return result;
    }
    QByteArray token = "scmasset"+QUuid::createUuid().toString().mid(1,36).remove('-').toLatin1();

    // Only literal script-src / stylesheet-href attributes inside generated, escaped srcdocs.
    void collect(const QString& html, const SourceAttribute& source, int afterFrame, QVector<SourceEdit>& edits) {
        QVector<SourceEdit> local;
        for (int pos=source.begin; pos<source.end;) {
            const int at=html.indexOf(QLatin1String("=&quot;data:"),pos);
            if(at<0 || at>=source.end)break;
            pos=at+7;
            const bool script=at>=3 && html.midRef(at-3,3)==QLatin1String("src");
            const bool style=at>=4 && html.midRef(at-4,4)==QLatin1String("href");
            if(!script && !style)continue;
            const QByteArray mime=script ? "application/javascript" : "text/css";
            const QString prefix="data:"+QString::fromLatin1(mime)+";base64,";
            if(html.midRef(pos,prefix.size())!=prefix)continue;
            const int begin=pos+prefix.size(), end=html.indexOf(QLatin1String("&quot;"),begin);
            if(end<begin || end>source.end || end-begin<1024 || end-begin>12*1024*1024)continue;
            const int size=end-begin;
            int id=-1;
            for(const int candidate:byLength.values(size)){
                const auto& asset=unique.at(candidate);
                if(asset.mime==mime && html.midRef(asset.originalBegin,size)==html.midRef(begin,size)){id=candidate;break;}
            }
            if(id<0) {
                const auto encoded=html.mid(begin,size).toLatin1();
                const auto decoded=QByteArray::fromBase64(encoded);
                if(decoded.toBase64()!=encoded)continue;
                id=unique.size();byLength.insert(size,id);
                unique.append({mime,style?wordStyles(decoded).toBase64():encoded,begin});
            }
            local.append({pos,end,token+QByteArray::number(id)+";"});
            pos=end;
        }
        if(local.isEmpty())return;
        edits.append({source.name,source.name+6,"data-scm-frame"});
        edits+=local;
        edits.append({afterFrame,afterFrame,"<script>window."+token+"(document.currentScript.previousElementSibling)</script>"});
    }

    bool bootstrap(QFile& file) const {
        if(unique.isEmpty())return true;
        const QByteArray opening="<script>(function(){const u=[];const add=(mime,s)=>{if(Uint8Array.fromBase64){u.push(URL.createObjectURL(new Blob([Uint8Array.fromBase64(s)],{type:mime})));return;}const v=atob(s),a=new Uint8Array(v.length);"
            "for(let i=0;i<v.length;i++)a[i]=v.charCodeAt(i);u.push(URL.createObjectURL(new Blob([a],{type:mime})));};";
        if(file.write(opening)!=opening.size())return false;
        for(const auto& asset:unique) {
            const auto prefix="add('"+asset.mime+"','";
            if(file.write(prefix)!=prefix.size() || file.write(asset.base64)!=asset.base64.size() || file.write("');",3)!=3)return false;
        }
        const auto end="window."+token+"=function(f){const t=f.getAttribute('data-scm-frame');f.removeAttribute('data-scm-frame');"
            "f.srcdoc=t.replace(/"+token+"([0-9]+);/g,(_,i)=>u[Number(i)]);};})();</script>";
        return file.write(end)==end.size();
    }
};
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
    FrameAssets assets;
    QVector<SourceEdit> edits;
    const QRegularExpression frame("<iframe\\b",QRegularExpression::CaseInsensitiveOption);
    const QRegularExpression closing("</iframe\\s*>",QRegularExpression::CaseInsensitiveOption);
    for(int pos=0;;){
        const auto found=frame.match(html,pos);
        if(!found.hasMatch())break;
        SourceAttribute source;
        const int start=found.capturedStart(),end=InlineFrameEnd(html,found.capturedEnd(),source);
        if(end<0){error=QStringLiteral("Word输入包含外部框架资源，未启动转换。");return false;}
        pos=end;
        const auto close=closing.match(html,end);
        if(!close.hasMatch()){error=QStringLiteral("Word章节框架不完整。");return false;}
        if(native&&start>=appendixStart&&end<=appendixEnd){
            if(!close.hasMatch()||close.capturedEnd()>appendixEnd){error=QStringLiteral("Word附件章节无效。");return false;}
            edits.append({start,close.capturedEnd(),{}});
        } else assets.collect(html,source,close.capturedEnd(),edits);
        pos=close.capturedEnd();
    }
    QFile file(path);
    const QByteArray policy="<meta http-equiv=\"Content-Security-Policy\" content=\"default-src 'none'; script-src blob: data: 'unsafe-inline' 'unsafe-eval'; style-src blob: data: 'unsafe-inline'; img-src data:; font-src data:; frame-src 'self' data:; connect-src 'none'\">";
    const QByteArray scripts="<script>"+visuals+"</script><script>"+collector+"</script>";
    bool ok=file.open(QIODevice::WriteOnly)&&WriteUtf8(file,html,0,head+6)&&file.write(policy)==policy.size()&&assets.bootstrap(file);
    int offset=head+6;
    for(const auto& edit:edits){
        if(!ok||edit.start<offset||edit.end>body){ok=false;break;}
        ok=WriteUtf8(file,html,offset,edit.start)&&file.write(edit.replacement)==edit.replacement.size();
        offset=edit.end;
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
