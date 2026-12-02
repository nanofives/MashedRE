// FLAGS: /O2 /Ob1 /G5
#define AL(x) (((x) + 0xf) & ~0xf)
typedef struct { int a, b, c; } S3;
int f_same(int n, int m) { S3 s; s.a = AL(n*4); s.b = AL(m*4); s.c = AL(m*8);
  return s.a + s.a + s.b + s.a + s.c + s.a + s.b + s.b; }
int f_vars2(int n, int m) { int a = AL(n*4), b = AL(m*4), c = AL(m*8);
  return a + a + b + a + c + a + b + b; }
