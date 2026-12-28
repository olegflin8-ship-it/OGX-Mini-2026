#include <cstring>
#include <tuple>

#include "host/usbh.h"
#include "class/hid/hid_host.h"

#include "USBHost/HostDriver/PS2Adapter/PS2Adapter.h"

void PS2AdapterHost::initialize(Gamepad& gamepad, uint8_t address, uint8_t instance, const uint8_t* report_desc, uint16_t desc_len)
{
    gamepad.set_analog_host(false);
    has_prev_ = false;
    tuh_hid_receive_report(address, instance);
}

void PS2AdapterHost::process_report(Gamepad& gamepad, uint8_t address, uint8_t instance, const uint8_t* report, uint16_t len)
{
    if (len < 7)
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

    // Байт 0: Треугольник, Круг, Крестик, Квадрат, L1, R1, L2, R2
    if (report[0] & 0x01) gp_in.buttons |= gamepad.MAP_BUTTON_Y;  // Треугольник
    if (report[0] & 0x02) gp_in.buttons |= gamepad.MAP_BUTTON_B;  // Круг
    if (report[0] & 0x04) gp_in.buttons |= gamepad.MAP_BUTTON_A;  // Крестик
    if (report[0] & 0x08) gp_in.buttons |= gamepad.MAP_BUTTON_X;  // Квадрат
    if (report[0] & 0x10) gp_in.buttons |= gamepad.MAP_BUTTON_LB; // L1
    if (report[0] & 0x20) gp_in.buttons |= gamepad.MAP_BUTTON_RB; // R1

    // Цифровые курки L2 / R2 (биты 0x40 и 0x80 в байте 0)
    gp_in.trigger_l = (report[0] & 0x40) ? Range::MAX<uint8_t> : Range::MIN<uint8_t>;
    gp_in.trigger_r = (report[0] & 0x80) ? Range::MAX<uint8_t> : Range::MIN<uint8_t>;

    // Байт 1: Select, Start, L3, R3
    if (report[1] & 0x01) gp_in.buttons |= gamepad.MAP_BUTTON_BACK;  // Select
    if (report[1] & 0x02) gp_in.buttons |= gamepad.MAP_BUTTON_START; // Start
    if (report[1] & 0x04) gp_in.buttons |= gamepad.MAP_BUTTON_L3;    // L3
    if (report[1] & 0x08) gp_in.buttons |= gamepad.MAP_BUTTON_R3;    // R3

    // Байт 2: Крестовина Hat Switch (нижние 4 бита: 0=Up, 1=UpRight, ..., 7=UpLeft)
    switch (report[2] & 0x0F)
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

    // Аналоговые стики: байты 3-4 (левый), байты 5-6 (правый)
    std::tie(gp_in.joystick_lx, gp_in.joystick_ly) = gamepad.scale_joystick_l(report[3], report[4]);
    std::tie(gp_in.joystick_rx, gp_in.joystick_ry) = gamepad.scale_joystick_r(report[5], report[6]);

    gamepad.set_pad_in(gp_in);

    std::memcpy(prev_report_, report, cmp_len);
    has_prev_ = true;

    tuh_hid_receive_report(address, instance);
}

bool PS2AdapterHost::send_feedback(Gamepad& gamepad, uint8_t address, uint8_t instance)
{
    manage_rumble(gamepad);
    return true;
}
