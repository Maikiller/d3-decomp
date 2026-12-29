extern unsigned sub_140af7c00(void *);
extern char sub_140af7810(void *, void *);
extern char sub_140b04c80(void *, unsigned, void *);

char sub_140941660(void *msg, void *in)
{
    for (;;) {
        unsigned tag;
        unsigned char *cur = (unsigned char *)(*(void * *)((char *)in + 0x8));
        if (cur < (unsigned char *)(*(void * *)((char *)in + 0x10)) && (signed char)*cur > 0) {
            tag = *cur++;
            (*(unsigned *)((char *)in + 0x20)) = tag;
            (*(void * *)((char *)in + 0x8)) = cur;
        } else {
            unsigned t;
            tag = t = sub_140af7c00(in);
            (*(unsigned *)((char *)in + 0x20)) = t;
            if (--t >= 0x7f) goto unknown;
        }
        switch ((int)(tag >> 3)) {
        case 1:
        if (tag == 0xd) {
            if (!sub_140af7810(in, (char *)msg + 0x18)) return 0;
            (*(unsigned *)((char *)msg + 0x10)) |= 1;
            if ((*(void * *)((char *)in + 0x8)) == (*(void * *)((char *)in + 0x10)) && ((*(int *)((char *)in + 0x2c)) || (*(int *)((char *)in + 0x18)) == (*(int *)((char *)in + 0x28)))) {
                (*(int *)((char *)in + 0x20)) = 0;
                (*(char *)((char *)in + 0x24)) = 1;
                return 1;
            }
            continue;
        }
        goto unknown;
        default:
unknown:
        if (!tag || (tag & 7) == 4) return 1;
        if (!sub_140b04c80(in, tag, (char *)msg + 8)) return 0;
        }
    }
}
