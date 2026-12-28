extern "C" void sub_140ed5660(void*, void**, void*);
__int64 sub_140ed4fa0(void* a, void* b){ struct { char* p; char pad[0x10]; } o; sub_140ed5660(a,(void**)&o,b); return o.p ? *(__int64*)(o.p+0x28) : 0; }
