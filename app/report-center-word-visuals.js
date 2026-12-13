(function () {
    'use strict';
    // Freeze the canvas, CSS bars and HTML labels of one supported report visual.
    function checkPixels(w, h) {
        if (!Number.isFinite(w * h) || w <= 0 || h <= 0 || w * h > 24000000)
            throw new Error('Word组合图形的大小无效或超过支持范围');
    }

    window.integratedWordVisuals = {
        // Preserve the plot exactly as rendered. Paint only the part of visible
        // labels outside its canvas, leaving series clip paths and scales alone.
        plot(chart, engine) {
            const ratio = 2, w = chart.getWidth(), h = chart.getHeight();
            let left = 0, top = 0, right = w, bottom = h;
            const labels = [];
            for (const item of chart.getZr().storage.getDisplayList(true)) {
                if (item.type !== 'tspan' || item.ignore || item.invisible || item.style.opacity === 0 ||
                        item.__clipPaths?.length || !item.style.text) continue;
                const box = item.getBoundingRect().clone();
                const matrix = item.getComputedTransform();
                if (matrix) box.applyTransform(matrix);
                if (box.x >= 0 && box.y >= 0 && box.x + box.width <= w && box.y + box.height <= h) continue;
                labels.push(item);
                left = Math.min(left, Math.floor(box.x) - 3);
                top = Math.min(top, Math.floor(box.y) - 3);
                right = Math.max(right, Math.ceil(box.x + box.width) + 3);
                bottom = Math.max(bottom, Math.ceil(box.y + box.height) + 3);
            }
            const width = Math.ceil((right - left) * ratio), height = Math.ceil((bottom - top) * ratio);
            checkPixels(width, height);
            const plot = chart.renderToCanvas({pixelRatio:ratio, backgroundColor:chart.getOption().backgroundColor});
            if (!labels.length) return plot;
            const canvas = plot.ownerDocument.createElement('canvas');
            canvas.width = width;
            canvas.height = height;
            const ctx = canvas.getContext('2d');
            const x = -left * ratio, y = -top * ratio;
            ctx.fillStyle = '#fff';
            ctx.fillRect(0, 0, width, height);
            ctx.drawImage(plot, x, y);
            ctx.beginPath();
            ctx.rect(0, 0, width, height);
            ctx.rect(x, y, plot.width, plot.height);
            ctx.clip('evenodd');
            ctx.dpr = ratio;
            for (const label of labels) {
                const clone = Object.create(label);
                clone.transform = Array.from(label.transform || [1,0,0,1,0,0]);
                clone.transform[4] -= left;
                clone.transform[5] -= top;
                ctx.save();
                engine.innerDrawElementOnCanvas(ctx, clone);
                ctx.restore();
            }
            return canvas;
        },
        blob(canvas) {
            return new Promise((resolve,reject)=>canvas.toBlob(b=>b?resolve(b):reject(new Error('无法生成图形')),'image/png'));
        },
        async capture(root, options = {}) {
            const doc = root.ownerDocument, win = doc.defaultView;
            const bounds = root.getBoundingClientRect(), scale = 2, padding = 2;
            checkPixels(bounds.width * scale, bounds.height * scale);
            let {left, top, right, bottom} = bounds;
            function include(box) {
                if (!box.width || !box.height) return;
                left = Math.min(left, box.left);
                top = Math.min(top, box.top);
                right = Math.max(right, box.right);
                bottom = Math.max(bottom, box.bottom);
            }
            const text = [];
            function clone(node) {
                if (node === options.omit) return null;
                if (node.nodeType === 3) {
                    if (node.textContent.trim()) {
                        const range = doc.createRange();
                        range.selectNodeContents(node);
                        include(range.getBoundingClientRect());
                    }
                    text.push(node.textContent);
                    return node.cloneNode();
                }
                if (node.nodeType !== 1 || ['SCRIPT', 'STYLE', 'LINK', 'META'].includes(node.tagName)) return null;
                const computed = win.getComputedStyle(node);
                if (computed.display === 'none' || computed.visibility === 'hidden') return null;
                include(node.getBoundingClientRect());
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
            // Keep the source flow width. Enlarge the SVG viewport, not the
            // flex/grid container, or percentage-based bars and labels move.
            const width = Math.ceil(right - left) + padding * 2;
            const height = Math.ceil(bottom - top) + padding * 2;
            checkPixels(width * scale, height * scale);
            copy.style.right = copy.style.bottom = 'auto';
            copy.style.left = (bounds.left - left + padding) + 'px';
            copy.style.top = (bounds.top - top + padding) + 'px';
            const fragment = new XMLSerializer().serializeToString(copy);
            const svg = '<svg xmlns="http://www.w3.org/2000/svg" width="' + width + '" height="' + height + '"><foreignObject width="' + width + '" height="' + height + '">' + fragment + '</foreignObject></svg>';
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
