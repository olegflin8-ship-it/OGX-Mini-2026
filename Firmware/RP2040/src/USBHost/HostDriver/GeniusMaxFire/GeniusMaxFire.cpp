#include <cstring>
#include <tuple>

#include "host/usbh.h"
#include "class/hid/hid_host.h"

#include "USBHost/HostDriver/GeniusMaxFire/GeniusMaxFire.h"

void GeniusMaxFireHost::initialize(Gamepad& gamepad, uint8_t address, uint8_t instance, const uint8_t* report_desc, uint16_t desc_len)
{
    gamepad.set_analog_host(false);
    has_prev_ = false;
    tuh_hid_receive_report(address, instance);
}

void GeniusMaxFireHost::process_report(Gamepad& gamepad, uint8_t address, uint8_t instance, const uint8_t* report, uint16_t len)
{
    if (len < 6)
    {
        tuh_hid_receive_report(address, instance);
        return;
    }

    const size_t cmp_len = (len < sizeof(prev_report_)) ? len : sizeof(prev_report_);
    if (has_prev_ && std::memcmp(prev_report_, report, cmp_len) == 0)
    {
        tuh_hid_receive_report(address, instance);
        return;
    }

    Gamepad::PadIn gp_in;

    // Крестовина Hat Switch (нижние 4 бита 4-го байта: 0=Up, 1=UpRight, ..., 7=UpLeft)
    switch (report[4] & 0x0F)
    {
        case 0x00: gp_in.dpad |= gamepad.MAP_DPAD_UP;         break;
        case 0x01: gp_in.dpad |= gamepad.MAP_DPAD_UP_RIGHT;   break;
        case 0x02: gp_in.dpad |= gamepad.MAP_DPAD_RIGHT;      break;
        case 0x03: gp_in.dpad |= gamepad.MAP_DPAD_DOWN_RIGHT; break;
        case 0x04: gp_in.dpad |= gamepad.MAP_DPAD_DOWN;       break;
        case 0x05: gp_in.dpad |= gamepad.MAP_DPAD_DOWN_LEFT;  break;
        case 0x06: gp_in.dpad |= gamepad.MAP_DPAD_LEFT;       break;
        case 0x07: gp_in.dpad |= gamepad.MAP_DPAD_UP_LEFT;    break;
        default:   break;
    }

    // Основные кнопки face_1..4 (верхние 4 бита 4-го байта)
    if (report[4] & 0x10) gp_in.buttons |= gamepad.MAP_BUTTON_X; // face_1 (button 0)
    if (report[4] & 0x20) gp_in.buttons |= gamepad.MAP_BUTTON_A; // face_2 (button 1)
    if (report[4] & 0x40) gp_in.buttons |= gamepad.MAP_BUTTON_B; // face_3 (button 2)
    if (report[4] & 0x80) gp_in.buttons |= gamepad.MAP_BUTTON_Y; // face_4 (button 3)

    // Кнопки 4..11 (5-й байт)
    if (report[5] & 0x01) gp_in.buttons |= gamepad.MAP_BUTTON_LB;    // shoulder_l (button 4)
    if (report[5] & 0x02) gp_in.buttons |= gamepad.MAP_BUTTON_RB;    // shoulder_r (button 5)
    if (report[5] & 0x10) gp_in.buttons |= gamepad.MAP_BUTTON_BACK;  // select (button 8)
    if (report[5] & 0x20) gp_in.buttons |= gamepad.MAP_BUTTON_START; // start (button 9)
    if (report[5] & 0x40) gp_in.buttons |= gamepad.MAP_BUTTON_L3;    // stick_l3 (button 10)
    if (report[5] & 0x80) gp_in.buttons |= gamepad.MAP_BUTTON_R3;    // stick_r3 (button 11)

    // Цифровые курки L2 / R2 (button 6 и button 7)
    gp_in.trigger_l = (report[5] & 0x04) ? Range::MAX<uint8_t> : Range::MIN<uint8_t>;
    gp_in.trigger_r = (report[5] & 0x08) ? Range::MAX<uint8_t> : Range::MIN<uint8_t>;

    // Аналоговые стики (оси 0..3)
    std::tie(gp_in.joystick_lx, gp_in.joystick_ly) = gamepad.scale_joystick_l(report[0], report[1]);
    std::tie(gp_in.joystick_rx, gp_in.joystick_ry) = gamepad.scale_joystick_r(report[2], report[3]);

    gamepad.set_pad_in(gp_in);

    std::memcpy(prev_report_, report, cmp_len);
    has_prev_ = true;

    tuh_hid_receive_report(address, instance);
}

bool GeniusMaxFireHost::send_feedback(Gamepad& gamepad, uint8_t address, uint8_t instance)
{
    manage_rumble(gamepad);
    return true;
}

