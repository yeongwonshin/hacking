#!/bin/bash
OPT="-fno-pic -no-pie -fcf-protection=none -U_FORTIFY_SOURCE \
    -fomit-frame-pointer -fno-builtin \
    -Wno-unused-result -Wno-stringop-overflow"
gcc fsb.c -o fsb.bin -fno-stack-protector -Wno-format-security -Og $OPT
