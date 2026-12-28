#pragma once
#import "EPUBObjc.h"

@class EPUBThread;
@class EPUBCache;
@class EPUBCacheSet;

@interface EPUBVPage : NSObject
{
    EPUBPage *m_page;
    EPUBCacheSet *m_caches;
    EPUBCacheSet *m_caches_zoom;
    CALayer *m_layer;
    EPUBDoc *m_doc;
    int m_pageno;
    int m_x;
    int m_y;
    int m_w;
    int m_h;
    int m_cw;
    int m_ch;
    int m_x0;
    int m_y0;
    int m_x1;
    int m_y1;
    int m_xb0;
    int m_yb0;
    float m_scale;
    bool m_need_clip;
    bool m_thumb;
}
@property(readonly) int pageno;
@property(readonly) int x;
@property(readonly) int y;
@property(readonly) int w;
@property(readonly) int h;
@property(readonly) float scale;
@property bool thumbMode;

-(id)init :(EPUBDoc *) doc :(int) pageno :(int) cw :(int) ch;
-(void)vLayerInit : (CALayer *)root;
-(void)vLayerDel;
- (EPUBPage *)GetPage;
-(int)GetX;
-(int)GetY;
-(float)GetEPUBX :(int) vx;
-(float)GetEPUBY :(int) vy;
-(int)GetVX :(float) pdfx;
-(int)GetVY :(float) pdfy;
-(int)GetWidth;
-(int)GetHeight;
-(float)GetScale;
-(float)ToEPUBX :(int) x :(int) scrollx;
-(float)ToEPUBY :(int) y :(int) scrolly;
-(float)ToPDFSize :(int) val;
-(RDPDFMatrix *)CreateInvertMatrix :(float) scrollx :(float) scrolly;
-(RDPDFMatrix *)CreateIMatrix :(float) scrollx :(float) scrolly :(float)scale;
-(void)vDestroy :(EPUBThread *) thread;
-(void)vLayout :(int) x :(int) y :(float) scale :(bool) clip;
-(void)vClips :(EPUBThread *) thread :(bool) clip;
-(void)vEndPage :(EPUBThread *) thread;
-(NSMutableArray *)vBackCache;
-(void)vBackEnd :(EPUBThread *) thread :(NSMutableArray *)arr;
-(bool)vFinished;
-(void)vRenderAsync :(EPUBThread *) thread :(int) docx :(int) docy :(int) vw :(int) vh;
-(void)vRenderSync :(EPUBThread *) thread :(int) docx :(int) docy :(int) vw :(int) vh;
-(void)vDraw :(EPUBThread *) thread :(int) docx :(int) docy :(int) vw :(int) vh;
-(bool)vDrawZoom :(float)scale;
-(void)vZoomStart;
-(void)vZoomEnd :(EPUBThread *) thread;
@end
