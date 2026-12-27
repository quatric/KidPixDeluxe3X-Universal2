// Core Audio style helper classes used by Kid Pix 3D's frameworks.
#ifndef SMKCoreAdditions_h
#define SMKCoreAdditions_h

#include <CoreFoundation/CoreFoundation.h>
#include <pthread.h>
#include <stdint.h>
#include <exception>
#include <map>
#include <set>

typedef uint64_t CAHostTime;

void LogError(const char *fmt, ...);
void LogWarning(const char *fmt, ...);
void CADebuggerStop();

class CAException : public std::exception {
  public:
    CAException(int32_t err) : mError(err) {}
    virtual ~CAException() throw() {}
    virtual const char *what() const throw();
    int32_t GetError() const
    {
        return mError;
    }

  private:
    int32_t mError;
};

class CAHostTimeBase {
  public:
    static void Initialize();
    static uint64_t GetCurrentTime();
    static uint64_t ConvertToNanos(uint64_t host);
    static uint64_t ConvertFromNanos(uint64_t nanos);
    static double sFrequency;
    static uint32_t sToNanosNumerator, sToNanosDenominator, sFromNanosNumerator, sFromNanosDenominator;
    static bool sIsInited, sUseMicroseconds;
    static uint32_t sMinDelta;
};

class CAMutex {
  public:
    CAMutex(const char *name);
    virtual ~CAMutex();
    virtual bool Lock();
    virtual void Unlock();
    virtual bool Try(bool &outWasLocked);
    class Locker {
      public:
        Locker(CAMutex &m) : mMutex(m), mNeedsRelease(m.Lock()) {}
        ~Locker()
        {
            if (mNeedsRelease) mMutex.Unlock();
        }

      private:
        CAMutex &mMutex;
        bool mNeedsRelease;
    };

  protected:
    const char *mName;
    pthread_mutex_t mMutex;
    pthread_t mOwner;
};

class CAGuard : public CAMutex {
  public:
    CAGuard(const char *name);
    virtual ~CAGuard();
    void Wait();
    bool WaitFor(uint64_t nanos);
    bool WaitUntil(uint64_t hostTime);
    void Notify();
    void NotifyAll();

  private:
    pthread_cond_t mCondVar;
};

class CAConditionGuard : public CAGuard {
  public:
    CAConditionGuard(const char *name, uint32_t cond = 0) : CAGuard(name), mCondition(cond) {}
    void LockWhenCondition(uint32_t cond);
    bool LockWhenConditionFor(uint32_t cond, uint64_t nanos, bool &outLocked);
    bool LockWhenConditionBefore(uint32_t cond, uint64_t hostTime, bool &outLocked);
    bool TryLockWhenCondition(uint32_t cond, bool &outLocked);
    void UnlockWithCondition(uint32_t cond);

  private:
    uint32_t mCondition;
};

class CAPThread {
  public:
    typedef void *(*ThreadRoutine)(void *);
    CAPThread(ThreadRoutine inThreadRoutine, void *inParameter, uint32_t inPriority, bool inFixedPriority);
    CAPThread(ThreadRoutine inThreadRoutine, void *inParameter, uint32_t inPeriod, uint32_t inComputation,
              uint32_t inConstraint, bool inIsPreemptible);
    virtual ~CAPThread();
    void Start();
    uint32_t GetScheduledPriority();
    void SetPriority(uint32_t inPriority, bool inFixedPriority);
    void SetTimeConstraints(uint32_t inPeriod, uint32_t inComputation, uint32_t inConstraint, bool inIsPreemptible);
    static uint32_t getScheduledPriority(pthread_t inThread, int inPriorityKind);

  private:
    static void *Entry(CAPThread *inThread);
    pthread_t mPThread;
    uint32_t mSpawningThreadPriority;
    ThreadRoutine mThreadRoutine;
    void *mThreadParameter;
    uint32_t mPriority, mPeriod, mComputation, mConstraint;
    bool mIsPreemptible, mFixedPriority, mTimeConstraintSet;
};

class CAAutoreleasePool {
  public:
    CAAutoreleasePool();
    ~CAAutoreleasePool();

  private:
    void *mPool;
};

class CAAutoRemovableObject;

class CAAutoDeletePool {
  public:
    static CAAutoDeletePool *GetSharedInstance();
    static double sFireInterval;
    void Init();
    void Uninit();
    void Reinit();
    void Print();
    void RemoveObjects();
    void Add(CAAutoRemovableObject *o);
    void Remove(CAAutoRemovableObject *o);

  private:
    CAAutoDeletePool();
    static void TimerCallback(CFRunLoopTimerRef timer, void *info);
    CFRunLoopTimerRef mTimer;
    bool mHasTimer;
    std::set<CAAutoRemovableObject *> mObjects;
    CAMutex mMutex;
};

// An object that deletes itself once nobody has touched it for a while.
class CAAutoRemovableObject {
  public:
    static const double kDefaultDeleteInterval;
    static void Initialize(double deleteInterval);
    CAAutoRemovableObject();
    virtual ~CAAutoRemovableObject();
    virtual bool IsExpired();
    virtual void Remove();
    double GetDeleteInterval() const
    {
        return mDeleteInterval;
    }
    void SetDeleteInterval(double d)
    {
        mDeleteInterval = d;
    }
    void Touch();

  private:
    double mDeleteInterval;
    CFAbsoluteTime mLastUse;
};

