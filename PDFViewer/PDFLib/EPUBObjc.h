//
//  EPUBObjc.h
//  PDFViewer
//
//  Objective-C wrapper of the EPUB native API (RDEPUB.h).
//  The interface intentionally mirrors DOCXObjc.h, so that the view layer
//  (EPUBLayout / EPUBReader) can be kept in sync with the DOCX one.
//
//  An EPUB document is re-flowed by the native library into pages that all
//  have the same size, chosen when the document is opened (A4 by default,
//  like the Android implementation).
//

#pragma once
#import "RDComm.h"
#import "RDEPUB.h"

/// default page size used to paginate EPUB documents: A4 in points.
#define EPUB_DEF_PAGE_WIDTH  (210 * 72 / 25.4f)
#define EPUB_DEF_PAGE_HEIGHT (297 * 72 / 25.4f)

@interface EPUBFinder : NSObject
{
    EPUB_FINDER m_handle;
}
/**
 *    @brief    create an finder object.
 *            this method is not supplied for developers, but invoked inner.
 *
 *    @param    handle    FINDER handle.
 */
-(id)init:(EPUB_FINDER)handle;
/**
 *    @brief    get found count.
 *
 *    @return    how many times found for special key string.
 */
-(int)count;
/**
 *    @brief get found location by index.
 *
 *    @param find_index    index value in range [0, EPUBFinder.count - 1].
 *
 *    @return    the index value in range [0, EPUBPage.objsCount - 1].
 */
-(int)objsIndex:(int)find_index;
-(int)objsEnd:(int)find_index;
@end

@class RDPDFDIB;
@interface EPUBPage : NSObject
{
    EPUB_PAGE m_page;
}
@property (readonly) EPUB_PAGE handle;
/**
 *  @brief prepare dib to render: fill it with white.
 */
-(void)renderPrepare:(RDPDFDIB *)dib;
/**
 *  @brief render page to dib.
 *  @param quality unused for EPUB, kept to be compatible with DOCXPage.
 */
-(bool)render:(RDPDFDIB *)dib :(float)scale :(int)orgx :(int)orgy :(int)quality;
/**
 *  @brief EPUB rendering can't be cancelled, this method does nothing.
 */
-(void)renderCancel;
-(void)objsStart;
-(int)objsCount;
-(int)objsAlignWord:(int)from :(int)dir;
-(bool)objsCharRect:(int)index :(PDF_RECT *)rect;
-(NSString *)objsString:(int)from :(int)to;
-(int)objsGetCharIndex:(const PDF_POINT *)pt;
-(int)objsGetCharIndex:(float)x :(float)y;
/**
 *  @brief hyperlinks are not supported by native EPUB API yet, always return nil.
 */
-(NSString *)getHLink:(float) x :(float) y;
-(EPUBFinder *)find:(NSString *)str :(bool)match_case :(bool)whole_word;
-(EPUBFinder *)find:(NSString *)str :(bool)match_case :(bool)whole_word :(bool)skip_blank;
@end

/**
 *  @brief a node of the EPUB navigation tree (table of contents).
 *  the node handle is owned by the EPUBDoc, so it is available only while the document is opened.
 */
@interface EPUBNav : NSObject
{
    EPUB_NAV m_nav;
}
@property (readonly) EPUB_NAV handle;
-(id)init:(EPUB_NAV)nav;
-(NSString *)label;
-(EPUBNav *)next;
-(EPUBNav *)child;
@end

@class RDPDFDoc;
@interface EPUBDoc : NSObject
{
    EPUB_DOC m_doc;
    float m_pw;
    float m_ph;
}
/**
 *  @brief open EPUB file, using default page size (A4).
 *  @return 0 if succeeded, otherwise error code.
 */
-(int)open:(NSString *)path :(NSString *)pswd;
/**
 *  @brief open EPUB file, using page size in points.
 *  @return 0 if succeeded, otherwise error code.
 */
-(int)open:(NSString *)path :(NSString *)pswd :(float)pagew :(float)pageh;
-(int)openStream:(id<PDFStream>)stream :(NSString *)pswd;
-(int)openStream:(id<PDFStream>)stream :(NSString *)pswd :(float)pagew :(float)pageh;
-(void)close;
-(PDF_SIZE)getPagesMaxSize;
-(EPUBPage *)page:(int) pageno;
/**
 *  @brief all pages of EPUB have same size, pageno is unused.
 */
-(float)pageWidth:(int) pageno;
-(float)pageHeight:(int) pageno;
-(int)pageCount;
/**
 *  @brief get root node of navigation tree (table of contents).
 *  @return nil if document has no navigation.
 */
-(EPUBNav *)rootNav;
/**
 *  @brief get page NO of navigation node.
 *  @return 0 based page NO, or -1 if failed.
 */
-(int)navPage:(EPUBNav *)nav;
/**
 *  @brief export all pages to PDF document, the PDF document should be created by RDPDFDoc.create, and saved by RDPDFDoc.save.
 */
-(bool)exportPDF:(RDPDFDoc *)pdf;
@end
