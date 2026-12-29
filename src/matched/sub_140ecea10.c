extern char g_140fe6e3c[];
void *sub_1409006a0(void *, void *);
void *sub_1402f5130(void *, void *);

void *sub_140ecea10(void *p, char *value) {
    return sub_1409006a0(sub_1402f5130(sub_1409006a0(p, value), g_140fe6e3c), value + 0x20);
}
