"""Recover %s-only original narratives without printf's unchecked pointer formatting."""
import re

HELPER='''static QString OriginalText(const QString& pattern,std::initializer_list<QString> args){
    QString out;int position=0;
    for(const QString& value:args){int next=pattern.indexOf("%s",position);Q_ASSERT(next>=0);out+=pattern.mid(position,next-position)+value;position=next+2;}
    return out+pattern.mid(position);
}
'''

def replace(text):
    pattern=r'(\w+)\.sprintf\(((?:"(?:\\.|[^"\\])*"\s*)+),\s*(.*?)\);'
    def convert(m):
        target,format,args=m.groups()
        if '%s' not in format or re.search(r'%(?:[-+ #0]*\d*(?:\.\d+)?)?[diuoxXfFeEgGc]',format):return m.group()
        parts=[];begin=0;depth=0
        for i,ch in enumerate(args):
            depth+=(ch in '([{')-(ch in ')]}')
            if ch==',' and depth==0:parts.append(args[begin:i].strip());begin=i+1
        parts.append(args[begin:].strip())
        assert len(parts)>=format.count('%s'),(format,parts)
        parts=parts[:format.count('%s')] # printf also ignores unused trailing arguments.
        assert all('.toStdString().c_str()' in p or '"' in p for p in parts),parts
        parts=[p.replace('.toStdString().c_str()', '') for p in parts]
        return target+'=OriginalText(QString::fromUtf8('+format+'),{'+','.join(parts)+'});'
    return re.sub(pattern,convert,text,flags=re.S)
