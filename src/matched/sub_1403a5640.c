#define I(p,n) (*(int *)((char *)(p) + (n)))
extern void sub_1403a2460(char *,char *);
typedef struct { float v[4]; } Vec;
void sub_1403a5640(char * p) {
    sub_1403a2460(p+0x1b8,p+0x34);
    I(p,0x1c) = I(p,0x20);
    *(Vec *)(p+0x438) = *(Vec *)(p+0x428);
    *(Vec *)(p+0x448) = *(Vec *)(p+0x428);
}
