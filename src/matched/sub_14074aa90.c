#define I32(p,o) (*(int*)((char*)(p)+(o)))
#define U32(p,o) (*(unsigned*)((char*)(p)+(o)))
unsigned char sub_14074aa90(char *a)
{
    return (U32(a,0x10) & 0xf) == 0xf;
}
