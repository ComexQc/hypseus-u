# Turns a .ttf into a C header (unsigned char array) at build time.
file(READ "${INPUT}" HEXDATA HEX)
string(REGEX REPLACE "([0-9a-f][0-9a-f])" "0x\\1," HEXDATA "${HEXDATA}")
file(WRITE "${OUTPUT}" "// generated from ${INPUT}\nstatic const unsigned char wiiu_font_data[] = {${HEXDATA}};\n")
