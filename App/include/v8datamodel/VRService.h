#pragma once

#include "V8DataModel/DataModel.h" 

#define NKEYSTATES 512

namespace RBX
{
    class Humanoid;
    class Camera;
    class Frame;
    class ScreenGui;

    extern const char* const sVRService;

    class VRService
        : public DescribedCreatable<VRService, Instance, sVRService, Reflection::ClassDescriptor::INTERNAL_LOCAL>
        , public Service
    {
    public:
        enum UserCFrame
        {
            USERCFRAME_HEAD,
            USERCFRAME_LEFTHAND,
            USERCFRAME_RIGHTHAND,
            USERCFRAME_COUNT
        };
    private:

        // VR Stuff
        bool vrEnabled;
        bool recenterUserHeadCFrameRequested;
        CoordinateFrame userHeadCFrame;
        CoordinateFrame userCFrame[USERCFRAME_COUNT];

    public:
        VRService();
        ~VRService()
        {
        }

        // VR
        bool getVREnabled() const { return vrEnabled; }
        const CoordinateFrame& getUserHeadCFrame() const { return userHeadCFrame; }
        const CoordinateFrame& getUserCFrame(UserCFrame type) const { return userCFrame[type]; }
        CoordinateFrame getUserCFrameLua(UserCFrame type) { return userCFrame[type]; }

        void recenterUserHeadCFrame();

        rbx::signal<void(UserCFrame, CoordinateFrame)> userCFrameChanged;

        // these are set by client to communicate VR support to game
        void setVREnabled(bool value);
        void setUserHeadCFrame(const CoordinateFrame& value);
        void setUserCFrame(UserCFrame type, const CoordinateFrame& value);

        bool checkAndClearRecenterUserHeadCFrameRequest();
    };
}

