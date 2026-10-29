(function () {
    'use strict';
    const chinese = n => {
        const digits = '零一二三四五六七八九';
        if (n < 10) return digits[n];
        if (n < 100) return (n < 20 ? '' : digits[Math.floor(n / 10)]) + '十' + (n % 10 ? digits[n % 10] : '');
        return String(n);
    };
    const trimNumber = text => text.replace(/^\s*(?:[一二三四五六七八九十百]+[、.]|[（(][一二三四五六七八九十百\d]+[）)]|\d+(?:、|\.(?!\d)))\s*/, '');
    const frames = Array.from(document.querySelectorAll('.chapter iframe'));
    const outlines = new Map();
    const toolbarHeight = () => Math.ceil(document.querySelector('.report-actions')?.getBoundingClientRect().height || 0);
    const updateToolbarHeight = () => document.documentElement.style.setProperty('--report-toolbar-height', toolbarHeight() + 'px');
    updateToolbarHeight();window.addEventListener('resize', updateToolbarHeight);
    const toolbar = document.querySelector('.report-actions');
    if (toolbar && 'ResizeObserver' in window) new ResizeObserver(updateToolbarHeight).observe(toolbar);
    function updateToc() {
        frames.forEach(frame => {
            const key = frame.closest('.chapter').dataset.reportKey;
            const list = document.querySelector('[data-toc-children="' + key + '"]');
            if (!list) return;
            list.replaceChildren();
            (outlines.get(key) || []).filter(item => item.level === 2).forEach(item => {
                const li = document.createElement('li');
                const a = document.createElement('a');
                a.textContent = item.number + item.title;
                a.href = '#outline-' + key + '-' + item.index;
                a.addEventListener('click', event => {
                    event.preventDefault();
                    const node = frame.contentDocument.getElementById(item.anchor);
                    if (node) {
                        const top = frame.getBoundingClientRect().top + window.scrollY + node.getBoundingClientRect().top;
                        window.scrollTo({top: top - toolbarHeight() - 16, behavior: matchMedia('(prefers-reduced-motion: reduce)').matches ? 'auto' : 'smooth'});
                        node.focus({preventScroll:true});
                    }
                });
                li.append(a);list.append(li);
            });
        });
        window.integratedReportOutline = frames.map(frame => {
            const key=frame.closest('.chapter').dataset.reportKey;
            return {key,headings:outlines.get(key)||[]};
        });
        document.documentElement.dataset.integratedReportReady = frames.every(f => f.dataset.outlineReady === 'true') ? 'true' : 'loading';
    }
    frames.forEach(frame => {
        function fit() {
            const doc = frame.contentDocument;
            if (!doc || !doc.body) return;
            // Collapse the previous viewport floor before measuring shrinking content.
            frame.style.height = '120px';
            frame.style.height = Math.max(120, doc.body.scrollHeight, doc.documentElement.scrollHeight) + 'px';
        }
        function prepare() {
            const doc = frame.contentDocument;
            if (!doc || !doc.body || !doc.body.childNodes.length || frame.dataset.outlineReady === 'true') return;
            const chapter = frame.closest('.chapter'), key = chapter.dataset.reportKey;
            const duplicateTitles = ['经营优势与亮点', '税务健康度得分', '财务状况分析报告', '税务风险评估报告',
                '进销项分析报告', '发票分析报告', '企业科目建议报告', '股权设计分析报告', '股权结构评估报告'];
            const headings = Array.from(doc.querySelectorAll('h1,h2,h3,h4,h5,h6')).filter(node => {
                if (node.closest('table,header,nav')) return false;
                const title = trimNumber(node.textContent.trim().replace(/\s+/g, ' '));
                if (duplicateTitles.includes(title)) { node.remove();return false; }
                return title && !/^[\d\s.,%/＋+−—-]+(?:元|万元|分|%)?$/.test(title);
            });
            const counters = [0,0,0,0,0,0,0,0], items = [], parents = [];
            headings.forEach((node, index) => {
                const rank = Number(node.tagName.slice(1));
                while(parents.length && parents[parents.length-1].rank >= rank)parents.pop();
                const level = parents.length ? parents[parents.length-1].level+1 : 2;
                parents.push({rank,level});
                counters[level]++;for(let depth=level+1;depth<counters.length;depth++)counters[depth]=0;
                const number = level===2 ? '（'+chinese(counters[level])+'）' : level===3 ? counters[level]+'. ' : '（'+counters.slice(4,level+1).join('.')+'）';
                const title = trimNumber(node.textContent.trim().replace(/\s+/g, ' '));
                const anchor = 'outline-' + key + '-' + index;
                const target = doc.createElement('span');target.id=anchor;target.tabIndex=-1;
                node.prepend(target);
                // Preserve icons and other inline formatting while removing only
                // the old numbering prefix from the first actual text run.
                const walker = doc.createTreeWalker(node, NodeFilter.SHOW_TEXT);
                let textNode;
                while ((textNode=walker.nextNode())) {
                    if(textNode.textContent.trim()){textNode.textContent=trimNumber(textNode.textContent);break;}
                }
                const prefix=doc.createElement('span');prefix.className='report-heading-number';prefix.textContent=number;
                node.prepend(prefix);node.dataset.reportLevel=String(level);
                items.push({index,anchor,level,number,title});
            });
            outlines.set(key,items);frame.dataset.outlineReady='true';
            fit();updateToc();
            // Finite retries cover asynchronous chart/font sizing without a
            // resize-observer loop that repeatedly changes the iframe viewport.
            [250,1000,3000].forEach(delay => setTimeout(fit,delay));
            doc.querySelectorAll('details').forEach(node=>node.addEventListener('toggle',fit));
            if(key==='exchange')doc.addEventListener('input',fit);
        }
        frame.addEventListener('load',prepare);
        window.addEventListener('resize',fit);
        window.addEventListener('beforeprint',fit);
        // An iframe is a single replaced box to the print formatter. Print the
        // appendix's original table DOM in the outer document so rows can flow
        // onto named landscape pages and thead can repeat on every page.
        const chapter=frame.closest('.chapter');
        if(chapter.dataset.reportKey==='appendix'){
            let printCopy=null;
            window.addEventListener('beforeprint',()=>{
                if(printCopy)printCopy.remove();
                const doc=frame.contentDocument;if(!doc||!doc.body)return;
                printCopy=document.createElement('div');printCopy.className='report-print-appendix';
                for(const child of doc.body.children)if(!['SCRIPT','STYLE'].includes(child.tagName))printCopy.append(document.importNode(child,true));
                printCopy.querySelectorAll('[id]').forEach(node=>node.removeAttribute('id'));
                printCopy.querySelectorAll('table').forEach(table=>{
                    const rows=Array.from(table.rows),columns=rows.reduce((count,row)=>Math.max(count,row.cells.length),0);if(!columns)return;
                    const labels=new Set(['科目编码','科目代码','科目名称','期初余额','期末余额','本期发生额','本年累计发生额','借方','贷方','借方金额','贷方金额','项目','行次','年初余额','年末余额','本期金额','上期金额','本年累计金额','本月金额','期末数','年初数','本年累计数','本月数']);
                    let headerRows=1;const businessHeaders=[];
                    rows.slice(0,12).forEach((row,index)=>{
                        if(Array.from(row.cells).filter(cell=>labels.has(cell.textContent.replace(/\s+/g,''))).length>=2){headerRows=index+1;businessHeaders.push(row);}
                    });
                    const head=table.tHead||table.createTHead();
                    // Repeat only business labels. Titles/company metadata in a
                    // tall header can suppress header repetition in Chromium.
                    // Original rows remain in place, with every source value.
                    if(table.dataset.businessHeader!=='true')businessHeaders.forEach(row=>{const copy=row.cloneNode(true);copy.cells[0].textContent='';head.append(copy);});
                    if(!head.rows.length)head.append(rows[0]);
                    const invoice=Array.from(rows[0].cells).some(cell=>cell.textContent.trim()==='发票号码');
                    const weights=Array.from({length:columns},(_,column)=>{
                        if(column===0)return 3;
                        const lengths=rows.slice(headerRows).map(row=>Array.from(row.cells[column]?.textContent||'').reduce((n,c)=>n+(c.charCodeAt(0)>255?2:1),0)).sort((a,b)=>a-b);
                        const headingWeight=rows.slice(0,headerRows).reduce((weight,row)=>(row.cells[column]?.textContent||'').split('\n').reduce((largest,line)=>Math.max(largest,Math.min(16,Array.from(line).reduce((n,c)=>n+(c.charCodeAt(0)>255?2:1),0))),weight),0);
                        return invoice?10:Math.max(2,headingWeight,Math.min(30,lengths[Math.floor(lengths.length*.9)]||2));
                    });
                    const total=weights.reduce((a,b)=>a+b,0);const group=document.createElement('colgroup');
                    weights.forEach(weight=>{const col=document.createElement('col');col.style.width=(100*weight/total)+'%';group.append(col);});
                    table.prepend(group);
                });
                frame.after(printCopy);chapter.classList.add('appendix-print-ready');
            });
            window.addEventListener('afterprint',()=>{if(printCopy){printCopy.remove();printCopy=null;}chapter.classList.remove('appendix-print-ready');});
        }
        if(frame.contentDocument && frame.contentDocument.readyState==='complete')prepare();
    });
    updateToc();
})();
