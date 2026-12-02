// FLAGS: /O2 /Ob1 /G5
#define AL(x) (((x) + 0xf) & ~0xf)
int f_int(int n, int m) { int a = AL(n * 4); int b = AL(m * 4); return a + a + a + b + a + a; }
int f_uns(int n, int m) { unsigned a = AL(n * 4); unsigned b = AL(m * 4); return (int)(a + a + a + b + a + a); }
int f_mix(int n, int m) { unsigned a = AL(n * 4); int b = AL(m * 4); int t = b; t += a; t += a; t += a; t += a; return t; }
int f_cast(int n, int m) { int a = AL(n * 4); int b = AL(m * 4); return (int)((unsigned)a + (unsigned)a + (unsigned)a + b + (unsigned)a); }
unsigned f_uaccum(int n, int m) { unsigned a = AL((unsigned)n * 4); unsigned b = AL((unsigned)m * 4); return a + a + a + b + a + a; }
