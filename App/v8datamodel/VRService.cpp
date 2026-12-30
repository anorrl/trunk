#include "stdafx.h"

#include "V8DataModel/VRService.h"

namespace RBX {

    namespace Reflection {
        template<>
        EnumDesc<VRService::UserCFrame>::EnumDesc()
            :EnumDescriptor("UserCFrame")
        {
            addPair(VRService::USERCFRAME_HEAD, "Head");
            addPair(VRService::USERCFRAME_LEFTHAND, "LeftHand");
            addPair(VRService::USERCFRAME_RIGHTHAND, "RightHand");
        }

        template<>
        VRService::UserCFrame& Variant::convert<VRService::UserCFrame>(void)
        {
            return genericConvert<VRService::UserCFrame>();
        }
    } // namespace Reflection

    template<>
    bool StringConverter<VRService::UserCFrame>::convertToValue(const std::string& text, VRService::UserCFrame& value)
    {
        return Reflection::EnumDesc<VRService::UserCFrame>::singleton().convertToValue(text.c_str(), value);
    }

    const char* const sVRService = "VRService";

    REFLECTION_BEGIN();
    // VR Stuff
    static const Reflection::PropDescriptor<VRService, CoordinateFrame> prop_UserHeadCFrame("UserHeadCFrame", category_Data, &VRService::getUserHeadCFrame, NULL, Reflection::PropertyDescriptor::Attributes::deprecated());

    static const Reflection::PropDescriptor<VRService, bool> prop_VREnabled("VREnabled", category_Data, &VRService::getVREnabled, NULL);
    static const Reflection::BoundFuncDesc<VRService, void()> func_RecenterUserHeadCFrame(&VRService::recenterUserHeadCFrame, "RecenterUserHeadCFrame", Security::None);
    static const Reflection::BoundFuncDesc<VRService, CoordinateFrame(VRService::UserCFrame)> func_GetUserCFrame(&VRService::getUserCFrameLua, "GetUserCFrame", "type", Security::None);
    static const Reflection::EventDesc<VRService, void(VRService::UserCFrame, CoordinateFrame value)> event_UserCFrameChanged(&VRService::userCFrameChanged, "UserCFrameChanged", "type", "value", Security::None);

    REFLECTION_END();

    VRService::VRService() :
        vrEnabled(false),
        recenterUserHeadCFrameRequested(false)
    {
    }

    void VRService::setVREnabled(bool value)
    {
        if (vrEnabled != value)
        {
            vrEnabled = value;
            raisePropertyChanged(prop_VREnabled);
        }
    }

    void VRService::setUserHeadCFrame(const CoordinateFrame& value)
    {
        if (userHeadCFrame != value)
        {
            userHeadCFrame = value;
            raisePropertyChanged(prop_UserHeadCFrame);
        }
    }

    void VRService::setUserCFrame(UserCFrame type, const CoordinateFrame& value)
    {
        if (userCFrame[type] != value)
        {
            userCFrame[type] = value;
            userCFrameChanged(type, value);
        }
    }

    void VRService::recenterUserHeadCFrame()
    {
        recenterUserHeadCFrameRequested = true;
    }

    bool VRService::checkAndClearRecenterUserHeadCFrameRequest()
    {
        bool result = recenterUserHeadCFrameRequested;

        recenterUserHeadCFrameRequested = false;

        return result;
    }

} // Namespace RBX
