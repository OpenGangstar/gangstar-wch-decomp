#ifndef WCH_INPUT_TOUCH_SCREEN_BASE_H
#define WCH_INPUT_TOUCH_SCREEN_BASE_H

#include "../core/FrameInterfaces.h"
#include "../core/Point2D.h"

namespace irr { namespace core { template<class T> class rect; } }
template<class T> struct Rct;
struct TouchIDList;

// Virtual call interface and recovered touch-slot layout.
class TouchScreenBase : public IUpdatable {
public:
    TouchScreenBase();
    virtual ~TouchScreenBase();
    virtual void update(double elapsed);
    virtual short getLeftBound() const = 0;
    virtual short getRightBound() const = 0;
    virtual short getTopBound() const = 0;
    virtual short getBottomBound() const = 0;
    virtual Rct<short> getDimension() const;
    virtual void getDimension(Rct<short>& result) const;
    virtual void touchBegan(const Point2D<short>& point, long id);
    virtual void touchMoved(const Point2D<short>& point, long id);
    virtual void touchEnded(const Point2D<short>& point, long id);
    virtual void touchCancelled(const Point2D<short>& point, long id);
    virtual bool isRegionPressed(const irr::core::rect<float>& region) const;
    virtual long getTouchIDInitiatedInRegion(const irr::core::rect<float>& region) const;
    virtual long getTouchIDInRegion(const irr::core::rect<float>& region) const;
    virtual Point2D<short>* getTouchPoint(long id);
    virtual Point2D<short>* getFirstTouchPoint(long id);
#if defined(__APPLE__)
    // iPad 1.0.0 only (0x27d04, vtable slot 0x48): the slot's previous point.
    virtual Point2D<short>* getPreviousTouchPoint(long id);
#endif
    virtual int getNumPoints(long id) const;
    virtual Point2D<short> getTouchDisplacement(long id) const;
    virtual int getSwipeDirection(long id) const;
    virtual TouchIDList getTouchIDList() const;

    // Seconds a released slot is kept before update() frees it.
    static const double CLEAN_UP_DELAY;

    static void ConvertCoord(Point2D<short>& point);
    void clear();
    void clearTouchPoint(long id);
    void enable();
    void disable();
    bool isEnabled() const;

protected:
    long getID(long externalId);

private:
    void _trace(const char* message) const;

    struct _TouchPointInfo {
        _TouchPointInfo() : hasPoints(false), active(false) {}
        ~_TouchPointInfo() __attribute__((used));

        Point2D<short> first;
        Point2D<short> current;
        Point2D<short> previous;
        double lastTouchTime;
        bool hasPoints;
        int numPoints;
        int swipeDirection;
        bool active;
        long externalId;
#if !defined(__APPLE__)
        unsigned char unknown52[4];
#endif
    };

    // Darwin aligns double to 4 bytes: the iPad has neither padding field
    // (slots of 52 bytes from offset 4; enabled at 0x1ac, see clear 0x27c38).
#if !defined(__APPLE__)
    unsigned char unknown4[4];
#endif
    _TouchPointInfo points[8];
    double currentTime;
    bool enabled;
    int slotCount;
};

#endif
