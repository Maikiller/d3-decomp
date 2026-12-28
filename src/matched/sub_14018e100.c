typedef struct { int key, data[3];
} Entry;
extern Entry table[];
void sub_1401a8970(int);
void sub_14018e100(void)
{
    for (Entry *p = table;
    p < table + 10;
    ++p) sub_1401a8970(p->key);
}
