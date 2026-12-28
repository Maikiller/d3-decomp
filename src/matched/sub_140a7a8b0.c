struct V { virtual void a(); virtual void b(); virtual void c(void *); };
extern "C" void *sub_140a7a8b0(char *self, void *out)
{
    (*(V **)(self + 0x8))->c(out);
    return out;
}
