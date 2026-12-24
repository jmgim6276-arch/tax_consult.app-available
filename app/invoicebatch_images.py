"""Render all PDF pages with the packaged PDFium DLL in the isolated worker."""
import ctypes as C
from invoicebatch_model import InvoiceIssue
import math,re
from pathlib import Path

MAX_PAGE_PIXELS=16_000_000
MAX_BATCH_PIXELS=512_000_000

def export_images(inputs,root,options,request,progress):
    from PIL import Image,ImageChops
    dll=Path(request['pdfWorker']).parent/'pdfium.dll'
    api=C.CDLL(str(dll));ptr=C.c_void_p;integer=C.c_int
    def bind(name,args,result):
        f=getattr(api,name);f.argtypes=args;f.restype=result;return f
    init=bind('FPDF_InitLibrary',[],None);destroy=bind('FPDF_DestroyLibrary',[],None)
    load=bind('FPDF_LoadMemDocument64',[ptr,C.c_size_t,C.c_char_p],ptr);close=bind('FPDF_CloseDocument',[ptr],None)
    count=bind('FPDF_GetPageCount',[ptr],integer);page_load=bind('FPDF_LoadPage',[ptr,integer],ptr);page_close=bind('FPDF_ClosePage',[ptr],None)
    width=bind('FPDF_GetPageWidth',[ptr],C.c_double);height=bind('FPDF_GetPageHeight',[ptr],C.c_double)
    create=bind('FPDFBitmap_Create',[integer,integer,integer],ptr);free=bind('FPDFBitmap_Destroy',[ptr],None)
    fill=bind('FPDFBitmap_FillRect',[ptr,integer,integer,integer,integer,C.c_ulong],None)
    render=bind('FPDF_RenderPageBitmap',[ptr,ptr,integer,integer,integer,integer,integer,integer],None)
    buffer=bind('FPDFBitmap_GetBuffer',[ptr],ptr);stride=bind('FPDFBitmap_GetStride',[ptr],integer)
    target_width=2382 if options.get('large',True) else 1191
    fmt=options.get('format','PNG')
    if fmt not in ('PNG','JPEG'):raise InvoiceIssue('图片格式无效')
    outputs=[];pages=0;pixels=0;init()
    try:
        for index,entry in enumerate(inputs):
            data=Path(entry['path']).read_bytes();memory=C.create_string_buffer(data);doc=load(memory,len(data),None)
            if not doc:raise InvoiceIssue('PDF无法打开或已加密，未发布图片')
            try:
                n=count(doc);pages+=n
                if n<1 or pages>200:raise InvoiceIssue('图片转换超过200页或PDF为空')
                stem=re.sub(r'[<>:"/\\|?*\x00-\x1f]','_',Path(entry['path']).stem)[:80].rstrip(' .') or '票据'
                for page_index in range(n):
                    page=page_load(doc,page_index)
                    if not page:raise InvoiceIssue('PDF页面无法读取')
                    try:
                        w,h=width(page),height(page)
                        if not math.isfinite(w+h) or w<=0 or h<=0:raise InvoiceIssue('PDF页面尺寸无效')
                        out_h=math.ceil(target_width*h/w);render_pixels=target_width*out_h
                        if render_pixels>MAX_PAGE_PIXELS or pixels+render_pixels>MAX_BATCH_PIXELS:raise InvoiceIssue('图片转换超过单页16M/整批512M像素限制，请缩小尺寸或批次')
                        pixels+=render_pixels
                        bitmap=create(target_width,out_h,0)
                        if not bitmap:raise InvoiceIssue('图片内存不足，请缩小尺寸或批次')
                        try:
                            fill(bitmap,0,0,target_width,out_h,0xffffffff);render(bitmap,page,0,0,target_width,out_h,0,1)
                            image=Image.frombytes('RGB',(target_width,out_h),C.string_at(buffer(bitmap),stride(bitmap)*out_h),'raw','BGRX',stride(bitmap),1)
                        finally:free(bitmap)
                        if options.get('crop',True):
                            box=ImageChops.difference(image,Image.new('RGB',image.size,'white')).getbbox()
                            if box:
                                margin=max(4,round(target_width*12/w));box=(max(0,box[0]-margin),max(0,box[1]-margin),min(image.width,box[2]+margin),min(image.height,box[3]+margin));image=image.crop(box)
                                resized_h=round(image.height*target_width/image.width)
                                final_pixels=target_width*resized_h
                                if final_pixels>MAX_PAGE_PIXELS:raise InvoiceIssue('裁剪后图片比例超限，请关闭裁剪或缩小尺寸')
                                # The batch budget counts both initial rendering and the
                                # final resized output. Reserve before the allocation.
                                if pixels+final_pixels>MAX_BATCH_PIXELS:raise InvoiceIssue('裁剪后图片超过整批512M像素限制，请缩小尺寸或批次')
                                pixels+=final_pixels
                                image=image.resize((target_width,resized_h),Image.Resampling.LANCZOS)
                        filename='%03d_%s_第%03d页.%s'%(index+1,stem,page_index+1,'png' if fmt=='PNG' else 'jpg');target=Path(root)/filename
                        if target.exists():raise InvoiceIssue('图片输出重名，未覆盖已有文件')
                        image.save(str(target),format=fmt,**({'quality':95,'subsampling':0} if fmt=='JPEG' else {}));image.close()
                        with Image.open(target) as check:check.verify()
                        outputs.append(filename);progress(request,len(outputs),pages)
                    finally:page_close(page)
            finally:close(doc)
    finally:destroy()
    return dict(outputs=outputs,open='',pageCount=len(outputs))
