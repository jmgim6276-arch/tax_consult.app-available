(function () {
    'use strict';
    const frame = document.querySelector('[data-report-key="exchange"] iframe');
    const button = document.getElementById('report-save-copy');
    const status = document.getElementById('report-save-status');
    if (!frame || !button || !status) return;
    let dirty = false;
    const changed = () => { dirty = true; status.textContent = '交流内容已修改，请另存完整报告。'; };
    function prepare() {
        const doc = frame.contentDocument;
        if (!doc || !doc.body || doc.body.dataset.exchangePrepared) return;
        doc.body.dataset.exchangePrepared = 'true';
        doc.querySelectorAll('[data-exchange-field]').forEach(field => {
            field.addEventListener('input', changed);
            // Plain text also protects browsers without plaintext-only support.
            field.addEventListener('paste', event => {
                event.preventDefault();
                const text = event.clipboardData?.getData('text/plain') || '';
                const selection = doc.getSelection();
                if (!selection?.rangeCount) return;
                const range = selection.getRangeAt(0);
                if (!field.contains(range.commonAncestorContainer)) return;
                range.deleteContents();
                const node = doc.createTextNode(text); range.insertNode(node);
                range.setStartAfter(node); range.collapse(true);selection.removeAllRanges();selection.addRange(range);
                field.dispatchEvent(new Event('input', {bubbles:true}));
            });
        });
    }
    frame.addEventListener('load', prepare); prepare();
    function showSaveError() {
        const existing = document.querySelector('.report-save-error');
        if (existing) { existing.querySelector('button').focus(); return; }
        const dialog = document.createElement('dialog');
        dialog.className = 'report-save-error';
        dialog.setAttribute('role', 'alertdialog');
        dialog.setAttribute('aria-modal', 'true');
        dialog.setAttribute('aria-label', '提示');
        dialog.setAttribute('aria-describedby', 'report-save-reason');
        const icon = document.createElement('span');
        icon.setAttribute('aria-hidden', 'true');
        icon.textContent = '!';
        const reason = document.createElement('div');
        reason.id = 'report-save-reason';
        reason.textContent = status.textContent;
        const ok = document.createElement('button');
        ok.type = 'button';
        ok.textContent = '知道了';
        dialog.append(icon, reason, ok);
        const native = typeof dialog.showModal === 'function';
        const dismiss = () => {
            document.removeEventListener('keydown', onKey, true);
            if (native) dialog.close();
            else dialog.removeAttribute('open');
            dialog.remove();
            button.focus({preventScroll:true});
        };
        ok.addEventListener('click', dismiss);
        dialog.addEventListener('cancel', event => { event.preventDefault(); dismiss(); });
        // Print preview can move focus to the page while the dialog is hidden.
        function onKey(event) {
            if (event.key === 'Tab') { event.preventDefault(); ok.focus(); }
            if (!native && event.key === 'Escape') { event.preventDefault(); dismiss(); }
        }
        document.addEventListener('keydown', onKey, true);
        document.body.append(dialog);
        if (native) dialog.showModal();
        else {
            dialog.classList.add('report-save-fallback');
            dialog.setAttribute('open', '');
        }
        ok.focus();
    }
    function completeCopy() {
        const doc = frame.contentDocument;
        if (!doc || doc.querySelectorAll('[data-exchange-field]').length !== 2) throw new Error('交流区域尚未就绪');
        const copy = document.documentElement.cloneNode(true);
        copy.querySelectorAll('.report-save-error').forEach(node => node.remove());
        const original = new DOMParser().parseFromString(frame.getAttribute('srcdoc'), 'text/html');
        for (const field of doc.querySelectorAll('[data-exchange-field]')) {
            const target = original.querySelector('[data-exchange-field="' + field.dataset.exchangeField + '"]');
            if (!target) throw new Error('交流区域结构无效');
            target.textContent = field.innerText.replace(/\r\n?/g, '\n');
        }
        copy.querySelector('[data-report-key="exchange"] iframe').setAttribute('srcdoc', '<!doctype html>' + original.documentElement.outerHTML);
        copy.querySelectorAll('.report-print-appendix').forEach(node => node.remove());
        copy.querySelectorAll('.appendix-print-ready').forEach(node => node.classList.remove('appendix-print-ready'));
        copy.querySelectorAll('iframe').forEach(node => { delete node.dataset.outlineReady; node.style.height='120px'; });
        copy.querySelectorAll('[data-toc-children]').forEach(node => node.replaceChildren());
        copy.querySelector('#report-save-status').textContent = '本文件已包含保存时的交流内容；修改后请再次另存。';
        delete copy.dataset.integratedReportReady;
        return new Blob(['<!doctype html>\n', copy.outerHTML], {type:'text/html;charset=utf-8'});
    }
    window.integratedReportCompleteCopy = completeCopy;
    button.addEventListener('click', () => {
        let url;
        try {
            url = URL.createObjectURL(completeCopy());
            const link = document.createElement('a');link.href=url;
            link.download='企业综合分析报告_交流记录_' + new Date().toISOString().replace(/[:.]/g,'-') + '.html';
            document.body.append(link);link.click();link.remove();
            // A download click has no reliable completion/cancellation signal.
            // Keep the source page's unsaved-change reminder until it closes.
            status.textContent='完整报告下载已发起，请确认下载完成后再关闭本页。';
        } catch (error) {
            status.textContent='报告未能另存，当前填写内容仍保留。请稍后再试。';
            showSaveError();
        }
        if(url)setTimeout(()=>URL.revokeObjectURL(url),30000);
    });
    window.addEventListener('beforeunload', event => { if(dirty){event.preventDefault();event.returnValue='';} });
})();
