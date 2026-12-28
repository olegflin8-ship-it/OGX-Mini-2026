#ifndef _HW_ID_H_
#define _HW_ID_H_

#include <cstdint>

#include "USBHost/HostDriver/HostDriver.h"

struct HardwareID
{
    uint16_t vid;
    uint16_t pid;
};

// DInput / generic HID; includes Xbox controllers when presented as HID (XInput uses class driver when possible)
static const HardwareID DINPUT_IDS[] =
{
    {0x044F, 0xB324}, // ThrustMaster Dual Trigger (PS3 mode)
    {0x0738, 0x8818}, // MadCatz Street Fighter IV Arcade FightStick
    {0x0810, 0x0003}, // Personal Communication Systems, Inc. Generic (PS2 -> USB)
    {0x0810, 0x0001}, // Twin USB Joystick (PS2 -> USB)
    {0x146B, 0x0902}, // BigBen Interactive Wired Mini PS3 Game Controller
    {0x2563, 0x0575}, // SHANWAN 2In1 USB Joystick
    {0x046D, 0xC218}, // Logitech RumblePad 2
    // Sony PlayStation (adapters / DualShock 2)
    {0x0E8F, 0x1009}, // Sony DualShock 2
    {0x05E3, 0x0596}, // Sony PlayStation Adapter
    {0x14FE, 0x232A}, // Sony PlayStation Adapter
    {0x6666, 0x0667}, // Sony PlayStation Adapter
    {0x04D9, 0x0F16}, // Sony PlayStation Controller Adapter
    {0x0925, 0x1802}, // Elecom PlayStation Adapter (Mayflash OEM)
    {0x120C, 0x0EF1}, // Brook PS2 Adapter
    {0x120C, 0x0C31}, // Brook Super Converter
    // 8BitDo / Xbox HID fallbacks
    {0x2DC8, 0x3016}, // 8BitDo wired XInput (HID fallback)
    {0x2DC8, 0x3106}, // 8BitDo wired XInput (HID fallback)
    {0x2DC8, 0x2101}, // 8BitDo Xbox One SN30 Pro
    {0x0E6F, 0x0131}, // Afterglow Xbox
    {0x0E6F, 0x0132}, // Afterglow Xbox
    {0x0E6F, 0x0134}, // Afterglow Xbox
    {0x0E6F, 0x1314}, // Afterglow Xbox
    {0x0E6F, 0x0113}, // Afterglow Xbox Controller
    {0x0E6F, 0x0213}, // Afterglow Xbox Controller
    {0x0E6F, 0x0413}, // Afterglow Xbox Controller
    {0x0E6F, 0x0139}, // Afterglow Xbox
    {0x12AB, 0x0301}, // Afterglow Xbox
    {0x1BAD, 0xF900}, // Afterglow Xbox
    {0x1BAD, 0x00FD}, // Xbox 360 Controller (PDP/hub)
    {0x1BAD, 0x01FD}, // Xbox 360 Controller
    {0x1BAD, 0x16F0}, // Xbox 360 Controller
    {0x1BAD, 0x028E}, // Xbox 360 Controller
    {0x0F0D, 0x0086}, // Hori Fighting Commander Xbox 360
    {0x0F0D, 0x00BA}, // Hori Fighting Commander Xbox 360
    {0x0738, 0x4718}, // Mad Catz Street Fighter 4 Xbox 360 FightStick
    {0x0738, 0x4716}, // Xbox 360 Controller
    {0x0738, 0x4520}, // Xbox 360 Controller
    {0x0738, 0x4426}, // Xbox 360 Controller
    {0x0738, 0x4726}, // Xbox 360 Controller
    {0x0738, 0xB726}, // Xbox 360 Controller
    {0x0738, 0x4736}, // Xbox 360 Controller
    {0x0738, 0x4728}, // Xbox 360 Fightpad
    {0x0738, 0x4516}, // Xbox Controller
    {0x0738, 0x4526}, // Xbox Controller
    {0x0738, 0x4536}, // Xbox Controller
    {0x0738, 0x4586}, // Xbox Controller
    {0x045E, 0x0028}, // Microsoft Dual Strike
    {0x045E, 0x0003}, // Microsoft SideWinder
    {0x045E, 0x0007}, // Microsoft SideWinder
    {0x045E, 0x000E}, // Microsoft SideWinder Freestyle Pro
    {0x045E, 0x0027}, // Microsoft SideWinder Plug and Play
    {0x120C, 0x8802}, // Nyko Air Flo Xbox
    {0x120C, 0x880A}, // Xbox Controller
    {0x120C, 0x8810}, // Xbox Controller
    {0x162E, 0xBEEF}, // Xbox 360 Controller (generic)
    {0x24C6, 0x5300}, // Xbox 360 Controller
    {0x24C6, 0xFAFD}, // Xbox 360 Controller
    {0x062A, 0x0020}, // Xbox Controller
    {0x05AC, 0x033D}, // GameSir G3
    {0x05AC, 0x055B}, // GameSir G3w
    {0x05AC, 0x022D}, // GameSir G4
    {0x05AC, 0x044D}, // GameSir G4 (alt)
    {0x05AC, 0x061A}, // GameSir T3 2.02
    {0x3537, 0x1004}, // GameSir T4 Kaleid
    {0x3537, 0x1094}, // GameSir Tegenaria Lite
    {0x2DC8, 0x3019}, // 8BitDo 64
    {0x2DC8, 0x5109}, // 8BitDo Dogbone
    {0x2DC8, 0x9000}, // 8BitDo FC30 Pro
    {0x2DC8, 0x5112}, // 8BitDo Lite 2
    {0x2DC8, 0x5111}, // 8BitDo Lite SE
    {0x2DC8, 0x286A}, // 8BitDo GameCube
    {0x2DC8, 0x6003}, // 8BitDo Pro 2
    {0x2DC8, 0x6006}, // 8BitDo Pro 2
    {0x2DC8, 0x6103}, // 8BitDo Pro 2
    {0x2DC8, 0x6009}, // 8BitDo Pro 3
    {0x2DC8, 0x3012}, // 8BitDo Ultimate
    {0x2DC8, 0x3011}, // 8BitDo Ultimate Wired
    {0x2DC8, 0x3013}, // 8BitDo Ultimate Wireless
    {0x2DC8, 0x3100}, // 8BitDo Adapter
    {0x2DC8, 0x3105}, // 8BitDo Adapter 2
    {0x2DC8, 0x3101}, // 8BitDo Receiver
    {0x2DC8, 0x3102}, // 8BitDo Receiver
    {0x2DC8, 0x3103}, // 8BitDo Receiver
    {0x2DC8, 0x3104}, // 8BitDo Receiver
    {0xEED1, 0x04B4}, // Flydigi Vader 4 Pro (DInput mode)
    {0x046D, 0xC209}, // Logitech WingMan
    {0x046D, 0xC20A}, // Logitech WingMan RumblePad
    {0x046D, 0xC20B}, // Logitech WingMan Action Pad
    {0x046D, 0xC21A}, // Logitech Precision
    {0x046D, 0xC21D}, // Logitech F310
    {0x046D, 0xC21E}, // Logitech F510
    {0x046D, 0xC21F}, // Logitech F710
    {0x046D, 0xC211}, // Logitech Cordless Wingman
    {0x046D, 0xCAD1}, // Logitech ChillStream
    {0x046D, 0xCAD2}, // Logitech Cordless Precision
};

