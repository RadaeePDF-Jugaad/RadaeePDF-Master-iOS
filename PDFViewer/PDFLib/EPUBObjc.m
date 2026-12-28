//
//  EPUBObjc.m
//  PDFViewer
//
//  Objective-C wrapper of the EPUB native API (RDEPUB.h).
//

#import "EPUBObjc.h"
#import "PDFObjc.h"
#import <Foundation/Foundation.h>

static void epub_dib_fill_white(PDF_DIB dib)
{
    if (!dib) return;
    void *data = Global_dibGetData(dib);
    if (!data) return;
    memset(data, 0xFF, (size_t)Global_dibGetWidth(dib) * Global_dibGetHeight(dib) * 4);
}

@implementation EPUBFinder
-(id)init:(EPUB_FINDER)handle
{
    self = [super init];
    if(self)
    {
        m_handle = handle;
    }
    return self;
}
-(void)dealloc
{
    if (m_handle) EPUB_Page_findClose(m_handle);
    m_handle = NULL;
}
-(int)count
{
    return EPUB_Page_findGetCount(m_handle);
}
-(int)objsIndex:(int)find_index
{
    return EPUB_Page_findGetFirstChar(m_handle, find_index);
}
-(int)objsEnd:(int)find_index
{
    return EPUB_Page_findGetEndChar(m_handle, find_index);
}
@end

@implementation EPUBPage
@synthesize handle = m_page;
-(id)init:(EPUB_PAGE)page
{
    self = [super init];
    if(self)
    {
        m_page = page;
    }
    return self;
}
-(void)dealloc
{
    if (m_page) EPUB_Page_close(m_page);
    m_page = NULL;
}
-(void)renderPrepare:(RDPDFDIB *)dib
{
    epub_dib_fill_white([dib handle]);
}
-(bool)render:(RDPDFDIB *)dib :(float)scale :(int)orgx :(int)orgy :(int)quality
{
    return EPUB_Page_render(m_page, [dib handle], scale, orgx, orgy);
}
-(void)renderCancel
{
}
-(void)objsStart
{
    EPUB_Page_objsStart(m_page);
}
-(int)objsCount
{
    return EPUB_Page_objsGetCharCount(m_page);
}
-(int)objsAlignWord:(int)from :(int)dir
{
    return EPUB_Page_objsAlignWord(m_page, from, dir);
}
-(bool)objsCharRect:(int)index :(PDF_RECT *)rect
{
    if (!rect) return false;
    EPUB_Page_objsGetCharRect(m_page, index, rect);
    return true;
}
-(NSString *)objsString:(int)from :(int)to
{
    return EPUB_Page_objsGetString(m_page, from, to);
}
-(int)objsGetCharIndex:(const PDF_POINT *)pt
{
    return EPUB_Page_objsGetCharIndex(m_page, *pt);
}
-(int)objsGetCharIndex:(float)x :(float)y
{
    PDF_POINT pt;
    pt.x = x;
    pt.y = y;
    return EPUB_Page_objsGetCharIndex(m_page, pt);
}
-(NSString *)getHLink:(float) x :(float) y
{
    return nil;
}
-(EPUBFinder *)find:(NSString *)str :(bool)match_case :(bool)whole_word
{
    EPUB_FINDER hand = EPUB_Page_findOpen(m_page, str, match_case, whole_word);
    if(!hand) return nil;
    return [[EPUBFinder alloc] init:hand];
}
-(EPUBFinder *)find:(NSString *)str :(bool)match_case :(bool)whole_word :(bool)skip_blank
{
    EPUB_FINDER hand = EPUB_Page_findOpen2(m_page, str, match_case, whole_word, skip_blank);
    if(!hand) return nil;
    return [[EPUBFinder alloc] init:hand];
}
@end

@implementation EPUBNav
@synthesize handle = m_nav;
-(id)init:(EPUB_NAV)nav
{
    self = [super init];
    if(self)
    {
        m_nav = nav;
    }
    return self;
}
-(NSString *)label
{
    return EPUB_Navigate_getLabel(m_nav);
}
-(EPUBNav *)next
{
    EPUB_NAV hand = EPUB_Navigate_getNext(m_nav);
    if(!hand) return nil;
    return [[EPUBNav alloc] init:hand];
}
-(EPUBNav *)child
{
    EPUB_NAV hand = EPUB_Navigate_getChild(m_nav);
    if(!hand) return nil;
    return [[EPUBNav alloc] init:hand];
}
@end

@implementation EPUBDoc
-(id)init
{
    self = [super init];
    if(self)
    {
        m_doc = NULL;
        m_pw = EPUB_DEF_PAGE_WIDTH;
        m_ph = EPUB_DEF_PAGE_HEIGHT;
    }
    return self;
}
-(int)open:(NSString *)path :(NSString *)pswd
{
    return [self open:path :pswd :EPUB_DEF_PAGE_WIDTH :EPUB_DEF_PAGE_HEIGHT];
}
-(int)open:(NSString *)path :(NSString *)pswd :(float)pagew :(float)pageh
{
    [self close];
    m_pw = pagew;
    m_ph = pageh;
    m_doc = EPUB_Document_open(path, pswd, pagew, pageh);
    if (!m_doc) return err_open;
    return err_ok;
}
-(int)openStream:(id<PDFStream>)stream :(NSString *)pswd
{
    return [self openStream:stream :pswd :EPUB_DEF_PAGE_WIDTH :EPUB_DEF_PAGE_HEIGHT];
}
-(int)openStream:(id<PDFStream>)stream :(NSString *)pswd :(float)pagew :(float)pageh
{
    [self close];
    m_pw = pagew;
    m_ph = pageh;
    m_doc = EPUB_Document_openStream(stream, pswd, pagew, pageh);
    if (!m_doc) return err_open;
    return err_ok;
}
-(void)close
{
    if (m_doc) EPUB_Document_close(m_doc);
    m_doc = NULL;
}
-(void)dealloc
{
    [self close];
}
-(PDF_SIZE)getPagesMaxSize
{
    PDF_SIZE sz;
    sz.cx = m_pw;
    sz.cy = m_ph;
    return sz;
}
-(EPUBPage *)page:(int) pageno
{
    if (!m_doc) return nil;
    EPUB_PAGE hand = EPUB_Document_getPage(m_doc, pageno);
    if( !hand ) return nil;
    return [[EPUBPage alloc] init:hand];
}
-(float)pageWidth:(int) pageno
{
    return m_pw;
}
-(float)pageHeight:(int) pageno
{
    return m_ph;
}
-(int)pageCount
{
    if (!m_doc) return 0;
    return EPUB_Document_getPageCount(m_doc);
}
-(EPUBNav *)rootNav
{
    if (!m_doc) return nil;
    EPUB_NAV hand = EPUB_Document_getRootNav(m_doc);
    if (!hand) return nil;
    return [[EPUBNav alloc] init:hand];
}
-(int)navPage:(EPUBNav *)nav
{
    if (!m_doc || !nav) return -1;
    return EPUB_Document_getNavPage(m_doc, [nav handle]);
}
-(bool)exportPDF:(RDPDFDoc *)pdf
{
    if (!m_doc || !pdf) return false;
    return EPUB_Document_exportPDF(m_doc, [pdf handle]);
}
@end
