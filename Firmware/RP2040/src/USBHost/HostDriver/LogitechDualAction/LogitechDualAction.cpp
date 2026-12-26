#include <cstring>
#include <tuple>

#include "host/usbh.h"
#include "class/hid/hid_host.h"

#include "USBHost/HostDriver/LogitechDualAction/LogitechDualAction.h"

void LogitechDualActionHost::initialize(Gamepad& gamepad, uint8_t address, uint8_t instance, const uint8_t* report_desc, uint16_t desc_len)
{
    gamepad.set_analog_host(false);
    has_prev_ = false;
    tuh_hid_receive_report(address, instance);
}

void LogitechDualActionHost::process_report(Gamepad& gamepad, uint8_t address, uint8_t instance, const uint8_t* report, uint16_t len)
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

    // Крестовина (нижние 4 бита 4-го байта: 0=Up, 1=UpRight, ..., 7=UpLeft, 8=Center)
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

    // Основные кнопки 1-4 (верхние 4 бита 4-го байта)
    if (report[4] & 0x10) gp_in.buttons |= gamepad.MAP_BUTTON_X; // Кнопка 1 (левая)
    if (report[4] & 0x20) gp_in.buttons |= gamepad.MAP_BUTTON_A; // Кнопка 2 (нижняя)
    if (report[4] & 0x40) gp_in.buttons |= gamepad.MAP_BUTTON_B; // Кнопка 3 (правая)
    if (report[4] & 0x80) gp_in.buttons |= gamepad.MAP_BUTTON_Y; // Кнопка 4 (верхняя)

    // Кнопки 5-12 (5-й байт)
    if (report[5] & 0x01) gp_in.buttons |= gamepad.MAP_BUTTON_LB;    // Кнопка 5 (L1)
    if (report[5] & 0x02) gp_in.buttons |= gamepad.MAP_BUTTON_RB;    // Кнопка 6 (R1)
    if (report[5] & 0x10) gp_in.buttons |= gamepad.MAP_BUTTON_BACK;  // Кнопка 9 (Back / Select)
    if (report[5] & 0x20) gp_in.buttons |= gamepad.MAP_BUTTON_START; // Кнопка 10 (Start)
    if (report[5] & 0x40) gp_in.buttons |= gamepad.MAP_BUTTON_L3;    // Кнопка 11 (нажатие левого стика)
    if (report[5] & 0x80) gp_in.buttons |= gamepad.MAP_BUTTON_R3;    // Кнопка 12 (нажатие правого стика)

    // Курки L2 / R2 (кнопки 7 и 8 в 5-м байте — цифровые)
    gp_in.trigger_l = (report[5] & 0x04) ? Range::MAX<uint8_t> : Range::MIN<uint8_t>;
    gp_in.trigger_r = (report[5] & 0x08) ? Range::MAX<uint8_t> : Range::MIN<uint8_t>;

    // Аналоговые стики (байты 0..3)
    std::tie(gp_in.joystick_lx, gp_in.joystick_ly) = gamepad.scale_joystick_l(report[0], report[1]);
    std::tie(gp_in.joystick_rx, gp_in.joystick_ry) = gamepad.scale_joystick_r(report[2], report[3]);

    gamepad.set_pad_in(gp_in);

    std::memcpy(prev_report_, report, cmp_len);
    has_prev_ = true;

    tuh_hid_receive_report(address, instance);
}

bool LogitechDualActionHost::send_feedback(Gamepad& gamepad, uint8_t address, uint8_t instance)
{
    manage_rumble(gamepad);
    return true;
}

