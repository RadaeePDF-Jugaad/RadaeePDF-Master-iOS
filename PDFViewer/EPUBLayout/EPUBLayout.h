//
//  EPUBLayout.h
//  RDPDFReader
//
//  Created by Radaee on 16/11/20.
//  Copyright © 2016年 radaee. All rights reserved.
//
#pragma once
#import "EPUBObjc.h"

@class EPUBVPage;
@class EPUBThread;
@class RDVCanvas;
@class EPUBSel;
@class EPUBVFinder;

typedef struct _EPUBPos
{
    int pageno;
    float pdfx;
    float pdfy;
}EPUBPos;

@protocol EPUBLayoutDelegate <NSObject>
- (void)RDVOnPageRendered:(int)pageno;
- (void)RDVOnFound:(EPUBVFinder *)finder;
@end

@interface EPUBLayout :NSObject
{
    EPUBDoc *m_doc;
    NSMutableArray *m_pages;
    int m_pages_cnt;
    EPUBThread *m_thread;
    float m_scale;
    float m_scale_min;
    float m_scale_max;
    int m_w;
    int m_h;
    int m_docx;
    int m_docy;
    int m_docw;
    int m_doch;
    int m_cellw;
    int m_cellh;
    int m_page_gap;
    int m_disp_pg1;
    int m_disp_pg2;
    EPUBPos m_zoom_pos;
    bool m_zooming;
    int m_zoom_pg1;
    int m_zoom_pg2;
    EPUBVFinder *m_finder;
    id<EPUBLayoutDelegate> m_del;
    CALayer *m_rlayer;
    
    // custom scales
    float *m_scales_min;
    float *m_scales_max;
    float *m_scales;
    int m_render_cnt;
}
@property(readonly) int docx;
@property(readonly) int docy;
@property(readonly) int docw;
@property(readonly) int doch;
@property(readonly) int vw;
@property(readonly) int vh;
@property(readonly) float zoomMin;
@property(readonly) float zoomMax;
@property(readonly) float zoom;
@property(readonly) EPUBVFinder *finder;
@property(readonly) int cur_pg1;
@property(readonly) int cur_pg2;

-(id)init :(id<EPUBLayoutDelegate>)del;
-(void)vOpen :(EPUBDoc *)doc :(int)page_gap :(CALayer *)rlay;
-(void)vClose;
-(void)vResize :(int)vw :(int)vh;
-(void)vGetPos :(int)vx :(int)vy :(EPUBPos *)pos;
-(void)vSetPos :(int)vx :(int)vy :(const EPUBPos *)pos;
-(void)vMoveTo :(int)docx :(int)docy;
-(EPUBVPage *)vGetPage :(int)pageno;
-(void)vDraw :(RDVCanvas *)canvas;
-(float)vGetScaleMin:(int)page;
-(void)vZoomStart;
-(void)vZooming:(float)zoom;
-(void)vZoomConfirm;
-(void)vGotoPage:(int)pageno;
-(void)vRenderAsync:(int)pageno;
-(void)vRenderSync:(int)pageno;
-(void)vFindStart:(NSString *)pat :(bool)match_case :(bool) whole_word;
-(int)vFind:(int) dir;
-(void)vFindEnd;
-(bool)vFindGoto;
-(bool)vCanPaging;
@end

typedef enum _EPUBPAGE_ALIGN
{
    epub_align_left = 0,
    epub_align_right = 1,
    epub_align_hcenter = 2,
    epub_align_top = 3,
    epub_align_bot = 4,
    epub_align_vcenter = 5,
}EPUBPAGE_ALIGN;

@interface EPUBLayoutVert :EPUBLayout
{
    EPUBPAGE_ALIGN m_align;
    bool m_same_width;
}
-(id)init :(id<EPUBLayoutDelegate>)del :(bool)same_width;
-(void)vSetAlign :(EPUBPAGE_ALIGN) align;
@end

@interface EPUBLayoutHorz :EPUBLayout
{
    EPUBPAGE_ALIGN m_align;
    bool       m_rtol;
    bool       m_same_height;
    bool       m_thumb;
}
-(id)init :(id<EPUBLayoutDelegate>)del :(bool)rtol :(bool)same_height;
-(void)vSetAlign :(EPUBPAGE_ALIGN) align;
@end

@interface EPUBLayoutThumb :EPUBLayoutHorz
{
}
-(id)init :(id<EPUBLayoutDelegate>)del :(BOOL)rtol;
@end

@interface EPUBLayoutGrid :EPUBLayout
{
    EPUBPAGE_ALIGN m_align;
    int        m_grid_mode;
    int        m_height;
    bool       m_thumb;
}
-(id)init :(id<EPUBLayoutDelegate>)del :(int)height :(int)mode;
@end

typedef enum
{
    EPUB_SCALE_NONE = 0,//no scale, same to old layout style.
    EPUB_SCALE_SAME_WIDTH = 1,//min scale of all cells are in same width
    EPUB_SCALE_SAME_HEIGHT = 2,//min scale of all cells are in same height
    EPUB_SCALE_FIT = 3//min scale of all cells are fit screen.
}EPUB_SCALE_MODE;

@interface EPUBLayoutDual :EPUBLayout
{
    EPUBPAGE_ALIGN m_align;
    EPUB_SCALE_MODE m_smode;
    bool       m_rtol;
    int        m_cells_cnt;
    bool       *m_vert_dual;
    int        m_vert_dual_cnt;
    bool      *m_horz_dual;
    int        m_horz_dual_cnt;
    int        m_cell_w;
    struct EPUBCell
    {
        int left;
        int right;
        int page_left;
        int page_right;
    }* m_cells;
}
-(id)init :(id<EPUBLayoutDelegate>)del :(bool)rtol :(const bool *)verts :(int)verts_cnt :(const bool *)horzs :(int) horzs_cnt;
-(void)vSetScaleMode:(EPUB_SCALE_MODE)scale_mode;
-(void)vSetAlign :(EPUBPAGE_ALIGN) align;
@end

@interface EPUBLayoutSingle :EPUBLayout
{
    EPUBPAGE_ALIGN m_align;
    bool       m_rtol;
    bool       m_thumb;
    int        pageViewNo;
}
-(id)init :(id<EPUBLayoutDelegate>)del :(BOOL)rtol :(int)pageno;
-(void)vSetAlign :(EPUBPAGE_ALIGN) align;

@end
