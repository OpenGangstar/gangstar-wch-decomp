#ifndef WCH_CORE_IPADTHREAD_H
#define WCH_CORE_IPADTHREAD_H

#if defined(__APPLE__)
typedef struct _opaque_pthread_t* pthread_t;
extern "C" {
int pthread_join(pthread_t thread, void** result);
int sched_yield();
}

// iPad only (vtable 0x4b865c, 12 bytes): a pthread wrapper. Its name is not
// known, nor is a function that starts the thread: the linker stripped it.
class UnknownA2d44 {
public:
    UnknownA2d44();
    virtual ~UnknownA2d44();
    virtual void run() = 0;
    void yield();
    void join();
    void stop()
    {
        if (running) {
            stopRequested = true;
            join();
        }
    }

protected:
    bool running;       // +0x4
    bool stopRequested; // +0x5
    pthread_t thread;   // +0x8
};
#endif

#endif
