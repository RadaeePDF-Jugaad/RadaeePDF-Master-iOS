//
//  EPUBReaderCtrl.h
//  PDFViewer
//
//  Created by Radaee on 2020/8/31.
//
#import "RDEPUBView.h"
#import "RDToolbar.h"
#import "PDFPopupCtrl.h"

/**
 * Text selection and search are based on EPUB_Page_objsStart(), which crashes inside the
 * native library (RDDLib, native build of 2026-12-21: NULL dereference in RDHTMLLayoutNormal::render_page).
 * The Select and Search buttons are hidden until the native library is fixed: then set this to 1.
 */
#ifndef EPUB_TEXT_FEATURES_ENABLED
#define EPUB_TEXT_FEATURES_ENABLED 0
#endif

@interface EPUBReaderCtrl : UIViewController<EPUBViewDelegate>
{
    __weak IBOutlet UIToolbar *mToolBar;
    __weak IBOutlet UIToolbar *mSearchBar;
    __weak IBOutlet UIBarButtonItem *fileName;
    __weak IBOutlet RDToolbar *mSearchBarBottom;
    __weak IBOutlet RDEPUBView *mView;
    __weak IBOutlet UITextField *mSearchText;
    EPUBDoc *m_doc;
    NSString *m_path;
    EPUBLayoutView *m_view;
    NSString *m_fstr;
    UIMenuController *selectMenu;
    PDFPopupCtrl *m_popup;
    UITapGestureRecognizer *searchTapNone;
    UITapGestureRecognizer *searchTapField;
}
- (IBAction)back_pressed:(id)sender;
- (IBAction)select_pressed:(id)sender;
- (IBAction)search_pressed:(id)sender;
- (IBAction)sprev_pressed:(id)sender;
- (IBAction)snext_pressed:(id)sender;
- (IBAction)sclose_pressed:(id)sender;
- (IBAction)outline_pressed:(id)sender;
- (IBAction)export_pressed:(id)sender;
- (void)setDoc:(EPUBDoc *)doc;
/**
 *  @brief set EPUB document, and the path of EPUB file (used to export the document to PDF).
 */
- (void)setDoc:(EPUBDoc *)doc :(NSString *)path;
@end
