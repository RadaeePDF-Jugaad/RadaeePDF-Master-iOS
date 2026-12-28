#pragma once
#import "RDComm.h"
#import <CoreGraphics/CGImage.h>
#import <CoreGraphics/CGBitmapContext.h>
#import <UIKit/UIKit.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct _EPUB_DOC_* EPUB_DOC;
typedef struct _EPUB_NAV_* EPUB_NAV;
typedef struct _EPUB_PAGE_* EPUB_PAGE;
typedef struct _EPUB_FINDER_* EPUB_FINDER;
EPUB_DOC EPUB_Document_openStream(id<PDFStream> str_obj, NSString* password, float pagew, float pageh);
EPUB_DOC EPUB_Document_open(NSString* path, NSString* password, float pagew, float pageh);
EPUB_NAV EPUB_Document_getRootNav(EPUB_DOC doc);
int EPUB_Document_getNavPage(EPUB_DOC doc, EPUB_NAV nav);
int EPUB_Document_getPageCount(EPUB_DOC doc);
EPUB_PAGE EPUB_Document_getPage(EPUB_DOC doc, int pageno);
void EPUB_Document_close(EPUB_DOC doc);
bool EPUB_Document_exportPDF(EPUB_DOC doc, PDF_DOC pdfdoc);
EPUB_NAV EPUB_Navigate_getNext(EPUB_NAV nav);
EPUB_NAV EPUB_Navigate_getChild(EPUB_NAV nav);
NSString* EPUB_Navigate_getLabel(EPUB_NAV nav);
bool EPUB_Page_render(EPUB_PAGE page, PDF_DIB dib, float scale, int orgx, int orgy);
void EPUB_Page_close(EPUB_PAGE page);
void EPUB_Page_objsStart(EPUB_PAGE page);
int EPUB_Page_objsGetCharCount(EPUB_PAGE page);
int EPUB_Page_objsGetCharUnicode(EPUB_PAGE page, int idx);
void EPUB_Page_objsGetCharRect(EPUB_PAGE page, int idx, PDF_RECT* ret);
int EPUB_Page_objsGetCharIndex(EPUB_PAGE page, PDF_POINT pt);
NSString* EPUB_Page_objsGetString(EPUB_PAGE page, int from, int to);
int EPUB_Page_objsAlignWord(EPUB_PAGE page, int from, int dir);
EPUB_FINDER EPUB_Page_findOpen(EPUB_PAGE page, NSString* str, bool match_case, bool whole_word);
EPUB_FINDER EPUB_Page_findOpen2(EPUB_PAGE page, NSString* str, bool match_case, bool whole_word, bool skip_blanks);
int EPUB_Page_findGetCount(EPUB_FINDER finder);
int EPUB_Page_findGetFirstChar(EPUB_FINDER finder, int index);
int EPUB_Page_findGetEndChar(EPUB_FINDER finder, int index);
void EPUB_Page_findClose(EPUB_FINDER finder);

#ifdef __cplusplus
}
#endif
