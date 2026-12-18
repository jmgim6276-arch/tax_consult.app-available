(async function () {
    'use strict';
    const delay = ms => new Promise(resolve => setTimeout(resolve, ms));
    // The outer process accepts only these predefined reasons; the display message
    // must never determine retry policy or be copied into diagnostics.
    const rejectSnapshot = (reason, message) => { throw Object.assign(new Error(message), {wordReason: reason}); };
    const finish = value => {
        if (window.scmWordBinary) {
            // Each PNG stays a Blob from the renderer until the native worker
            // reads that numbered part. No image data or report text goes to CDP.
            const images = [];
            for (const section of value.snapshot?.sections || []) {
                for (const block of section.blocks) {
                    if (block.kind !== 'image') continue;
                    if (!block.png || !block.png.size || block.png.size > 18 * 1024 * 1024) rejectSnapshot('image_limit','图形超限');
                    block.pngPart = images.push(block.png) - 1;
                    delete block.png;
                }
            }
            const json = new TextEncoder().encode(JSON.stringify(value));
            const uint = n => { const b = new ArrayBuffer(4); new DataView(b).setUint32(0,n,true); return b; };
            const parts = ['SCMWP14\0', uint(json.length), uint(images.length), json];
            for (const png of images) parts.push(uint(png.size), png);
            const file = new Blob(parts, {type:'application/octet-stream'});
            if (json.length>64*1024*1024 || file.size>128*1024*1024) rejectSnapshot('body_limit','快照超限');
            const target = document.createElement('a'); target.download='word-parts.dat';
            target.href=URL.createObjectURL(file); document.body.appendChild(target); target.click();
            return;
        }
        const bytes = new TextEncoder().encode(JSON.stringify(value));
        let encoded;
        if (typeof bytes.toBase64 === 'function') {
            encoded = bytes.toBase64();
        } else {
            // Edge 120 supports typed arrays and btoa. Multiples of three keep
            // padding in the last chunk only and bound the argument list.
            const chunk = 3 * 8192;
            const parts = [];
            for (let i = 0; i < bytes.length; i += chunk) {
                parts.push(btoa(String.fromCharCode(...bytes.subarray(i, i + chunk))));
            }
            encoded = parts.join('');
        }
        document.open();document.write('<!doctype html><html><head><meta charset="utf-8"></head><body><pre id="report-word-result">'+encoded+'</pre></body></html>');document.close();
    };
    try {
        // Native-only appendices can finish without any iframe await. Wait for
        // parsing to finish before document.open() replaces the result document.
        if(document.readyState==='loading')await new Promise(resolve=>document.addEventListener('DOMContentLoaded',resolve,{once:true}));
        for(let elapsed=0;document.documentElement.dataset.integratedReportReady!=='true';elapsed+=100){
            if(elapsed>=12000)throw new Error('报告内容或标题尚未就绪');
            await delay(100);
        }
        const chapters=Array.from(document.querySelectorAll('section.chapter'));
        if(!chapters.length)rejectSnapshot('snapshot_schema','报告章节结构无效');
        if(chapters.length>9)rejectSnapshot('section_limit','报告章节结构无效');
        if(!document.querySelector('.cover .company')||!document.querySelector('.cover-foot'))
            rejectSnapshot('template_missing','报告封面模板不完整');
        let totalCells=0,totalImages=0,totalText=0;
        const consumed=new WeakSet();
        function consumeTree(node){
            const walker=node.ownerDocument.createTreeWalker(node,NodeFilter.SHOW_TEXT);
            while(walker.nextNode())consumed.add(walker.currentNode);
        }
        const snapshot={schemaVersion:1,cover:{title:document.querySelector('.cover h1')?.innerText,subtitle:document.querySelector('.cover .subtitle')?.innerText,company:document.querySelector('.cover .company').innerText,fields:Array.from(document.querySelectorAll('.cover dl>div')).map(n=>({label:n.querySelector('dt').innerText,value:n.querySelector('dd').innerText})),note:document.querySelector('.cover-foot').innerText},globalContext:document.querySelector('main>.context')?.innerText||'',documentNotes:Array.from(document.querySelectorAll('body>footer>p')).map(n=>n.innerText),sections:[],audit:{charts:[],tables:0,cells:0,fonts:[],presentationMarkers:0,rangeRows:0}};
        snapshot.audit.listRows=0;
        snapshot.audit.visuals=[];snapshot.audit.metrics=[];
        const normalizedMarkers=new WeakSet();
        function numericBadge(node){
            if(node.nodeType!==1||!/^\d{1,2}$/.test(node.textContent.trim())||Number(node.textContent.trim())<1||!['rounded-full','step-number','step-icon'].some(c=>node.classList.contains(c)))return false;
            const box=node.getBoundingClientRect();
            return box.width>0&&box.width<=48&&box.height<=48;
        }
        function presentationBadge(node){
            if(!numericBadge(node))return false;
            const next=node.nextElementSibling,heading='h1,h2,h3,h4,h5,h6';
            return !!(node.closest(heading)||next?.matches(heading)||next?.querySelector(heading));
        }
        function consumeBadge(node){consumeTree(node);if(!normalizedMarkers.has(node)){normalizedMarkers.add(node);snapshot.audit.presentationMarkers++;}}
        function headingTitle(text,key){
            if(key==='appendix')return text;
            return text.replace(/^\s*\d{1,2}(?:\.\d{1,2})+(?:[、.．]\s*|\s+(?=分配|[^\d\s年月日元万亿%％倍分/]))/,'');
        }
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
                if(n.nodeType===1&&presentationBadge(n)){consumeBadge(n);return;}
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
            const section={id:key,title,number,status:chapter.dataset.status,statusLabel:chapter.querySelector('.chapter-head>span')?.innerText||'',notice:chapter.querySelector('.notice')?.innerText||'',context:chapter.querySelector('.context').innerText,blocks:[]};
            snapshot.sections.push(section);
            if(!doc)continue;
            if(doc.querySelectorAll('td,th').length+totalCells>100000)rejectSnapshot('table_limit','Word表格超过10万格，未截断资料');
            doc.querySelectorAll('details').forEach(n=>n.open=true);
            await doc.fonts.ready;
            const win=frame.contentWindow,images=new Map();
            // Encode at most three canvases concurrently. Keep layout and the
            // order of the final image blocks identical to the document.
            const pending=[];
            function encode(block,canvas) {
                pending.push(window.integratedWordVisuals.blob(canvas)
                    .then(blob=>{block.png=blob;return true;},()=>false));
            }
            async function completeImages(){
                const result=await Promise.all(pending.splice(0));
                if(result.includes(false))throw new Error('无法生成图形');
            }
            const chartRoots=Array.from(doc.querySelectorAll('[_echarts_instance_]'));
            for(const root of chartRoots){
                const chart=win.echarts&&win.echarts.getInstanceByDom(root);
                if(!chart||chart.getWidth()<=0||chart.getHeight()<=0)throw new Error('图形尚未就绪');
                const hasCloud=chart.getModel().getSeriesByType('wordCloud').length>0;
                if(hasCloud){
                    // The word-cloud plug-in clears its view on setOption. With layout
                    // animation off it draws the entire list in one deferred task.
                    const series=chart.getModel().getSeries().map(s=>
                        s.subType==='wordCloud'?{layoutAnimation:false}:{});
                    chart.setOption({animation:false,series}, {lazyUpdate:false,silent:true});
                    await new Promise(resolve=>win.setTimeout(resolve,0));
                }else chart.setOption({animation:false}, {lazyUpdate:false,silent:true});
                chart.getZr().flush();
                const block={kind:'image',alt:root.getAttribute('aria-label')||'',chartId:root.id,engine:'echarts'};
                const plot=window.integratedWordVisuals.plot(chart,win.echarts);
                if(window.scmWordBinary){
                    encode(block,plot);
                    if(pending.length===3)await completeImages();
                }else block.png=plot.toDataURL('image/png').split(',')[1];
                images.set(root,block);snapshot.audit.charts.push({section:key,id:root.id,engine:'echarts',width:chart.getWidth(),height:chart.getHeight(),option:chart.getOption()});
            }
            const instances=win.Chart&&win.Chart.instances?Object.values(win.Chart.instances):[];
            for(const previous of instances){
                if(!previous.canvas||previous.width<=0||previous.height<=0)throw new Error('图形画布尚未就绪');
                // A running Chart.js animation can repaint its partial arc even after update('none').
                // Recreate the chart from its source config in this offline export document.
                const canvas=previous.canvas, width=previous.width, height=previous.height;
                const fixed={type:previous.config.type,data:previous.config.data,plugins:previous.config.plugins,
                    options:{...previous.config.options,animation:false,animations:false,responsive:false,devicePixelRatio:2}};
                previous.stop();previous.destroy();
                canvas.width=width;canvas.height=height;
                canvas.style.width=width+'px';canvas.style.height=height+'px';
                const chart=new win.Chart(canvas,fixed);
                if(canvas.id==='overallScoreChart'){
                    const values=chart.data.datasets[0].data.map(Number), total=values.reduce((sum,v)=>sum+v,0);
                    const arc=chart.getDatasetMeta(0).data[0], sweep=arc ? arc.endAngle-arc.startAngle : NaN;
                    if(!arc || !Number.isFinite(total) || total<=0 || !Number.isFinite(sweep) ||
                            Math.abs(sweep/(2*Math.PI)-values[0]/total)>0.01 || arc.outerRadius<Math.min(width,height)*0.35)
                        throw new Error('评分环图尚未达到实际得分，未输出不完整图形');
                }
                const block={kind:'image',alt:'',chartId:canvas.id,engine:'chartjs'};
                if(window.scmWordBinary){encode(block,canvas);if(pending.length===3)await completeImages();}
                else block.png=chart.toBase64Image('image/png').split(',')[1];
                images.set(canvas,block);
                snapshot.audit.charts.push({section:key,id:canvas.id,engine:'chartjs',width:chart.width,height:chart.height,data:chart.data});
            }
            if(pending.length)await completeImages();
            for(const canvas of doc.querySelectorAll('canvas')){
                if(images.has(canvas)||chartRoots.some(root=>root.contains(canvas)))continue;
                if(hidden(canvas))continue;
                throw new Error('发现未识别的可见图形画布，未输出缺图报告');
            }
            const outline=(window.integratedReportOutline||[]).find(n=>n.key===key);
            const headingMap=new Map();
            (outline?outline.headings:[]).forEach(h=>{const anchor=doc.getElementById(h.anchor);if(anchor)headingMap.set(anchor.parentElement,h);});
            const visualHeadings=new Map();
            if(key==='health'){
                const ring=doc.getElementById('overallScoreChart');
                if(ring){
                    const wrapper=ring.parentElement;
                    if(wrapper.querySelectorAll('canvas').length!==1||!Array.from(wrapper.children).some(n=>n!==ring&&n.innerText.trim()))throw new Error('评分环图结构无法完整转换');
                    const captured=await window.integratedWordVisuals.capture(wrapper);
                    const block={kind:'image',png:captured.png,alt:'',chartId:'overallScoreChartComposite',engine:'dom',visualRole:'health-ring',sourceText:captured.text};
                    images.set(wrapper,block);snapshot.audit.visuals.push({section:key,id:block.chartId,role:block.visualRole,text:captured.text,width:captured.width,height:captured.height});
                }
                let index=0;
                for(const bar of doc.querySelectorAll('.progress-bar')){
                    const card=bar.parentElement,heading=card.querySelector('h4'),line=card.firstElementChild;
                    if(!heading||!line.contains(heading)||heading.parentElement===line)throw new Error('详细评分条结构无法完整转换');
                    const captured=await window.integratedWordVisuals.capture(card,{omit:heading.parentElement,align:line});
                    const block={kind:'image',png:captured.png,alt:'',chartId:'health-score-bar-'+(++index),engine:'dom',visualRole:'score-bar',sourceText:captured.text};
                    images.set(card,block);visualHeadings.set(card,heading);
                    const fill=bar.querySelector('.progress-value');
                    snapshot.audit.visuals.push({section:key,id:block.chartId,role:block.visualRole,text:captured.text,width:captured.width,height:captured.height,barWidth:bar.getBoundingClientRect().width,fillWidth:fill?fill.getBoundingClientRect().width:0});
                }
            }
            function add(block){
                if(block.kind==='paragraph'&&!block.text.trim())return;
                if(block.kind==='paragraph'&&['financial','tax'].includes(key)&&/^(?:财务状况分析报告|税务风险评估报告)\s*©\s*\d{4}(?:\s*[|｜].*)?$/.test(block.text.trim()))block.role='closing';
                // Preserve source labels and ordinals; bind them to what they introduce.
                if(block.kind==='paragraph'&&key==='closure'&&block.text.length<=120&&(/^场景\d+$/.test(block.text.trim())||/^[①-⑳]\s/.test(block.text.trim())))block.role='lead-in';
                if(block.kind==='image'&&++totalImages>200)rejectSnapshot('image_limit','Word图形超过200幅');
                totalText+=(block.text||'').length;if(totalText>4000000)rejectSnapshot('body_limit','Word文字超过支持范围');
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
                        if(rs>100000||cs>513||c+cs>513)rejectSnapshot('table_limit','Word表格跨度超过支持范围');
                        const text=cell.innerText.replace(/\r\n/g,'\n');
                        for(let y=r;y<r+rs;y++)for(let x=c;x<c+cs;x++){
                            grid[y]=grid[y]||[];if(grid[y][x])throw new Error('Word表格合并范围冲突');
                            grid[y][x]={text:y===r&&x===c?text:'',header:cell.tagName==='TH'};
                        }
                        c+=cs;
                    });
                });
                const columns=Math.max(0,...grid.map(row=>row.length));totalCells+=columns*grid.length;
                if(totalCells>100000)rejectSnapshot('table_limit','Word表格超过10万格，未截断数据');
                grid.forEach(row=>{for(let i=0;i<columns;i++)if(!row[i])row[i]={text:''};});
                snapshot.audit.tables++;add({kind:'table',rows:grid});
            }
            const blockTags=new Set(['DIV','P','LI','SECTION','ARTICLE','MAIN','HEADER','FOOTER','DETAILS','SUMMARY','DL','DT','DD','UL','OL','FIGURE','FIGCAPTION','PRE','TABLE','H1','H2','H3','H4','H5','H6','HR']);
            function walk(node){
                if(node.nodeType===1&&key==='exchange'&&node.hasAttribute('data-exchange-field')){
                    consumeTree(node);add({kind:'table',writingArea:true,rows:[[{text:node.innerText||''}]]});return;
                }
                if(node.nodeType!==1)return;
                if(hidden(node)||icon(node)||['SCRIPT','STYLE','LINK','META','NOSCRIPT','TEMPLATE'].includes(node.tagName))return;
                if(presentationBadge(node)){consumeBadge(node);return;}
                if(images.has(node)){
                    const heading=visualHeadings.get(node);
                    if(heading){const h=headingMap.get(heading);if(!h)throw new Error('评分条标题未进入编号体系');add({kind:'heading',level:h.level,text:headingTitle(cleanRuns(runs(heading)).map(r=>r.text).join(''),key),number:h.number,anchor:h.anchor});}
                    consumeTree(node);add(images.get(node));return;
                }
                if(node.tagName==='TABLE'){consumeTree(node);table(node);return;}
                if(key==='financial'&&node.classList.contains('data-card')){
                    const parts=Array.from(node.children);
                    if(parts.length>=2&&parts.length<=3&&parts[1].tagName==='P'&&['SPAN','STRONG'].includes(parts[0].tagName)&&(!parts[2]||parts[2].tagName==='SMALL')){
                        const label=cleanRuns(runs(parts[1])),value=cleanRuns(runs(parts[0])),comparison=parts[2]?cleanRuns(runs(parts[2])):[];
                        const values=[...label,{text:'：'},...value];if(comparison.length)values.push({text:'，'},...comparison);
                        consumeTree(node);add({kind:'paragraph',text:values.map(r=>r.text).join(''),runs:values,role:'metric'});
                        snapshot.audit.metrics.push({section:key,label:label.map(r=>r.text).join(''),value:value.map(r=>r.text).join(''),comparison:comparison.map(r=>r.text).join('')});return;
                    }
                }
                if(key==='financial'&&node.classList.contains('header')&&node.querySelector('.report-title')&&!node.querySelector('h1,h2,h3,h4,h5,h6')&&!Array.from(node.childNodes).some(n=>n.nodeType===3&&n.textContent.trim())){
                    const values=[];Array.from(node.children).forEach(part=>{const text=cleanRuns(runs(part));if(text.length){if(values.length)values.push({text:' · '});values.push(...text);}});
                    consumeTree(node);add({kind:'paragraph',text:values.map(r=>r.text).join(''),runs:values,role:'report-header'});return;
                }
                if(headingMap.has(node)){
                    consumeTree(node);
                    const h=headingMap.get(node);const text=cleanRuns(runs(node)).map(r=>r.text).join('');add({kind:'heading',level:h.level,text:headingTitle(text,key),number:h.number,anchor:h.anchor});return;
                }
                // Original financial subheadings are bold paragraphs, not H tags.
                // Their legacy counters become native level-four (and deeper) headings.
                const legacy=key==='financial'&&node.tagName==='P'&&node.firstElementChild&&['B','STRONG'].includes(node.firstElementChild.tagName)?node.textContent.trim().match(/^(\d+(?:\.\d+){2,})[、.．]\s*(.+)$/):null;
                if(legacy){consumeTree(node);add({kind:'heading',level:legacy[1].split('.').length+1,text:legacy[2],anchor:''});return;}
                const parts=Array.from(node.children);
                // List badges can stretch with their flex row; their rendered
                // dimensions do not determine their ordinal meaning.
                const listMarker=parts[0]&&parts[0].tagName==='SPAN'&&/^[1-9]\d?$/.test(parts[0].textContent.trim())&&['rounded-full','step-number','step-icon'].some(c=>parts[0].classList.contains(c));
                if(node.tagName==='LI'&&parts.length===2&&listMarker&&parts[1].tagName==='P'&&!parts[1].querySelector('table,canvas,img,h1,h2,h3,h4,h5,h6')){
                    const values=[{text:parts[0].textContent.trim()+'. '},...cleanRuns(runs(parts[1]))];
                    consumeTree(node);snapshot.audit.listRows++;add({kind:'paragraph',text:values.map(r=>r.text).join(''),runs:values,role:'list-item'});return;
                }
                if(parts.length===3&&parts[0].textContent.trim()==='0%'&&parts[2].textContent.trim()==='100%'&&/行业范围\s*[:：]/.test(parts[1].textContent)){
                    const values=[];parts.forEach((part,index)=>{if(index)values.push({text:' | '});values.push(...cleanRuns(runs(part)));});
                    consumeTree(node);snapshot.audit.rangeRows++;add({kind:'paragraph',text:values.map(r=>r.text).join(''),runs:values});return;
                }
                if(node.tagName==='IMG'||node.tagName==='IFRAME'||node.tagName==='OBJECT'||node.tagName==='VIDEO'||node.tagName==='SVG'&&node.getBoundingClientRect().width>48&&node.getBoundingClientRect().height>48)throw new Error('报告含尚未转换的图像或媒体，未输出不完整报告');
                let pending=[];
                let paragraphRole=node.closest('footer,.footer')?'closing':'';
                const parent=node.parentElement;
                if(key==='health'&&node.tagName==='DIV'&&parent?.classList.contains('flex-col')&&parent.children.length===2&&parent.firstElementChild===node&&node.nextElementSibling.tagName==='P'&&node.querySelector('span.font-medium')&&!node.querySelector('h1,h2,h3,h4,h5,h6'))paragraphRole='lead-in';
                if(key==='tax'&&node.tagName==='P'&&parent?.classList.contains('stat-card')&&Array.from(parent.children).every(n=>n.tagName==='P')&&node.nextElementSibling)paragraphRole='lead-in';
                function flush(){const values=cleanRuns(pending);if(values.length)add({kind:'paragraph',text:values.map(r=>r.text).join(''),runs:values,role:paragraphRole});pending=[];}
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
        document.querySelectorAll('.cover h1,.cover .subtitle,.cover .company,.cover dl dt,.cover dl dd,.cover-foot,main>.context,.chapter-head>h2,.chapter-head>span,.chapter>.context,.chapter>.notice,body>footer>p').forEach(consumeTree);
        const rootWalker=document.createTreeWalker(document.body,NodeFilter.SHOW_TEXT);let rootTextNodes=0;
        while(rootWalker.nextNode()){
            const node=rootWalker.currentNode;if(!node.textContent.trim())continue;
            let excluded=false;
            for(let parent=node.parentElement;parent;parent=parent.parentElement){
                if(hidden(parent)||icon(parent)||['SCRIPT','STYLE','NOSCRIPT','TEMPLATE'].includes(parent.tagName)||parent.matches('nav.toc,footer details,.chapter-head>a,.report-actions')){excluded=true;break;}
            }
            if(excluded)continue;
            rootTextNodes++;if(!consumed.has(node))throw new Error('外层报告包含尚未转换的可见文字，未输出不完整报告');
        }
        snapshot.audit.rootTextNodes=rootTextNodes;
        finish({status:'ok',snapshot});
    }catch(error){finish({status:'error',reason:error?.wordReason,message:String(error?.message||error)});}
})();
