// Copyright 2021 Dolphin MMJR
// Licensed under GPLv2+
// Refer to the license.txt file included.

#include "AndroidHotkey.h"

#include <algorithm>
#include <array>
#include <iterator>

#include "Common/StringUtil.h"
#include <Core/Config/MainSettings.h>
#include "Core/Config/GraphicsSettings.h"
#include "VideoCommon/OnScreenDisplay.h"
#include "VideoCommon/VideoConfig.h"

namespace AndroidHotkey
{
#define SHOW_MESSAGE(x) if (showMessage) { OSD::AddMessage(x); }

namespace
{
constexpr std::array<int, 10> INTERNAL_RESOLUTIONS = {
    EFB_SCALE_AUTO_INTEGRAL, 100, 150, 200, 250, 300, 350, 400, 500, 600};

void ChangeInternalResolution(int direction, bool showMessage)
{
    const int current_scale = Config::Get(Config::GFX_EFB_SCALE);
    int new_scale = current_scale;

    if (direction > 0)
    {
        const auto next = std::upper_bound(INTERNAL_RESOLUTIONS.begin(),
                                           INTERNAL_RESOLUTIONS.end(), current_scale);
        if (next != INTERNAL_RESOLUTIONS.end())
            new_scale = *next;
    }
    else
    {
        const auto previous = std::lower_bound(INTERNAL_RESOLUTIONS.begin(),
                                               INTERNAL_RESOLUTIONS.end(), current_scale);
        if (previous != INTERNAL_RESOLUTIONS.begin())
            new_scale = *std::prev(previous);
    }

    if (new_scale == current_scale)
        return;

    Config::SetCurrent(Config::GFX_EFB_SCALE, new_scale);

    if (new_scale == EFB_SCALE_AUTO_INTEGRAL)
        SHOW_MESSAGE("Internal Resolution: Auto (integral)")
    else
        SHOW_MESSAGE(StringFromFormat("Internal Resolution: %gx", new_scale / 100.0))
}
}  // namespace

bool onHotkeyEvent(int id, bool showMessage)
{
    bool newValue;
    switch (id)
    {
        case Hotkey::HK_TOGGLE_SKIP_EFB_ACCESS:
            newValue = !Config::Get(Config::GFX_HACK_EFB_ACCESS_ENABLE);
            Config::SetCurrent(Config::GFX_HACK_EFB_ACCESS_ENABLE, newValue);
            SHOW_MESSAGE(StringFromFormat("Skip EFB Access from CPU: %s", newValue ? "OFF" : "ON"))
            // java code treats this setting as inverted, so invert it before it's returned
            newValue = !newValue;
            break;
        case Hotkey::HK_TOGGLE_EFBCOPIES:
            newValue = !Config::Get(Config::GFX_HACK_SKIP_EFB_COPY_TO_RAM);
            Config::SetCurrent(Config::GFX_HACK_SKIP_EFB_COPY_TO_RAM, newValue);
            SHOW_MESSAGE(StringFromFormat("Store EFB Copies to Texture: %s", newValue ? "ON" : "OFF"))
            break;
        case Hotkey::HK_TOGGLE_FAST_FORWARD:
            {
                float currentSpeed = Config::Get(Config::MAIN_EMULATION_SPEED);
                float newSpeed = (currentSpeed == 1.0f) ? 2.0f : 1.0f;
                Config::SetCurrent(Config::MAIN_EMULATION_SPEED, newSpeed);
                SHOW_MESSAGE(StringFromFormat("Emulation Speed: %s", (newSpeed == 2.0f) ? "200%" : "100%"))
                newValue = (newSpeed == 2.0f);
                break;
            }
        case Hotkey::HK_INCREASE_INTERNAL_RESOLUTION:
            ChangeInternalResolution(1, showMessage);
            return false;
        case Hotkey::HK_DECREASE_INTERNAL_RESOLUTION:
            ChangeInternalResolution(-1, showMessage);
            return false;
        default:
            return false;
    }
    return newValue;
}
#undef SHOW_MESSAGE

bool getHotkeyState(int id) {
    switch (id)
    {
        case Hotkey::HK_TOGGLE_SKIP_EFB_ACCESS:
            return !Config::Get(Config::GFX_HACK_EFB_ACCESS_ENABLE);
        case Hotkey::HK_TOGGLE_EFBCOPIES:
            return Config::Get(Config::GFX_HACK_SKIP_EFB_COPY_TO_RAM);
        case Hotkey::HK_TOGGLE_FAST_FORWARD:
            return Config::Get(Config::MAIN_EMULATION_SPEED) == 2.0f;
        default:
            return false;
    }
}
} // namespace AndroidHotkey