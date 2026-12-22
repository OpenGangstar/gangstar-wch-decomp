#ifndef WCH_CORE_CAMERA_MANAGER_H
#define WCH_CORE_CAMERA_MANAGER_H

#include "SceneNode.h"
#include "TouchInterfaces.h"
#include "Vector3.h"
#include "Rect.h"

// Recovered call interface; complete manager layout remains unknown.
class LevelObject;
class Camera;
class SceneCamera;
class FollowCamera;
class LockCamera;
class VehicleCamera;
class FPSCamera;

template<class T>
class AnimatableType {
public:
#if defined(__APPLE__)
    // The iPad defines both out of line in CameraManager.cpp and calls them
    // directly (Darwin calls weak or coalesced functions through a pointer).
    AnimatableType();
    void Update(float elapsed);
#else
    AnimatableType() : interpolationMode(0), interpolate(true) {}
    void Update(float elapsed) __attribute__((weak));
#endif
    void begin(const T& from, T to, float time)
    {
        start = from;
        current = from;
        end = to;
        progress = 0.0f;
        interpolationMode = 1;
        duration = time;
        interpolate = true;
    }

    T start;
    T end;
    T current;
    float progress;
    int interpolationMode;
    bool interpolate;
    float duration;
};

#if defined(__APPLE__)
template<> AnimatableType<irr::core::vector3d<float> >::AnimatableType();
#endif

class CameraManager : public ITouchable {
public:
    static CameraManager* getInstance();
    ~CameraManager();
    void clean();
    virtual void processTouch(long touch);
    virtual void processTouchRelease();
    void setFOV(int degrees);
    int getFOV();
    irr::scene::ICameraSceneNode* getCamera() const;
    int getMode() const { return mode; }
    void debug(irr::video::IVideoDriver*);
    void setSceneCamera(SceneCamera* scene);
    void update(float);
    void goToSide(bool left);
    void goBehind(LevelObject* object);
    void enterMode(int mode, LevelObject* target, float transition, int flags);
    void setTouchScreenInputs(bool);
    virtual bool isUsed() const;
    const irr::core::vector3d<float>& getPosition() const;
    const irr::core::vector3d<float>& getLookAt() const;
    LevelObject* tappedTarget(const irr::core::position2d<int>& point,
                              const irr::core::vector3d<float>&) const;

    void updateUpVector(float angle);

private:
    LevelObject* getClickedTarget(irr::core::line3d<float> ray, bool primary) const;
    CameraManager(float nearDistance, float farDistance, float fov, LevelObject* target);
    bool updateTransition(float elapsed);
    static CameraManager* s_cm;

    unsigned int touch;
    irr::scene::ICameraSceneNode* cameraNode;
    LevelObject* target;
    int mode;
    Camera* currentCamera;
    FollowCamera* followCamera;
    LockCamera* lockCamera;
    VehicleCamera* vehicleCamera;
    unsigned int lastTapTime;
    FPSCamera* fpsCamera;
    unsigned char unknown44[4];
    AnimatableType<irr::core::vector3d<float> > positionTransition;
    AnimatableType<irr::core::vector3d<float> > targetTransition;
    bool touchScreenInputs;
    bool used;
    bool flag154;
    bool flag155;
    irr::core::position2d<int> touchPoint;
    int value164;
    int value168;
    SceneCamera* sceneCamera;
};

#endif
