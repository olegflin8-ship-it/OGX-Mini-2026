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
    if (len < 10)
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

    // Формат PS3 / DualShock 3 HID (report[0] == 0x01, длина >= 10 байт)
    // Байт 2: Select, L3, R3, Start, D-Pad Up, Right, Down, Left
    if (report[2] & 0x01) gp_in.buttons |= gamepad.MAP_BUTTON_BACK;  // Select
    if (report[2] & 0x02) gp_in.buttons |= gamepad.MAP_BUTTON_L3;    // L3
    if (report[2] & 0x04) gp_in.buttons |= gamepad.MAP_BUTTON_R3;    // R3
    if (report[2] & 0x08) gp_in.buttons |= gamepad.MAP_BUTTON_START; // Start

    if (report[2] & 0x10) gp_in.dpad |= gamepad.MAP_DPAD_UP;
    if (report[2] & 0x20) gp_in.dpad |= gamepad.MAP_DPAD_RIGHT;
    if (report[2] & 0x40) gp_in.dpad |= gamepad.MAP_DPAD_DOWN;
    if (report[2] & 0x80) gp_in.dpad |= gamepad.MAP_DPAD_LEFT;

    // Байт 3: L2, R2, L1, R1, Треугольник, Круг, Крестик, Квадрат
    if (report[3] & 0x04) gp_in.buttons |= gamepad.MAP_BUTTON_LB; // L1
    if (report[3] & 0x08) gp_in.buttons |= gamepad.MAP_BUTTON_RB; // R1
    if (report[3] & 0x10) gp_in.buttons |= gamepad.MAP_BUTTON_Y;  // Треугольник
    if (report[3] & 0x20) gp_in.buttons |= gamepad.MAP_BUTTON_B;  // Круг
    if (report[3] & 0x40) gp_in.buttons |= gamepad.MAP_BUTTON_A;  // Крестик
    if (report[3] & 0x80) gp_in.buttons |= gamepad.MAP_BUTTON_X;  // Квадрат

    // Курки L2 / R2 (используем аналоговые значения из байтов 18-19 если доступны, иначе цифровые биты из байта 3)
    if (len >= 20 && (report[18] > 0 || report[19] > 0))
    {
        gp_in.trigger_l = report[18];
        gp_in.trigger_r = report[19];
    }
    else
    {
        gp_in.trigger_l = (report[3] & 0x01) ? Range::MAX<uint8_t> : Range::MIN<uint8_t>;
        gp_in.trigger_r = (report[3] & 0x02) ? Range::MAX<uint8_t> : Range::MIN<uint8_t>;
    }

    // Аналоговые стики: байты 6-7 (левый), байты 8-9 (правый)
    std::tie(gp_in.joystick_lx, gp_in.joystick_ly) = gamepad.scale_joystick_l(report[6], report[7]);
    std::tie(gp_in.joystick_rx, gp_in.joystick_ry) = gamepad.scale_joystick_r(report[8], report[9]);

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
