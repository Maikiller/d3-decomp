void sub_14017db80(void *);
void cleanup(void *);

extern "C" void sub_1401f8390(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14017db80(p);
}