class CACFString {
  public:
    static uint32_t GetStringByteLength(const CFStringRef s, CFStringEncoding encoding);
    static void GetCString(const CFStringRef s, char *buf, uint32_t &ioSize, CFStringEncoding encoding);
    static void GetUnicodeString(const CFStringRef s, UniChar *buf, uint32_t &ioChars);
    CACFString(CFStringRef s = NULL, bool release = true) : mString(s), mRelease(release) {}
    ~CACFString()
    {
        if (mRelease && mString) CFRelease(mString);
    }
    CFStringRef GetCFString() const
    {
        return mString;
    }

  private:
    CFStringRef mString;
    bool mRelease;
};
bool operator==(const CACFString &a, const CACFString &b);
bool operator<(const CACFString &a, const CACFString &b);

class CACFNumber {
  public:
    CACFNumber(CFNumberRef n = NULL) : mNumber(n) {}
    // The value as a 16.16 fixed-point number, returned as a float.
    float GetFixed32() const;
    int32_t GetSInt32() const;

  private:
    CFNumberRef mNumber;
};

class CACFDictionary {
  public:
    static CFDictionaryRef DictionaryNamed(CFStringRef name, CFStringRef extension);
    static CFDictionaryRef DictionaryNamedInBundle(CFStringRef name, CFBundleRef bundle, CFStringRef extension);
    static CFDictionaryRef DictionaryWithContentsOfFile(CFURLRef url);
    static CFDictionaryRef DictionaryWithObjectForKey(const void *object, const void *key);
};

class CACFMachPort {
  public:
    typedef void (*Callback)(CFMachPortRef, void *, CFIndex, void *);
    CACFMachPort(Callback cb, void *info);
    virtual ~CACFMachPort();
    CFMachPortRef GetMachPort() const
    {
        return mPort;
    }

  protected:
    CFMachPortRef mPort;
    CFRunLoopSourceRef mSource;
};

class CACFLocalMessagePort {
  public:
    typedef CFDataRef (*Callback)(CFMessagePortRef, SInt32, CFDataRef, void *);
    typedef void (*Invalidation)(CFMessagePortRef, void *);
    CACFLocalMessagePort(CFStringRef name, Callback cb, Invalidation inval, void *info);
    virtual ~CACFLocalMessagePort();

  private:
    CFMessagePortRef mPort;
    CFRunLoopSourceRef mSource;
};

class CACFRemoteMessagePort {
  public:
    typedef void (*Invalidation)(CFMessagePortRef, void *);
    CACFRemoteMessagePort(CFStringRef name, Invalidation inval);
    virtual ~CACFRemoteMessagePort();
    CFMessagePortRef GetMessagePort() const
    {
        return mPort;
    }

  private:
    CFMessagePortRef mPort;
};

class CACFRunLoopTimer {
  public:
    CACFRunLoopTimer(double interval, double firstFire);
    virtual ~CACFRunLoopTimer();
    void FireAt(double absoluteTime);
    virtual void Fire() {}
    void Cancel();

  private:
    static void TimerCallBack(CFRunLoopTimerRef t, CACFRunLoopTimer *self);
    CFRunLoopTimerRef mTimer;
};

class CAFileManager {
  public:
    static CAFileManager *GetDefaultManager();
    CAFileManager();
    virtual ~CAFileManager();
    bool FileExistsAtURL(CFURLRef url);
    bool FileExistsAtURL(CFURLRef url, bool &outIsDirectory);
    bool CreateFileAtURL(CFURLRef url);
    bool CreateFileAtPath(CFStringRef path);
    bool RemoveFileAtURL(CFURLRef url);
    bool RemoveFileAtPath(CFStringRef path);
    uint64_t GetFileSize(CFURLRef url);
    CFStringRef CopyFileSystemPath(CFURLRef url);
    char *CreateFileSystemRepresentation(CFURLRef url);
    // The FSRef and FSSpec conversions of the original rely on APIs that no
    // longer exist for 64-bit; they report failure.
    int32_t URLToFSRef(CFURLRef url, FSRef &outRef, bool &outIsDirectory);
};

class CAUserDefaults {
  public:
    static CAUserDefaults *GetStandardUserDefaults();
    CAUserDefaults();
    void RegisterDefaults(CFDictionaryRef defaults);
    CFTypeRef GetObjectForKey(CFStringRef key);
    void SetObjectForKey(const void *value, CFStringRef key);
    void Synchronize();
    CFDictionaryRef GetDictionaryRepresentation();
    void ReloadDictionaryRepresentation();
};

struct CANotification {
    CFStringRef mName;
    const void *mObject;
    void *mData;
    CANotification(CFStringRef name = NULL, const void *object = NULL, void *data = NULL)
        : mName(name), mObject(object), mData(data)
    {}
};
bool operator<(const CANotification &a, const CANotification &b);

class CANotificationCenter {
  public:
    typedef void (*Callback)(void *observer, const CANotification &notification);
    static CANotificationCenter *GetDefaultCenter();
    static CFStringRef EveryName;
    static const void *EveryObject;
    CANotificationCenter();
    void AddObserver(void *observer, Callback cb, CFStringRef name, const void *object);
    void RemoveObserver(void *observer, CFStringRef name, const void *object);
    void PostNotification(const CANotification &notification);

  private:
    struct Observer {
        void *mObserver;
        Callback mCallback;
        bool operator<(const Observer &o) const;
    };
    typedef std::map<CANotification, std::set<Observer>> Map;
    Map mMap;
    CAMutex mMutex;
};

class CASharedLibrary {
  public:
    static void *LoadLibraryAndGetRoutineAddress(const char *routine, const char *library, const char *path);
    static void *GetRoutineAddressIfLibraryLoaded(const char *routine, const char *library, const char *path);
};

#endif
