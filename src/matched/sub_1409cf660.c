char * sub_1409da350(void);
char *sub_1409da6b0(void);
char *sub_1409e7170(void);
char *sub_1409da560(void);
extern char * *g_141809cc8;
void sub_1409cf660(char * p) {
    *(char * *)(p + 0x18) = sub_1409da350();
    *(char * *)(p + 0x20) = sub_1409da6b0();
    *(char * *)(p + 0x78) = sub_1409e7170();
    *g_141809cc8 = sub_1409da560();
}
