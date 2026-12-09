(function () {
    'use strict';
    // Freeze the canvas, CSS bars and HTML labels of one supported report visual.
    window.integratedWordVisuals = {
        blob(canvas) {
            return new Promise((resolve,reject)=>canvas.toBlob(b=>b?resolve(b):reject(new Error('无法生成图形')),'image/png'));
        },
        async capture(root, options = {}) {
            const doc = root.ownerDocument, win = doc.defaultView;
            const bounds = root.getBoundingClientRect(), scale = 2, padding = 2;
            const width = Math.ceil(bounds.width) + padding * 2;
            const height = Math.ceil(bounds.height) + padding * 2;
            if (width <= 4 || height <= 4 || width * height * scale * scale > 24000000)
                throw new Error('Word组合图形的大小无效或超过支持范围');
            const text = [];
            function clone(node) {
                if (node === options.omit) return null;
                if (node.nodeType === 3) { text.push(node.textContent); return node.cloneNode(); }
                if (node.nodeType !== 1 || ['SCRIPT', 'STYLE', 'LINK', 'META'].includes(node.tagName)) return null;
                const computed = win.getComputedStyle(node);
                if (computed.display === 'none' || computed.visibility === 'hidden') return null;
                let copy;
                if (node.tagName === 'CANVAS') {
                    copy = doc.createElement('img'); copy.src = node.toDataURL('image/png');
                } else {
                    copy = node.cloneNode(false);
                    for (const attribute of Array.from(copy.attributes))
                        if (/^on/i.test(attribute.name) || attribute.name === 'id') copy.removeAttribute(attribute.name);
                    if (node.tagName === 'IMG' && !node.src.startsWith('data:'))
                        throw new Error('Word组合图形包含外部图片，未输出不完整图形');
                    for (const child of node.childNodes) {
                        const value = clone(child); if (value) copy.appendChild(value);
                    }
                }
                for (const property of computed) copy.style.setProperty(property, computed.getPropertyValue(property));
                copy.style.animation = 'none'; copy.style.transition = 'none';
                if (node === options.align) copy.style.justifyContent = 'flex-start';
                return copy;
            }
            const copy = clone(root);
            copy.setAttribute('xmlns', 'http://www.w3.org/1999/xhtml');
            copy.style.margin = '0'; copy.style.position = 'relative';
            copy.style.left = copy.style.top = copy.style.right = copy.style.bottom = 'auto';
            const fragment = new XMLSerializer().serializeToString(copy);
            const svg = '<svg xmlns="http://www.w3.org/2000/svg" width="' + width + '" height="' + height + '"><foreignObject x="' + padding + '" y="' + padding + '" width="' + bounds.width + '" height="' + bounds.height + '">' + fragment + '</foreignObject></svg>';
            if (svg.length > 12 * 1024 * 1024) throw new Error('Word组合图形内容超过支持范围');
            const img = new win.Image();
            await new Promise((resolve, reject) => {
                const timer = win.setTimeout(() => reject(new Error('Word组合图形转换超时')), 5000);
                img.onload = () => { win.clearTimeout(timer); resolve(); };
                img.onerror = () => { win.clearTimeout(timer); reject(new Error('Word组合图形无法完整转换')); };
                img.src = 'data:image/svg+xml;charset=utf-8,' + encodeURIComponent(svg);
            });
            const canvas = doc.createElement('canvas'); canvas.width = width * scale; canvas.height = height * scale;
            const context = canvas.getContext('2d');
            context.fillStyle = '#fff'; context.fillRect(0, 0, canvas.width, canvas.height);
            context.scale(scale, scale); context.drawImage(img, 0, 0);
            return { png: window.scmWordBinary ? await this.blob(canvas) : canvas.toDataURL('image/png').split(',')[1], width, height,
                text: text.join(' ').replace(/\s+/g, ' ').trim() };
        }
    };
}());
