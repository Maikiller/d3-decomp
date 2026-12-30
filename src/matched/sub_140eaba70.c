struct Vec3 { float x, y, z; };
extern "C" void sub_140eab670(void *, Vec3 *);
extern "C" void sub_1401d1950(void *, Vec3 *, Vec3 *);
extern "C" void sub_140eaba70(void *self, char *out) {
    Vec3 v[8];
    sub_140eab670(self, v);
    sub_1401d1950(out, &v[0], &v[1]);
    sub_1401d1950(out + 0x1c, &v[1], &v[3]);
    sub_1401d1950(out + 0x38, &v[3], &v[2]);
    sub_1401d1950(out + 0x54, &v[2], &v[0]);
    sub_1401d1950(out + 0x70, &v[4], &v[5]);
    sub_1401d1950(out + 0x8c, &v[5], &v[7]);
    sub_1401d1950(out + 0xa8, &v[7], &v[6]);
    sub_1401d1950(out + 0xc4, &v[6], &v[4]);
    sub_1401d1950(out + 0xe0, &v[0], &v[4]);
    sub_1401d1950(out + 0xfc, &v[1], &v[5]);
    sub_1401d1950(out + 0x118, &v[2], &v[6]);
    sub_1401d1950(out + 0x134, &v[3], &v[7]);
}
