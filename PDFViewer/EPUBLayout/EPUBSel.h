#pragma once
#import "EPUBObjc.h"

@class RDVCanvas;
@class EPUBVPage;

@interface EPUBSel : NSObject
{
    EPUBPage *m_page;
    int m_pgno;
    int m_index1;
    int m_index2;
    bool m_ok;
}
@property(readonly) int pageno;
@property(strong, nonatomic) EPUBPage *pdfpage;
-(id)init:(EPUBPage *)page :(int)pgno;
-(void)Reset;
-(void)Clear;
-(void)SetSel:(float)x1 : (float)y1 : (float)x2 : (float)y2;
-(NSString *)GetSelString;
-(void)DrawSel:(RDVCanvas *)canvas :(EPUBVPage *)page;
-(void)drawOffScreen :(RDVCanvas *)canvas :(EPUBVPage *)page :(int)docx :(int)docy;
-(int)startIdx;
-(int)endIdx;
@end