static const HardwareID GAMESIR_G7_PRO_IDS[] =
{
    {0x3537, 0x1022}, // GameSir G7 Pro
};

#if defined(CONFIG_OGXM_DEBUG)
static const HardwareID FLYDIGI_APEX4_WUKONG_IDS[] =
{
    {0x04B4, 0x2412}, // Flydigi APEX 4 Wukong / V1 composite
};

static const HardwareID GAMESIR_CYCLONE2_IDS[] =
{
    {0x3537, 0x0575}, // GameSir Cyclone 2 HID
};
#endif

// PS3 controllers
static const HardwareID PS3_IDS[] =
{
    {0x054C, 0x0268}, // Sony Dualshock 3 (Batoh)
    {0x7331, 0x0001}, // Sony DualShock 3 (alt/clone VID)
    {0x1532, 0x0402}, // Razer Panthera PS3
    {0x1A34, 0x0836}, // Afterglow PS3
    {0x0E6F, 0x6302}, // Afterglow PS3
    {0x0E6F, 0x0111}, // Afterglow PS3
    {0x0E6F, 0x0114}, // Afterglow PS3
    {0x0E6F, 0x0214}, // Afterglow PS3
    {0x0E6F, 0x0119}, // Afterglow PS3
    {0x0E6F, 0x011A}, // Afterglow PS3
    {0x0010, 0x0082}, // Akishop Customs PS360
    {0x0E6F, 0x0132}, // Battlefield 4 PS3
    {0x146B, 0x0055}, // Bigben PS3
    {0x146B, 0x0301}, // Bigben PS3
    {0x25F0, 0xC121}, // Gioteck PS3
    {0x25F0, 0xC131}, // Gioteck PS3
    {0x0F0D, 0x0049}, // Hatsune Miku / Hori PS3
    {0x0F0D, 0x0085}, // Hori Fighting Commander 2016 PS3
    {0x0F0D, 0x005F}, // Hori Fighting Commander 4 PS3
    {0x0F0D, 0x0051}, // Hori Fighting Commander PS3
    {0x0F0D, 0x0088}, // Hori Fighting Stick mini 4 PS3
    {0x0F0D, 0x006E}, // Horipad 4 PS3
    {0x0E6F, 0x0124}, // Injustice Fightstick PS3
    {0x0079, 0x0002}, // King PS3
    {0x0738, 0x8838}, // Mad Catz Arcade Fightstick TE S+ PS3
    {0x0738, 0x3285}, // Mad Catz Arcade Fightstick TE S PS3
    {0x0738, 0x3250}, // Mad Catz Fightpad Pro PS3
    {0x0738, 0x3180}, // Mad Catz FightStick Alpha PS3
    {0x0738, 0x3384}, // Mad Catz Fightstick TE S PS3
    {0x0738, 0x3481}, // Mad Catz Fightstick TE2 PS3
    {0x0738, 0xA856}, // Mad Catz PS3
    {0x0738, 0x8818}, // Mad Catz SFIV Fightstick PS3
    {0x0738, 0x3480}, // Mad Catz TE2 PS3 Fightstick
    {0x0738, 0x8263}, // MLG PS3
    {0x20D6, 0x571D}, // Nyko Airflo PS3
    {0x20D6, 0x576D}, // OPP PS3
    {0x0E6F, 0x0109}, // PDP PS3 Versus Fighting
    {0x0662, 0x70D5}, // PowerA PS3 (SDL DB VID)
    {0x2606, 0x70D5}, // PowerA PS3 (alt VID)
    {0x20D6, 0x5795}, // Pro Elite PS3
    {0x20D6, 0x319F}, // Pro Ex mini PS3
    {0x20D6, 0x57C7}, // Pro Ex mini PS3
    {0x120A, 0x0001}, // PS3 Controller (generic)
    {0x120C, 0x0713}, // PS3 Controller (generic)
    {0x120C, 0xF11C}, // PS3 Controller (generic)
    {0x120C, 0x0EF9}, // PS3 Controller (generic)
    {0x2509, 0x1801}, // PS3 Controller (generic)
    {0x2509, 0x0005}, // PS3 Controller (generic)
    {0x1F4F, 0x0008}, // PS3 Controller (generic)
    {0x8888, 0x0308}, // PS3 Controller (generic)
    {0x8888, 0x0408}, // PS3 Controller (generic)
};

