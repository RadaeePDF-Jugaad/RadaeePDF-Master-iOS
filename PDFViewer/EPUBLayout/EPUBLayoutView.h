//
//  PDFLayoutView.h
//  RDPDFReader
//
//  Created by Radaee on 16/11/19.
//  Copyright © 2016年 radaee. All rights reserved.
//
#pragma once
#import "EPUBObjc.h"
#import "EPUBLayout.h"
#import "EPUBVFinder.h"
#import "PDFDelegate.h"

#define UIColorFromRGB(rgbValue) \
[UIColor colorWithRed:((float)((rgbValue & 0x00FF0000) >> 16))/255.0 \
green:((float)((rgbValue & 0x0000FF00) >>  8))/255.0 \
blue:((float)((rgbValue & 0x000000FF) >>  0))/255.0 \
alpha:((float)((rgbValue & 0xFF000000) >>  24))/255.0]

@protocol EPUBViewDelegate <NSObject>
- (void)OnPageChanged :(int)pageno;
- (void)OnPageUpdated :(int)pageno;
- (void)OnLongPressed:(float)x :(float)y;
- (void)OnSingleTapped:(float)x :(float)y;
- (void)OnDoubleTapped:(float)x :(float)y;
- (void)OnFound:(bool)found;
- (void)OnSelStart:(float)x :(float)y;
- (void)OnSelEnd:(float)x1 :(float)y1 :(float)x2 :(float)y2;
- (void)OnPageGoto:(int)pageno;
- (void)OnOpenURL:(NSString *)url;
@end

//UIKeyInput
//UITextInputTraits
@class RDEPUBCanvas;
@interface EPUBLayoutView : UIScrollView <UIScrollViewDelegate, PDFOffScreenDelegate, EPUBLayoutDelegate>
{
    EPUBDoc *m_doc;
    EPUBLayout *m_layout;
    NSTimer *m_timer;
    enum EPUBLAYOUT_STATUS
    {
        sta_epub_none,
        sta_epub_zoom,
        sta_epub_sel,
    };
    enum EPUBLAYOUT_STATUS m_status;
    float m_scale_pix;
    float m_zoom;
    EPUBPos m_zoom_pos;
    CGPoint zoomPoint;
    UIView *m_child;
    RDEPUBCanvas *m_canvas;
    id<EPUBViewDelegate> m_del;
    NSTimeInterval m_tstamp;
    NSTimeInterval m_tstamp_tap;
    float m_tx;
    float m_ty;
    float m_px;
    float m_py;
    int m_page_gap;
    
    int m_w;
    int m_h;
    int m_cur_page;
    
    EPUBSel *m_sel;
    EPUBPos m_sel_pos;

    int m_note_cur;

    PDF_POINT *m_lines;
    int m_lines_cnt;
    int m_lines_max;
    bool m_lines_drawing;
    
    PDF_POINT *m_rects;
    int m_rects_cnt;
    int m_rects_max;
    bool m_rects_drawing;
    
    PDF_POINT *m_ellipse;
    int m_ellipse_cnt;
    int m_ellipse_max;
    bool m_ellipse_drawing;
    
    BOOL doublePage;
    
    UIImageView *imgAnnot;
    NSString *tmpImage;
    double lastAngle;
    
    BOOL isResizing;
    BOOL isRotating;
    BOOL coverPage;
    
    int doubleTapZoomMode;
    int readerBackgroundColor;
    
    EPUBPage *tappedPage;
    
    bool isDoubleTapping;
}

@property (nonatomic) NSUInteger pageViewNo;

-(id)initWithFrame:(CGRect)frame;
- (id)initWithCoder:(NSCoder *)aDecoder;
-(BOOL)EPUBOpen :(EPUBDoc *)doc :(int)page_gap :(RDEPUBCanvas *)canvas :(id<EPUBViewDelegate>) del;
-(void)EPUBClose;
-(void)EPUBSetVMode:(int)vmode;

//start find.
-(bool)vFindStart:(NSString *)pat :(bool)match_case :(bool)whole_word;
//find it.
-(void)vFind:(int)dir;
//end find
-(void)vFindEnd;


//invoke this method to set select mode, once you set this mode, you can select texts by touch and moving.
-(void)vSelStart;
//you should invoke this method in select mode.
-(NSString *)vSelGetText;
//invoke this method to leave select mode
-(void)vSelEnd;

- (void)vGetPos:(EPUBPos *)pos;
- (void)vGetPos:(EPUBPos *)pos x:(int)x y:(int)y;

/**
 goto page
 @param pageno page number
 */
-(void)vGoto:(int)pageno;
- (int)vGetCurrentPage;
- (CGFloat)vGetScale;
- (CGFloat)vGetPixSize;
@end

