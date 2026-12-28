//
//  RDEPUBView.h
//  PDFViewer
//
//  Created by Radaee on 2020/8/31.
//

#pragma once
#import "EPUBLayoutView.h"

@class EPUBLayoutView;
@interface RDEPUBCanvas : UIView
{
    EPUBLayoutView *m_view;
}
-(void)setView :(EPUBLayoutView *)view;
@end

@interface RDEPUBView : UIView
{
    EPUBLayoutView *m_view;
    RDEPUBCanvas *m_canvas;
}
-(id)initWithFrame:(CGRect)frame;
-(id)initWithCoder:(NSCoder *)aDecoder;
-(EPUBLayoutView *)view;
-(RDEPUBCanvas *)canvas;
@end