// PS4 controllers
static const HardwareID PS4_IDS[] =
{
    {0x054C, 0x05C4}, // Sony DS4
    {0x054C, 0x09CC}, // Sony DS4
    {0x054C, 0x0BA0}, // Sony DS4 wireless adapter
    {0x2563, 0x0357}, // MPOW Wired Gamepad (ShenZhen ShanWan)
    {0x0F0D, 0x005E}, // Hori Fighting Commander 4 PS4
    {0x0F0D, 0x00EE}, // Hori PS4 Mini (PS4-099U)
    {0x1F4F, 0x1002}, // ASW GG Xrd controller
    {0x9886, 0x0025}, // Astro C40 TR PS4
    {0x20D6, 0x792A}, // BDA PS4 Fightpad
    {0x120C, 0x0E20}, // Brook Mars PS4
    {0x120C, 0x0E21}, // Brook Mars PS4
    {0x11C0, 0x4001}, // GameStop PS4 Fun Controller
    {0x0F0D, 0x0087}, // Hori Fighting Stick mini 4 PS4
    {0x0F0D, 0x00A5}, // Hori Miku Project Diva X HD PS4
    {0x0F0D, 0x00A6}, // Hori Miku Project Diva X HD PS4
    {0x0F0D, 0x0123}, // Hori PS4 Controller Light
    {0x0F0D, 0x0066}, // Horipad 4 PS4
    {0x0738, 0x8250}, // Mad Catz Fightpad Pro PS4
    {0x0738, 0x8384}, // Mad Catz Fightstick TE S PS4
    {0x0738, 0x8481}, // Mad Catz Fightstick TE2 PS4
    {0x0738, 0x8180}, // Mad Catz SFV Arcade Fightstick Alpha PS4
    {0x0738, 0x8480}, // Mad Catz TE2 PS4 Fightstick
    {0x146B, 0x0611}, // Nacon Revolution 3 PS4
    {0x146B, 0x0D10}, // Nacon Revolution Infinity PS4
    {0x2C22, 0x2300}, // Qanba Obsidian Arcade Stick PS4
    {0x1532, 0x0401}, // Razer Panthera PS4
    {0x1532, 0x1100}, // Razer Raion PS4 Fightpad
    {0x2E95, 0x7725}, // Scuf PS4
    {0x120C, 0x1E1C}, // SnakeByte 4S PS4
    {0x120C, 0x0E16}, // Steel Play Metaltech PS4
    {0x0079, 0x181A}, // Venom PS4 Arcade Joystick
};

