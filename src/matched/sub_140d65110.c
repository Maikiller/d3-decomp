struct Opb { char d[0x20]; };
struct Pkt { unsigned char *packet; int bytes; };
struct Mode { int blockflag; };
struct CI { long blocksizes[2]; int modes; int pad[5]; Mode *mode_param[64]; };
extern "C" void sub_140d60f10(Opb *, unsigned char *, int);
extern "C" long sub_140d60df0(Opb *, int);
struct VI { char pad[0x20]; CI *ci; };
static __forceinline int ilog(unsigned v) {
    int ret = 0;
    if ((int)v > 1) do { ret++; v >>= 1; } while (v > 1);
    return ret;
}
extern "C" long sub_140d65110(VI *vi, Pkt *op) {
    CI *ci = vi->ci;
    Opb opb;
    sub_140d60f10(&opb, op->packet, op->bytes);
    if (sub_140d60df0(&opb, 1) != 0) return -135;
    int mode = sub_140d60df0(&opb, ilog(ci->modes));
    if (mode == -1) return -136;
    return ci->blocksizes[ci->mode_param[mode]->blockflag];
}
