#!/usr/bin/env python3
# CSS Scan read-only assets: the key map panel (key F), the mini menu
# (key 0) and the line 2 messages.
#
# Each row is a key, drawn in a framed cell (x 0-39, normal font, centred),
# and what it does (normal font from x = 44: 11 characters of 7 px, then the
# page arrows). The strides are fixed: a text that does not fit stops the
# build, instead of losing its NUL. Five rows per page (the page number is in
# the status bar).
#
#   ./gen_assets.py cssscan_assets.bin cssscan_assets.h
import os, sys
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
from app_assets import Assets

KEY_CHARS  = 5      # cell 40 px: 5 characters of 7 px
TEXT_CHARS = 11     # x 44-120: the page arrows use x 122-126

HELP = [
    ("UP/DN", "select"),
    ("MENU",  "write RX+TX"),
    ("*",     "write TX"),
    ("PTT",   "scan on/off"),
    ("0",     "menu"),
    ("3",     "skip freq"),
    ("9",     "lock freq"),
    ("1",     "speaker"),
    ("2",     "clear list"),
    ("F",     "keys / page"),
    ("EXIT",  "quit"),
]

# dcs.c: CTCSS_Options (0.1 Hz) and DCS_OptionsLow (bit 8 set from index 64).
# Read onto app_main's stack at launch: off the 4 KiB overlay.
CTCSS = [670, 693, 719, 744, 770, 797, 825, 854, 885, 915,
         948, 974, 1000, 1035, 1072, 1109, 1148, 1188, 1230, 1273,
         1318, 1365, 1413, 1462, 1514, 1567, 1598, 1622, 1655, 1679,
         1713, 1738, 1773, 1799, 1835, 1862, 1899, 1928, 1966, 1995,
         2035, 2065, 2107, 2181, 2257, 2291, 2336, 2418, 2503, 2541]
DCS_LO = [0x13, 0x15, 0x16, 0x19, 0x1A, 0x1E, 0x23, 0x27,
          0x29, 0x2B, 0x2C, 0x35, 0x39, 0x3A, 0x3B, 0x3C,
          0x4C, 0x4D, 0x4E, 0x52, 0x55, 0x59, 0x5A, 0x5C,
          0x63, 0x65, 0x6A, 0x6D, 0x6E, 0x72, 0x75, 0x7A,
          0x7C, 0x85, 0x8A, 0x93, 0x95, 0x96, 0xA3, 0xA4,
          0xA5, 0xA6, 0xA9, 0xAA, 0xAD, 0xB1, 0xB3, 0xB5,
          0xB6, 0xB9, 0xBC, 0xC6, 0xC9, 0xCD, 0xD5, 0xD9,
          0xDA, 0xE3, 0xE6, 0xE9, 0xEE, 0xF4, 0xF5, 0xF9,
          0x09, 0x0A, 0x0B, 0x13, 0x19, 0x1A, 0x25, 0x26,
          0x2A, 0x2C, 0x2D, 0x32, 0x34, 0x35, 0x36, 0x43,
          0x46, 0x4E, 0x53, 0x56, 0x5A, 0x66, 0x75, 0x86,
          0x8A, 0x94, 0x97, 0x99, 0x9A, 0xAC, 0xB2, 0xB4,
          0xC3, 0xCA, 0xD3, 0xD9, 0xDA, 0xDC, 0xE3, 0xEC]
assert len(CTCSS) == 50 and len(DCS_LO) == 104

# The mini menu (key 0): one row per item, in the order of the app's M_*
# enum; normal font, the value right-aligned (18 characters a row).
MENU = ["Scan", "Start", "End", "Step", "Clear locks"]   # skip / lock: keys 3 / 9
STEPS = ["5k", "6.25k", "10k", "12.5k", "25k"]   # the app's STEP_10HZ order

# Line 2 messages (normal font, 18 characters), in the app's MSG_* order.
MSGS = ["", "No tone to write", "VFO write failed", "Not in VFO band", "Locks full"]

a = Assets("CSSSCAN")
a.table("HELP_KEY", [k for k, _ in HELP], stride=KEY_CHARS + 1)
a.table("HELP_TXT", [t for _, t in HELP], stride=TEXT_CHARS + 1)
a.const("HELP_COUNT", len(HELP))
a.table("MENU_TXT", MENU, stride=12)
a.const("MENU_COUNT", len(MENU))
a.table("STEP_TXT", STEPS, stride=6)
a.const("STEP_COUNT", len(STEPS))
a.table("MSG_TXT", MSGS, stride=18)
a.u16("TAB_CTCSS", CTCSS)            # these two back to back: one read at launch
a.u8("TAB_DCS", DCS_LO)
if __name__ == "__main__":
    a.main()
