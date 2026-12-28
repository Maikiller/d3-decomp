typedef struct { void *value, *key; } Pair;
extern void *sub_1401f7cd0(void *, const Pair *);
extern void sub_1402adb90(void *, void *);

void sub_1402adc00(char *obj, void *key, void *value)
{
    Pair pair;
    pair.key = key;
    pair.value = value;
    sub_1402adb90(obj, sub_1401f7cd0(obj + 8, &pair));
}
