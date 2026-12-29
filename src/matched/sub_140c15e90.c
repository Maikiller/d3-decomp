struct Time { unsigned low, high; };
extern void (*g_1414126e0)(struct Time *);
__int64 sub_140c235c0(__int64);

__int64 sub_140c15e90(void) {
    struct Time t;
    union {
        struct Time parts;
        __int64 value;
    } u;
    g_1414126e0(&t);
    u.parts.high = t.high;
    u.parts.low = t.low;
    return sub_140c235c0(u.value);
}
