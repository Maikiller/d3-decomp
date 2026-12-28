void sub_1406acbe0(void *);
void cleanup(void *);

extern "C" void sub_1406acc40(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1406acbe0(p);
}