static const HardwareID PS5_IDS[] =
{
    {0x054C, 0x0CE6}, // Sony DualSense (PS5)
    {0x054C, 0x0DF2}, // Sony DualSense Edge (PS5)
    {0x054C, 0x0E5F}  // Sony PS5 Access Controller
};

static const HardwareID PSCLASSIC_IDS[] =
{
    {0x054C, 0x0CDA} // psclassic
};

static const HardwareID SWITCH_PRO_IDS[] =
{
    {0x057E, 0x2009}, // Nintendo Switch Pro Controller
    {0x057E, 0x0330}, // Wii U Pro
    {0x057E, 0x2006}, // Joy-Con (L)
    {0x057E, 0x2007}, // Joy-Con (R)
    {0x057E, 0x2067}, // Joy-Con 2 (L)
    {0x057E, 0x2066}, // Joy-Con 2 (R)
    {0x057E, 0x2073}, // NSO GameCube Controller
};

static const HardwareID SWITCH_PRO_2_IDS[] =
{
    {0x057E, 0x2069}, // Nintendo Switch 2 Pro Controller
};

static const HardwareID SWITCH_WIRED_IDS[] =
{
    {0x20D6, 0xA719}, // PowerA wired
    {0x20D6, 0xA713}, // PowerA Enhanced wired
    {0x20D6, 0xA712}, // PowerA Fusion Fight Pad
    {0x20D6, 0xA714}, // PowerA Spectra
    {0x62DD, 0xA715}, // PowerA Fusion Arcade Stick
    {0x62DD, 0xA716}, // PowerA Fusion Pro
    {0x0F0D, 0x0092}, // Hori Pokken Tournament Pro
    {0x0F0D, 0x00C1}, // Hori Pokken Horipad
    {0x0F0D, 0x00F6}, // Hori Horipad Nintendo Switch
    {0x0F0D, 0x0202}, // Hori Horipad O Nintendo Switch 2
    {0x0F0D, 0x00DC}, // Hori Horipad Switch
    {0x0E6F, 0x0188}, // Afterglow Deluxe Nintendo Switch
    {0x0E6F, 0x0184}, // Faceoff Deluxe Nintendo Switch
    {0x0E6F, 0x0181}, // Faceoff Deluxe Pro Nintendo Switch
    {0x0E6F, 0x0180}, // Faceoff Pro Nintendo Switch
    {0x0E6F, 0x0189}, // PDP Realmz Nintendo Switch
    {0x0E6F, 0x0187}, // Rock Candy Nintendo Switch
    {0x146B, 0x0D08}, // Nacon Revolution Unlimited Pro
    {0x146B, 0x0D01}, // Nacon Revolution Pro Controller
    {0x146B, 0x0D02}, // Nacon Revolution Pro Controller 2
    {0x146B, 0x0D13}, // Nacon Revolution Pro Controller 3
    {0x11EC, 0xA7E1}, // Nintendo Switch (generic)
    {0x044F, 0xD00E}, // Thrustmaster eSwap Pro Controller
    {0x1DD8, 0x000B}, // Buffalo BSGP1601
    {0x1DD8, 0x000F}, // iBuffalo BSGP1204
    {0x1DD8, 0x0010}, // iBuffalo BSGP1204P
};

