#pragma once
#include <pthread.h>
#import "EPUBObjc.h"

@class RDVLocker;
@class RDVEvent;
@class EPUBCache;
@class EPUBVFinder;

struct EPUBThreadBack
{
    SEL OnCacheRendered;
    SEL OnCacheDestroy;
    SEL OnFound;
};

@interface EPUBThread : NSObject
{
    dispatch_queue_t m_queue;
    struct EPUBThreadBack m_back;
    id m_notifier;
}
-(bool)create:(id)notifier :(const struct EPUBThreadBack*)disp;
-(void)destroy;
-(void)start_render:(EPUBCache *)cache;
-(void)end_render:(EPUBCache *)cache;
-(void)start_find:(EPUBVFinder *)finder;
-(void)end_page:(EPUBPage *)page;

-(void)notify_render:(EPUBCache *)cache;
-(void)notify_dealloc:(EPUBCache *)cache;
-(void)notify_find:(EPUBVFinder *)finder;
@end
