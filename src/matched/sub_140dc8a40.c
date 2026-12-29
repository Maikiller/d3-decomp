struct Opb { char d[0x20]; };
struct Pkt { unsigned char *packet; int bytes; };
struct Mode { int blockflag; };
struct CI { long blocksizes[2]; int modes; int pad[5]; Mode *mode_param[64]; };
extern "C" void sub_140f44250(Opb *, unsigned char *, int);
extern "C" long sub_140f44130(Opb *, int);
struct VI { char pad[0x20]; CI *ci; };
static __forceinline int ilog(unsigned v) {
    int ret = 0;
    if ((int)v > 1) do { ret++; v >>= 1; } while (v > 1);
    return ret;
}
extern "C" long sub_140dc8a40(VI *vi, Pkt *op) {
    CI *ci = vi->ci;
    Opb opb;
    sub_140f44250(&opb, op->packet, op->bytes);
    if (sub_140f44130(&opb, 1) != 0) return -135;
    int mode = sub_140f44130(&opb, ilog(ci->modes));
    if (mode == -1) return -136;
    return ci->blocksizes[ci->mode_param[mode]->blockflag];
}
