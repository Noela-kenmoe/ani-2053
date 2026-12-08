#include "NKThreading/NkThreadPool.h"
#include "NKThreading/NkSemaphore.h"
#include <cstdio>


using namespace nkentseu;
static NkString RunOrder(bool high_first) {
    nkentseu::threading::NkThreadPool pool(1) ; // un seul ouvrier
    nkentseu::threading::NkSemaphore gate(0) ;
    NkString order ;

    pool.Enqueue([&]() { gate.Acquire() ; }) ;
    if ( !high_first) {
        pool.EnqueuePriority([&]() { if (!order.  Empty()) order += " puis "; order += ("basse") ; }, -2) ;
        pool.EnqueuePriority([&]() { if (!order.Empty()) order += " puis "; order += ("haute") ; }, +2) ;
    } else {
        pool.EnqueuePriority([&]() { if (!order.Empty()) order += " puis "; order += ("haute") ; }, +2) ;
        pool.EnqueuePriority([&]() { if (!order.Empty()) order += " puis "; order += ("basse") ; }, -2) ;
    }
    (void)gate.Release() ;
    pool.Join() ;
    return order ;
}

int main() {
    const NkString r1 = RunOrder(false) ;
    const char* ok1 = (r1 == "haute puis basse") ? "OK" : "ECHEC" ;
    std ::printf("basse soumise en premier : obtenu %s, attendu haute puis basse %s\n", r1.Data(), ok1) ;

    const NkString r2 = RunOrder(true) ;
    const char* ok2 = (r2 == "haute puis basse") ? "OK" : "ECHEC" ;
    std ::printf("haute soumise en premier : obtenu %s, attendu haute puis basse %s\n", r2.Data(), ok2) ;
    return 0 ;
}
