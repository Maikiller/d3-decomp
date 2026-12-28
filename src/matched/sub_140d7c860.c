typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
typedef struct { char p0[0x19c]; u16 ppem; char p1[0x1b]; char rotated; char stretched; char p2[0x36]; char scan_control; } E;
void sub_140d7c860(E *exc, long *args) {
    int A;
    long v = args[0]; A = (int)(v & 0xFF);
    if (A == 0xFF) { exc->scan_control = 1; return; }
    else if ((u8)v == 0) { exc->scan_control = 0; return; }
    if ((v & 0x100) != 0 && exc->ppem <= A) exc->scan_control = 1;
    if ((args[0] & 0x200) != 0 && exc->rotated) exc->scan_control = 1;
    if ((args[0] & 0x400) != 0 && exc->stretched) exc->scan_control = 1;
    if ((args[0] & 0x800) != 0 && exc->ppem > A) exc->scan_control = 0;
    if ((args[0] & 0x1000) != 0 && exc->rotated) exc->scan_control = 0;
    if ((args[0] & 0x2000) != 0 && exc->stretched) exc->scan_control = 0;
}
