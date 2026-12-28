extern void *sub_140752340(void);
extern void *sub_14085f080(void);
extern void *sub_14085ef30(void);
extern void *sub_14085ee70(void);
extern void *sub_1408b1ca0(void);
extern void *sub_14085eea0(void);

void sub_140854ac0(void *p) {
    *(void * *)((char *)p + 0x68) = sub_140752340();
    *(void * *)((char *)p + 0x70) = sub_14085f080();
    *(void * *)((char *)p + 0x80) = sub_14085ef30();
    *(void * *)((char *)p + 0x88) = sub_14085ee70();
    *(void * *)((char *)p + 0x90) = sub_1408b1ca0();
    *(void * *)((char *)p + 0xc8) = sub_14085eea0();
}
