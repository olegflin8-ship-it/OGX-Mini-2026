#ifndef _LOGITECH_DUAL_ACTION_HOST_H_
#define _LOGITECH_DUAL_ACTION_HOST_H_

#include <cstdint>

#include "USBHost/HostDriver/HostDriver.h"

class LogitechDualActionHost : public HostDriver
{
public:
    LogitechDualActionHost(uint8_t idx)
        : HostDriver(idx) {}

    void initialize(Gamepad& gamepad, uint8_t address, uint8_t instance, const uint8_t* report_desc, uint16_t desc_len) override;
    void process_report(Gamepad& gamepad, uint8_t address, uint8_t instance, const uint8_t* report, uint16_t len) override;
    bool send_feedback(Gamepad& gamepad, uint8_t address, uint8_t instance) override;

private:
    uint8_t prev_report_[8]{};
    bool has_prev_{false};
};

#endif // _LOGITECH_DUAL_ACTION_HOST_H_

