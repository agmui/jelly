//
// Created by agmui on 1/7/26.
//

#ifndef JELLY_MOUSECODES_H
#define JELLY_MOUSECODES_H

#include <cstdint>

namespace jel{

namespace Mouse {

    enum MouseCode : uint16_t {
        // From glfw3.h
        mouse_button_1 = 0,
        mouse_button_2 = 1,
        mouse_button_3 = 2,
        mouse_button_4 = 3,
        mouse_button_5 = 4,
        mouse_button_6 = 5,
        mouse_button_7 = 6,
        mouse_button_8 = 7,
        mouse_left = mouse_button_1,
        mouse_right = mouse_button_2,
        mouse_middle = mouse_button_3
    };

    constexpr const char* const MouseCodeToStr[]{
            "mouse_left",
            "mouse_right",
            "mouse_middle",
            "mouse_btn_4",
            "mouse_btn_5",
            "mouse_btn_6",
            "mouse_btn_7",
            "mouse_btn_8",
            "mouse_left",
            "mouse_right",
            "mouse_middle",
    };
    inline constexpr const char* MouseCodeToString(MouseCode mouseCode) {
        return MouseCodeToStr[mouseCode];
    }

    inline constexpr const char* MouseCodeToStringSwitch(MouseCode mouseCode) {
        switch (mouseCode) {
            case mouse_button_1: return "mouse_left";
            case mouse_button_2: return "mouse_right";
            case mouse_button_3: return "mouse_middle";
            case mouse_button_4: return "mouse_button_4";
            case mouse_button_5: return "mouse_button_5";
            case mouse_button_6: return "mouse_button_6";
            case mouse_button_7: return "mouse_button_7";
            case mouse_button_8: return "mouse_button_8";
            default: return "Unknown";
        }
    }
}

}
#endif //JELLY_MOUSECODES_H
