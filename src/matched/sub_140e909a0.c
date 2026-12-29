extern "C" int sub_140e93150(void *);
extern "C" void sub_140e93490();
extern "C" void sub_140e93430();
extern "C" void sub_140e934c0();
struct O { void *a; void *b; char pad[0x58]; void *c; char pad2[0x1d]; char r; char pad3[2]; void *d; };
extern "C" int sub_140e909a0(char *o, char **out, void *x)
{
    int r = sub_140e93150(x);
    if (r == -1) return 0;
    *(char *)(o + 0x8d) = (char)r;
    *(void **)o = (void *)sub_140e93490;
    *(void **)(o + 0x8) = (void *)sub_140e93430;
    *(void **)(o + 0x68) = (void *)sub_140e934c0;
    *(void **)(o + 0x90) = out;
    *out = o;
    return 1;
}
