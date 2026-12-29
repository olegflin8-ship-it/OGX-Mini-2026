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

    // Основные кнопки 1-4 (нижние 4 бита 5-го байта — точный порядок 1, 2, 3, 4)
    if (report[5] & 0x01) gp_in.buttons |= gamepad.MAP_BUTTON_A; // Кнопка 1
    if (report[5] & 0x02) gp_in.buttons |= gamepad.MAP_BUTTON_B; // Кнопка 2
    if (report[5] & 0x04) gp_in.buttons |= gamepad.MAP_BUTTON_X; // Кнопка 3
    if (report[5] & 0x08) gp_in.buttons |= gamepad.MAP_BUTTON_Y; // Кнопка 4

    // Бамперы L1 / R1 (кнопки 5 и 6 в 5-м байте)
    if (report[5] & 0x10) gp_in.buttons |= gamepad.MAP_BUTTON_LB; // Кнопка 5 (L1)
    if (report[5] & 0x20) gp_in.buttons |= gamepad.MAP_BUTTON_RB; // Кнопка 6 (R1)

    // Цифровые курки L2 / R2 (кнопки 7 и 8 в 5-м байте)
    gp_in.trigger_l = (report[5] & 0x40) ? Range::MAX<uint8_t> : Range::MIN<uint8_t>;
    gp_in.trigger_r = (report[5] & 0x80) ? Range::MAX<uint8_t> : Range::MIN<uint8_t>;

    // Системные кнопки 9-12 (нижние 4 бита 6-го байта)
    if (report[6] & 0x01) gp_in.buttons |= gamepad.MAP_BUTTON_BACK;  // Кнопка 9 (Select / Back)
    if (report[6] & 0x02) gp_in.buttons |= gamepad.MAP_BUTTON_START; // Кнопка 10 (Start)
    if (report[6] & 0x04) gp_in.buttons |= gamepad.MAP_BUTTON_L3;    // Кнопка 11 (нажатие левого стика)
    if (report[6] & 0x08) gp_in.buttons |= gamepad.MAP_BUTTON_R3;    // Кнопка 12 (нажатие правого стика)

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
    static uint32_t last_rumble_ms = 0;
    static uint8_t last_l = 0;
    static uint8_t last_r = 0;
    static uint8_t rumble_buf[8] = {0};

    uint32_t current_ms = time_us_32() / 1000;
    Gamepad::PadOut gp_out = gamepad.get_pad_out();
    const bool changed = (gp_out.rumble_l != last_l) || (gp_out.rumble_r != last_r);

    if (changed || ((gp_out.rumble_l > 0 || gp_out.rumble_r > 0) && (current_ms - last_rumble_ms >= 100)))
    {
        rumble_buf[0] = 0x00;
        rumble_buf[1] = 0x00;
        rumble_buf[2] = gp_out.rumble_l;
        rumble_buf[3] = gp_out.rumble_r;
        rumble_buf[4] = 0x00;
        rumble_buf[5] = 0x00;
        rumble_buf[6] = 0x00;
        rumble_buf[7] = 0x00;

        last_l = gp_out.rumble_l;
        last_r = gp_out.rumble_r;
        last_rumble_ms = current_ms;

        static const tusb_control_request_t req =
        {
            .bmRequestType = 0x21,
            .bRequest = 0x09, // SET_REPORT
            .wValue = (HID_REPORT_TYPE_OUTPUT << 8) | 0x00,
            .wIndex = 0x0000,
            .wLength = sizeof(rumble_buf)
        };

        tuh_xfer_s xfer =
        {
            .daddr = address,
            .ep_addr = 0x00,
            .setup = &req,
            .buffer = rumble_buf,
            .complete_cb = nullptr,
            .user_data = 0
        };
        return tuh_control_xfer(&xfer);
    }
    return true;
}
