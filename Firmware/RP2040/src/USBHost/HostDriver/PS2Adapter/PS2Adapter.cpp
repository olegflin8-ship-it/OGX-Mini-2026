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

    // Если пакет начинается с Report ID 0x01 (стандартный формат PS3-клонов 19/27 байт), сдвигаем на 1 байт
    const uint8_t* p = (report[0] == 0x01 && len >= 8) ? (report + 1) : report;

    Gamepad::PadIn gp_in;

    // Кнопки 0..7 (p[0]) — раскладка по захвату controller_capture:
    // 0 = Triangle (Y), 1 = Circle (B), 2 = Cross (A), 3 = Square (X)
    if (p[0] & 0x01) gp_in.buttons |= gamepad.MAP_BUTTON_Y;  // Triangle (button 0)
    if (p[0] & 0x02) gp_in.buttons |= gamepad.MAP_BUTTON_B;  // Circle (button 1)
    if (p[0] & 0x04) gp_in.buttons |= gamepad.MAP_BUTTON_A;  // Cross (button 2)
    if (p[0] & 0x08) gp_in.buttons |= gamepad.MAP_BUTTON_X;  // Square (button 3)
    if (p[0] & 0x10) gp_in.buttons |= gamepad.MAP_BUTTON_LB; // L1 (button 4)
    if (p[0] & 0x20) gp_in.buttons |= gamepad.MAP_BUTTON_RB; // R1 (button 5)

    // Цифровые курки L2 / R2 (button 6 и button 7)
    gp_in.trigger_l = (p[0] & 0x40) ? Range::MAX<uint8_t> : Range::MIN<uint8_t>;
    gp_in.trigger_r = (p[0] & 0x80) ? Range::MAX<uint8_t> : Range::MIN<uint8_t>;

    // Кнопки 8..15 (p[1])
    if (p[1] & 0x01) gp_in.buttons |= gamepad.MAP_BUTTON_BACK;  // Select (button 8)
    if (p[1] & 0x02) gp_in.buttons |= gamepad.MAP_BUTTON_START; // Start (button 9)
    if (p[1] & 0x04) gp_in.buttons |= gamepad.MAP_BUTTON_L3;    // L3 (button 10)
    if (p[1] & 0x08) gp_in.buttons |= gamepad.MAP_BUTTON_R3;    // R3 (button 11)
    if (p[1] & 0x10) gp_in.buttons |= gamepad.MAP_BUTTON_SYS;   // PS / Home (button 12)

    // Крестовина Hat Switch в p[2] (если адаптер передаёт её отдельно в аналоговом режиме)
    switch (p[2] & 0x0F)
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

    // Оси 0..3 (p[3]..p[6]): левый и правый стики (при выкл. ANALOG крестовина двигает оси 0 и 1)
    std::tie(gp_in.joystick_lx, gp_in.joystick_ly) = gamepad.scale_joystick_l(p[3], p[4]);
    std::tie(gp_in.joystick_rx, gp_in.joystick_ry) = gamepad.scale_joystick_r(p[5], p[6]);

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

