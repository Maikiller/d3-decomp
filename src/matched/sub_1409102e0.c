void sub_14090fb50(void *);
void cleanup(void *);

extern "C" void sub_1409102e0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14090fb50(p);
}
