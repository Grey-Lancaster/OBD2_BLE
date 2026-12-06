#!/usr/bin/env python3
"""Generate src/dtc_db.h (generic trouble code descriptions) from codes.json.

Source: https://github.com/fabiovila/OBDIICodes  (codes.json, MIT License,
Copyright (c) 2023 Fabio). Only SAE-defined powertrain codes are kept (P0xxx,
P2xxx, P3xxx); manufacturer-specific P1 codes differ per maker and are left out.

Usage: python3 tools/make_dtc_db.py codes.json src/dtc_db.h
"""
import json
import re
import sys


def main(src, dst):
    out = {}
    for x in json.load(open(src, encoding="utf-8")):
        code = x["Code"].strip()
        text = x["Description"].strip()
        if not re.fullmatch(r"P[0-3][0-9A-F]{3}", code):
            continue
        if not text or "reserved" in text.lower():
            continue
        # the source lost the spaces around single-letter sensor names: "SensorAMalfunction"
        text = re.sub(r"([a-z\)])([A-Z])([A-Z][a-z])", r"\1 \2 \3", text)
        text = re.sub(r"\s+", " ", text)
        out.setdefault(code, text)

    codes = sorted(out, key=lambda c: int(c[1:], 16))
    lines = [
        "// Generated from fabiovila/OBDIICodes codes.json (MIT License, Copyright (c) 2023 Fabio).",
        "// SAE-defined powertrain codes only (P0, P2, P3). Spacing glitches fixed, reserved entries dropped.",
        "// Regenerate with tools/make_dtc_db.py rather than editing by hand.",
        "#pragma once",
        "#include <stdint.h>",
        "static const uint16_t DTC_DB_COUNT = %d;" % len(codes),
        "// key = the code's last four characters as hex: P0420 -> 0x0420 (P codes only)",
        "static const uint16_t DTC_DB_KEYS[] = {",
    ]
    for i in range(0, len(codes), 12):
        lines.append("  " + ", ".join("0x%04X" % int(c[1:], 16) for c in codes[i:i + 12]) + ",")
    lines += ["};", "static const char *const DTC_DB_TEXT[] = {"]
    for c in codes:
        t = out[c].replace("\\", "\\\\").replace('"', '\\"')
        lines.append('  "%s",  // %s' % (t, c))
    lines.append("};")
    open(dst, "w", encoding="utf-8").write("\n".join(lines) + "\n")
    print("%d codes, %d bytes of text" % (len(codes), sum(len(out[c]) + 1 for c in codes)))


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])
