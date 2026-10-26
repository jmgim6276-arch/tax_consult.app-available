(async function () {
    'use strict';
    const delay = ms => new Promise(resolve => setTimeout(resolve, ms));
    const finish = value => {
        const encoded = btoa(Array.from(new TextEncoder().encode(JSON.stringify(value)), c => String.fromCharCode(c)).join(''));
        document.open();document.write('<!doctype html><html><head><meta charset="utf-8"></head><body><pre id="report-word-result">'+encoded+'</pre></body></html>');document.close();
    };
    try {
        for(let elapsed=0;document.documentElement.dataset.integratedReportReady!=='true';elapsed+=100){
            if(elapsed>=12000)throw new Error('报告内容或标题尚未就绪');
            await delay(100);
        }
        const chapters=Array.from(document.querySelectorAll('section.chapter'));
        if(!chapters.length||chapters.length>8)throw new Error('报告章节结构无效');
        let totalCells=0,totalImages=0,totalText=0;
        const consumed=new WeakSet();
        function consumeTree(node){
            const walker=node.ownerDocument.createTreeWalker(node,NodeFilter.SHOW_TEXT);
            while(walker.nextNode())consumed.add(walker.currentNode);
        }
        const snapshot={schemaVersion:1,cover:{company:document.querySelector('.cover .company').innerText,fields:Array.from(document.querySelectorAll('.cover dl>div')).map(n=>({label:n.querySelector('dt').innerText,value:n.querySelector('dd').innerText})),note:document.querySelector('.cover-foot').innerText},sections:[],audit:{charts:[],tables:0,cells:0,fonts:[]}};
        function color(style){
            const m=style.color.match(/\d+/g);if(!m||m.length<3)return '17212B';
            const rgb=m.slice(0,3).map(Number);return rgb.every(c=>c>205)?'17212B':rgb.map(c=>c.toString(16).padStart(2,'0')).join('');
        }
        function icon(node){
            if(node.nodeType!==1)return false;
            const style=node.ownerDocument.defaultView.getComputedStyle(node);
            return /Font Awesome|FontAwesome/i.test(style.fontFamily)||node.getAttribute('aria-hidden')==='true'&&node.tagName.toLowerCase()==='svg';
        }
        function hidden(node){
            if(node.nodeType!==1)return false;
            const style=node.ownerDocument.defaultView.getComputedStyle(node);
            return style.display==='none'||style.visibility==='hidden'||style.visibility==='collapse';
        }
        function runs(node){
            const result=[];
            function visit(n){
                if(n.nodeType===3){
                    consumed.add(n);
                    const style=n.ownerDocument.defaultView.getComputedStyle(n.parentElement);
                    let text=n.textContent;
                    if(!/pre|break-spaces/.test(style.whiteSpace))text=text.replace(/\s+/g,' ');
                    if(!text)return;
                    const format={text,bold:Number(style.fontWeight)>=600,italic:style.fontStyle==='italic',color:color(style)};
                    const previous=result[result.length-1];
                    if(previous&&previous.bold===format.bold&&previous.italic===format.italic&&previous.color===format.color)previous.text+=text;
                    else result.push(format);
                }else if(n.nodeType===1&&!hidden(n)&&!icon(n)&&!n.classList.contains('report-heading-number')){
                    if(n.tagName==='BR')result.push({text:'\n'});
                    else Array.from(n.childNodes).forEach(visit);
                }
            }
            visit(node);return result;
        }
        function cleanRuns(values){
            while(values.length&&!values[0].text.trim())values.shift();
            while(values.length&&!values[values.length-1].text.trim())values.pop();
            if(values.length){values[0].text=values[0].text.replace(/^\s+/,'');values[values.length-1].text=values[values.length-1].text.replace(/\s+$/,'');}
            return values;
        }
        for(const chapter of chapters){
            const key=chapter.dataset.reportKey,frame=chapter.querySelector('iframe'),doc=frame?frame.contentDocument:null;
            const rawTitle=chapter.querySelector('.chapter-head h2').innerText;
            const title=rawTitle.replace(/^[一二三四五六七八九十]+、\s*/,'');
            const number=rawTitle.slice(0,rawTitle.length-title.length);
            const section={id:key,title,number,status:chapter.dataset.status,context:chapter.querySelector('.context').innerText,blocks:[]};
            snapshot.sections.push(section);
            if(!doc){section.blocks.push({kind:'paragraph',text:chapter.querySelector('.notice').innerText});continue;}
            if(doc.querySelectorAll('td,th').length+totalCells>100000)throw new Error('Word表格超过10万格，未截断资料');
            doc.querySelectorAll('details').forEach(n=>n.open=true);
            await doc.fonts.ready;await delay(600);
            const win=frame.contentWindow,images=new Map();
            const chartRoots=Array.from(doc.querySelectorAll('[_echarts_instance_]'));
            for(const root of chartRoots){
                const chart=win.echarts&&win.echarts.getInstanceByDom(root);
                if(!chart||chart.getWidth()<=0||chart.getHeight()<=0)throw new Error('图形尚未就绪');
                const url=chart.getDataURL({type:'png',pixelRatio:3});
                const block={kind:'image',png:url.split(',')[1],alt:root.getAttribute('aria-label')||'',chartId:root.id,engine:'echarts'};
                images.set(root,block);snapshot.audit.charts.push({section:key,id:root.id,engine:'echarts',width:chart.getWidth(),height:chart.getHeight(),option:chart.getOption()});
            }
            const instances=win.Chart&&win.Chart.instances?Object.values(win.Chart.instances):[];
            for(const chart of instances){
                if(!chart.canvas||chart.width<=0||chart.height<=0)throw new Error('图形画布尚未就绪');
                // Render the same data at the final document resolution.
                chart.options.animation=false;chart.options.devicePixelRatio=3;chart.resize();chart.update('none');
                images.set(chart.canvas,{kind:'image',png:chart.toBase64Image('image/png').split(',')[1],alt:'',chartId:chart.canvas.id,engine:'chartjs'});
                snapshot.audit.charts.push({section:key,id:chart.canvas.id,engine:'chartjs',width:chart.width,height:chart.height,data:chart.data});
            }
            await delay(300);
            for(const canvas of doc.querySelectorAll('canvas')){
                if(images.has(canvas)||chartRoots.some(root=>root.contains(canvas)))continue;
                if(hidden(canvas))continue;
                throw new Error('发现未识别的可见图形画布，未输出缺图报告');
            }
            const outline=(window.integratedReportOutline||[]).find(n=>n.key===key);
            const headingMap=new Map();
            (outline?outline.headings:[]).forEach(h=>{const anchor=doc.getElementById(h.anchor);if(anchor)headingMap.set(anchor.parentElement,h);});
            function add(block){
                if(block.kind==='paragraph'&&!block.text.trim())return;
                if(block.kind==='image'&&++totalImages>200)throw new Error('Word图形超过200幅');
                totalText+=(block.text||'').length;if(totalText>4000000)throw new Error('Word文字超过支持范围');
                section.blocks.push(block);
            }
            function table(node){
                if(node.querySelector('table'))throw new Error('报告含嵌套表格，当前Word未能完整转换');
                const grid=[];
                Array.from(node.rows).forEach((row,r)=>{
                    grid[r]=grid[r]||[];let c=0;
                    Array.from(row.cells).forEach(cell=>{
                        while(grid[r][c])c++;
                        const rs=Math.max(1,cell.rowSpan),cs=Math.max(1,cell.colSpan);
                        if(rs>100000||cs>513||c+cs>513)throw new Error('Word表格跨度超过支持范围');
                        const text=cell.innerText.replace(/\r\n/g,'\n');
                        for(let y=r;y<r+rs;y++)for(let x=c;x<c+cs;x++){
                            grid[y]=grid[y]||[];if(grid[y][x])throw new Error('Word表格合并范围冲突');
                            grid[y][x]={text:y===r&&x===c?text:'',header:cell.tagName==='TH'};
                        }
                        c+=cs;
                    });
                });
                const columns=Math.max(0,...grid.map(row=>row.length));totalCells+=columns*grid.length;
                if(totalCells>100000)throw new Error('Word表格超过10万格，未截断数据');
                grid.forEach(row=>{for(let i=0;i<columns;i++)if(!row[i])row[i]={text:''};});
                snapshot.audit.tables++;add({kind:'table',rows:grid});
            }
            const blockTags=new Set(['DIV','P','LI','SECTION','ARTICLE','MAIN','HEADER','FOOTER','DETAILS','SUMMARY','DL','DT','DD','UL','OL','FIGURE','FIGCAPTION','PRE','TABLE','H1','H2','H3','H4','H5','H6','HR']);
            function walk(node){
                if(node.nodeType!==1)return;
                if(hidden(node)||icon(node)||['SCRIPT','STYLE','LINK','META','NOSCRIPT','TEMPLATE'].includes(node.tagName))return;
                if(images.has(node)){consumeTree(node);add(images.get(node));return;}
                if(node.tagName==='TABLE'){consumeTree(node);table(node);return;}
                if(headingMap.has(node)){
                    consumeTree(node);
                    const h=headingMap.get(node);add({kind:'heading',level:h.level,text:h.title,number:h.number,anchor:h.anchor});return;
                }
                if(node.tagName==='IMG'||node.tagName==='IFRAME'||node.tagName==='OBJECT'||node.tagName==='VIDEO'||node.tagName==='SVG'&&node.getBoundingClientRect().width>48&&node.getBoundingClientRect().height>48)throw new Error('报告含尚未转换的图像或媒体，未输出不完整报告');
                let pending=[];
                function flush(){const values=cleanRuns(pending);if(values.length)add({kind:'paragraph',text:values.map(r=>r.text).join(''),runs:values});pending=[];}
                for(const child of node.childNodes){
                    if(child.nodeType===3){
                        consumed.add(child);
                        if(child.textContent.trim())pending.push({text:child.textContent.replace(/\s+/g,' ')});
                    }else if(child.nodeType===1){
                        if(blockTags.has(child.tagName)||images.has(child)||headingMap.has(child)||child.querySelector('table,canvas,[_echarts_instance_],img,iframe,object,video,h1,h2,h3,h4,h5,h6')){flush();walk(child);}
                        else if(!hidden(child)&&!icon(child))pending.push(...runs(child));
                    }
                }flush();
            }
            walk(doc.body);
            let visibleTextNodes=0;
            const textWalker=doc.createTreeWalker(doc.body,NodeFilter.SHOW_TEXT);
            while(textWalker.nextNode()){
                const node=textWalker.currentNode;if(!node.textContent.trim())continue;
                let excluded=false;
                for(let parent=node.parentElement;parent;parent=parent.parentElement){
                    if(hidden(parent)||icon(parent)||['SCRIPT','STYLE','NOSCRIPT','TEMPLATE'].includes(parent.tagName)||parent.classList.contains('report-heading-number')){excluded=true;break;}
                }
                if(excluded)continue;
                visibleTextNodes++;
                if(!consumed.has(node))throw new Error('检测到尚未转换的可见文字，未输出不完整报告');
            }
            snapshot.audit.visibleTextNodes=(snapshot.audit.visibleTextNodes||0)+visibleTextNodes;
            snapshot.audit.fonts.push({section:key,status:doc.fonts.status});
        }
        snapshot.audit.cells=totalCells;snapshot.audit.images=totalImages;
        finish({status:'ok',snapshot});
    }catch(error){finish({status:'error',message:String(error.message||error)});}
})();
