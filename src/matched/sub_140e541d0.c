struct E { char pad[0x28]; int next; int a; int b; int c; char pad2[0x40-0x38]; };
struct S { E* arr; int n; int used; int free; void g(int i); };
void S::g(int i) {
 if (i >= 0 && n > i && used) { arr[i].next = free; arr[i].a = 0x69f6bc7; arr[i].b = 0x69f6bc7; arr[i].c = -1; used--; free = i; }
}
