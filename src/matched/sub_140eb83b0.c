long sub_140eb83b0(int x)
{
    return x <= 0 ? (long)x : (long)((x & 0xFFFF) | 0x80070000);
}
