typedef unsigned char byte;
extern int sub_140124b00(byte);
byte sub_140123d20(byte value, byte field, byte shift) {
    return value & ((0xff << (shift + sub_140124b00(field))) ^ (0xff << shift));
}