static const HardwareID N64_IDS[] =
{
    {0x0079, 0x0006}, // Retrolink N64 USB gamepad
    {0x2E24, 0x200B}, // Hyperkin Admiral N64
    {0x0079, 0x954E}, // Hyperkin N64 Controller Adapter
    {0x0079, 0x1879}, // Mayflash N64 Adapter
    {0x2F24, 0x00F4}, // Mayflash N64 Adapter
    {0x057E, 0x2019}, // NSO N64 Controller
    {0x1234, 0x0004}, // RetroUSB N64 RetroPort
};

static const HardwareID LOGITECH_DUAL_ACTION_IDS[] =
{
    {0x046D, 0xC216}, // Logitech Dual Action G-UF13A
};

static const HardwareID GENIUS_MAXFIRE_IDS[] =
{
    {0x0583, 0xA009}, // Genius MaxFire G-12U Vibration
};

struct HostTypeMap
{
    const HardwareID* ids;
    size_t num_ids;
    HostDriverType type;
};

static const HostTypeMap HOST_TYPE_MAP[] = 
{
    { GAMESIR_G7_PRO_IDS, sizeof(GAMESIR_G7_PRO_IDS) / sizeof(HardwareID), HostDriverType::GAMESIR_G7_PRO },
#if defined(CONFIG_OGXM_DEBUG)
    /* Before DINPUT so dedicated probes claim known IDs first. */
    { FLYDIGI_APEX4_WUKONG_IDS, sizeof(FLYDIGI_APEX4_WUKONG_IDS) / sizeof(HardwareID), HostDriverType::FLYDIGI_APEX4_WUKONG },
    { GAMESIR_CYCLONE2_IDS, sizeof(GAMESIR_CYCLONE2_IDS) / sizeof(HardwareID), HostDriverType::GAMESIR_CYCLONE2 },
#endif
    { LOGITECH_DUAL_ACTION_IDS, sizeof(LOGITECH_DUAL_ACTION_IDS) / sizeof(HardwareID), HostDriverType::LOGITECH_DUAL_ACTION },
    { GENIUS_MAXFIRE_IDS, sizeof(GENIUS_MAXFIRE_IDS) / sizeof(HardwareID), HostDriverType::GENIUS_MAXFIRE },
    { DINPUT_IDS, sizeof(DINPUT_IDS) / sizeof(HardwareID), HostDriverType::DINPUT },
    { PS4_IDS, sizeof(PS4_IDS) / sizeof(HardwareID), HostDriverType::PS4 },
    { PS5_IDS, sizeof(PS5_IDS) / sizeof(HardwareID), HostDriverType::PS5 },
    { PS3_IDS, sizeof(PS3_IDS) / sizeof(HardwareID), HostDriverType::PS3 },
    { SWITCH_WIRED_IDS, sizeof(SWITCH_WIRED_IDS) / sizeof(HardwareID), HostDriverType::SWITCH },
    { SWITCH_PRO_2_IDS, sizeof(SWITCH_PRO_2_IDS) / sizeof(HardwareID), HostDriverType::SWITCH_PRO_2 },
    { SWITCH_PRO_IDS, sizeof(SWITCH_PRO_IDS) / sizeof(HardwareID), HostDriverType::SWITCH_PRO },
    { PSCLASSIC_IDS, sizeof(PSCLASSIC_IDS) / sizeof(HardwareID), HostDriverType::PSCLASSIC },
    { N64_IDS, sizeof(N64_IDS) / sizeof(HardwareID), HostDriverType::N64 },
};

#endif // _HW_ID_H_
