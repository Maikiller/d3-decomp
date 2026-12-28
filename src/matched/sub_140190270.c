extern char *state;
extern void **device;
void *sub_14019f5f0(void);
float sub_14019f500(void *);
typedef void (*Method)(void *, float);
void sub_140190270(void)
{
    if (state[0x258] & 1) { float x = sub_14019f500(sub_14019f5f0());
    *(float *)(state + 0x44b8) = x;
    (*(Method **)device)[17](device, x);
    }
}
