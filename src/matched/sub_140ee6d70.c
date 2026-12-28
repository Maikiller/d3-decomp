extern void *sub_140961cd0(void);
extern void *sub_140961c70(void);
extern void *sub_14095aca0(void);
extern void *sub_140961d90(void);
extern void *sub_14094cd80(void);
void sub_140ee6d70(char *self) {
    *(void **)(self + 0x18) = sub_140961cd0();
    *(void **)(self + 0x38) = sub_140961c70();
    *(void **)(self + 0x40) = sub_14095aca0();
    *(void **)(self + 0x48) = sub_140961d90();
    *(void **)(self + 0x50) = sub_14094cd80();
}
