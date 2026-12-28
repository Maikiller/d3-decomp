typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
typedef long long i64;
typedef struct { char p[4]; int bs1; char q[0x1320]; int hs; } CI;
typedef struct { char p[0x20]; CI *ci; } VI;
typedef struct { char p[0x30]; i64 sample_count; } PS;
typedef struct { VI *vi; char p0[0x14]; int pcm_current; int pcm_returned; char p1[4]; int eofflag; char p2[0xc]; long centerW; char p3[4]; i64 granulepos; i64 sequence; char p4[0x20]; PS *backend; } V;
int sub_140d64b50(V *v) {
    VI *vi = v->vi;
    CI *ci;
    int hs;
    if (!v->backend) return -1;
    if (!vi) return -1;
    ci = vi->ci;
    if (!ci) return -1;
    hs = ci->hs;
    v->centerW = ci->bs1 >> (hs + 1);
    v->pcm_current = v->centerW >> hs;
    v->pcm_returned = -1;
    v->granulepos = -1;
    v->sequence = -1;
    v->eofflag = 0;
    v->backend->sample_count = -1;
    return 0;
}
