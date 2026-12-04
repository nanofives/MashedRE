0 sub esp, 0x598
6 mov ecx, dword ptr [esp + 0x5a0]
d mov eax, ecx
f fld dword ptr [ecx + 0xc]
12 fsub dword ptr [ecx]
14 mov edx, dword ptr [eax]
16 mov dword ptr [esp + 0x258], edx
1d mov edx, dword ptr [eax + 4]
20 fstp dword ptr [esp + 0x264]
27 fld dword ptr [ecx + 0x10]
2a fsub dword ptr [ecx + 4]
2d mov eax, dword ptr [eax + 8]
30 mov dword ptr [esp + 0x25c], edx
37 mov dword ptr [esp + 0x260], eax
3e fstp dword ptr [esp + 0x268]
45 fld dword ptr [ecx + 0x14]
48 fsub dword ptr [ecx + 8]
4b fstp dword ptr [esp + 0x26c]
52 fld dword ptr [esp + 0x264]
59 fcomp dword ptr [0]
5f fnstsw ax
61 test ah, 0x44
64 jnp 0x7c
66 fld dword ptr [0]
6c fdiv dword ptr [esp + 0x264]
73 fstp dword ptr [esp + 0x270]
7a jmp 0x87
7c mov dword ptr [esp + 0x270], 0
87 fld dword ptr [esp + 0x268]
8e fcomp dword ptr [0]
94 fnstsw ax
96 test ah, 0x44
99 jnp 0xb1
9b fld dword ptr [0]
a1 fdiv dword ptr [esp + 0x268]
a8 fstp dword ptr [esp + 0x274]
af jmp 0xbc
b1 mov dword ptr [esp + 0x274], 0
bc fld dword ptr [esp + 0x26c]
c3 fcomp dword ptr [0]
c9 fnstsw ax
cb test ah, 0x44
ce jnp 0xe6
d0 fld dword ptr [0]
d6 fdiv dword ptr [esp + 0x26c]
dd fstp dword ptr [esp + 0x278]
e4 jmp 0xf1
e6 mov dword ptr [esp + 0x278], 0
f1 fld dword ptr [ecx]
f3 fcomp dword ptr [0]
f9 fld dword ptr [ecx]
fb fnstsw ax
fd and eax, 0x100
102 je 0x106
104 fchs 
106 fld dword ptr [ecx + 0xc]
109 fcomp dword ptr [0]
10f fld dword ptr [ecx + 0xc]
112 fnstsw ax
114 and eax, 0x100
119 je 0x11d
11b fchs 
11d fxch st(1)
11f fcompp 
121 fnstsw ax
123 and eax, 0x100
128 jne 0x136
12a fld dword ptr [ecx]
12c fcomp dword ptr [0]
132 fld dword ptr [ecx]
134 jmp 0x142
136 fld dword ptr [ecx + 0xc]
139 fcomp dword ptr [0]
13f fld dword ptr [ecx + 0xc]
142 fnstsw ax
144 and eax, 0x100
149 je 0x14d
14b fchs 
14d fld dword ptr [ecx + 4]
150 fcomp dword ptr [0]
156 fld dword ptr [ecx + 4]
159 fnstsw ax
15b and eax, 0x100
160 je 0x164
162 fchs 
164 fld dword ptr [ecx + 0x10]
167 fcomp dword ptr [0]
16d fld dword ptr [ecx + 0x10]
170 fnstsw ax
172 and eax, 0x100
177 je 0x17b
179 fchs 
17b fxch st(1)
17d fcompp 
17f fnstsw ax
181 and eax, 0x100
186 jne 0x196
188 fld dword ptr [ecx + 4]
18b fcomp dword ptr [0]
191 fld dword ptr [ecx + 4]
194 jmp 0x1a2
196 fld dword ptr [ecx + 0x10]
199 fcomp dword ptr [0]
19f fld dword ptr [ecx + 0x10]
1a2 fnstsw ax
1a4 and eax, 0x100
1a9 je 0x1ad
1ab fchs 
1ad fld dword ptr [ecx + 8]
1b0 fcomp dword ptr [0]
1b6 fld dword ptr [ecx + 8]
1b9 fnstsw ax
1bb and eax, 0x100
1c0 je 0x1c4
1c2 fchs 
1c4 fld dword ptr [ecx + 0x14]
1c7 fcomp dword ptr [0]
1cd fld dword ptr [ecx + 0x14]
1d0 fnstsw ax
1d2 and eax, 0x100
1d7 je 0x1db
1d9 fchs 
1db fxch st(1)
1dd fcompp 
1df fnstsw ax
1e1 and eax, 0x100
1e6 jne 0x1f6
1e8 fld dword ptr [ecx + 8]
1eb fcomp dword ptr [0]
1f1 fld dword ptr [ecx + 8]
1f4 jmp 0x202
1f6 fld dword ptr [ecx + 0x14]
1f9 fcomp dword ptr [0]
1ff fld dword ptr [ecx + 0x14]
202 fnstsw ax
204 and eax, 0x100
209 je 0x20d
20b fchs 
20d fxch st(2)
20f fmul dword ptr [0]
215 mov ecx, dword ptr [esp + 0x59c]
21c push ebx
21d push ebp
21e push esi
21f mov edx, dword ptr [ecx + 0x1c]
222 push edi
223 fstp dword ptr [esp + 0x28c]
22a mov dword ptr [esp + 0x298], edx
231 mov dword ptr [esp + 0x29c], 0
23c fmul dword ptr [0]
242 mov dword ptr [esp + 0x2a0], 0x3f800000
24d lea ebx, [esp + 0x2a4]
254 fstp dword ptr [esp + 0x290]
25b fmul dword ptr [0]
261 fstp dword ptr [esp + 0x294]
268 sub ebx, 0xc
26b mov dword ptr [esp + 0x5a4], ebx
272 mov ecx, dword ptr [ebx]
274 cmp dword ptr [ecx], 0
277 jl 0x45f
27d mov eax, dword ptr [ecx]
27f fld dword ptr [esp + eax + 0x274]
286 fld dword ptr [esp + eax + 0x268]
28d fld dword ptr [esp + eax + 0x28c]
294 fld st(2)
296 fmul dword ptr [ebx + 8]
299 fadd st(2)
29b fstp dword ptr [esp + 0x18]
29f fld st(2)
2a1 fmul dword ptr [ebx + 4]
2a4 fadd st(2)
2a6 fstp dword ptr [esp + 0x10]
2aa fld dword ptr [ecx + 0x14]
2ad fsub st(1)
2af fstp dword ptr [esp + 0x1c]
2b3 fld dword ptr [ecx + 0x10]
2b6 fadd st(1)
2b8 fstp dword ptr [esp + 0x14]
2bc fstp st(0)
2be fstp st(0)
2c0 fcomp dword ptr [0]
2c6 fnstsw ax
2c8 and eax, 0x4100
2cd jne 0x38a
2d3 fld dword ptr [esp + 0x1c]
2d7 fcomp dword ptr [esp + 0x18]
2db fnstsw ax
2dd and eax, 0x4100
2e2 jne 0x2ee
2e4 mov eax, dword ptr [ecx + 8]
2e7 mov dword ptr [ebx], eax
2e9 jmp 0x44d
2ee fld dword ptr [esp + 0x14]
2f2 fcomp dword ptr [esp + 0x10]
2f6 fnstsw ax
2f8 test ah, 5
2fb jp 0x307
2fd mov ecx, dword ptr [ecx + 0xc]
300 mov dword ptr [ebx], ecx
302 jmp 0x44d
307 add ebx, 0xc
30a mov dword ptr [esp + 0x5a4], ebx
311 mov edx, dword ptr [ecx]
313 mov eax, dword ptr [ecx + 8]
316 fld dword ptr [esp + edx + 0x280]
31d fld dword ptr [esp + 0x14]
321 mov dword ptr [ebx], eax
323 mov eax, dword ptr [esp + 0x5a4]
32a fcomp dword ptr [esp + 0x18]
32e mov edx, dword ptr [eax - 8]
331 mov dword ptr [eax + 4], edx
334 mov eax, dword ptr [esp + 0x5a4]
33b mov edx, dword ptr [eax - 4]
33e mov dword ptr [eax + 8], edx
341 fnstsw ax
343 test ah, 5
346 jp 0x35f
348 fld dword ptr [esp + 0x14]
34c fsub dword ptr [esp + 0x18]
350 mov eax, dword ptr [esp + 0x5a4]
357 fmul st(1)
359 fadd dword ptr [eax + 8]
35c fstp dword ptr [eax + 8]
35f fld dword ptr [esp + 0x1c]
363 mov eax, dword ptr [ecx + 0xc]
366 mov ecx, dword ptr [esp + 0x5a4]
36d fcomp dword ptr [esp + 0x10]
371 mov dword ptr [ecx - 0xc], eax
374 fnstsw ax
376 and eax, 0x4100
37b jne 0x44b
381 fld dword ptr [esp + 0x1c]
385 jmp 0x438
38a fld dword ptr [esp + 0x14]
38e fcomp dword ptr [esp + 0x18]
392 fnstsw ax
394 test ah, 5
397 jp 0x3a3
399 mov edx, dword ptr [ecx + 0xc]
39c mov dword ptr [ebx], edx
39e jmp 0x44d
3a3 fld dword ptr [esp + 0x1c]
3a7 fcomp dword ptr [esp + 0x10]
3ab fnstsw ax
3ad and eax, 0x4100
3b2 jne 0x3be
3b4 mov eax, dword ptr [ecx + 8]
3b7 mov dword ptr [ebx], eax
3b9 jmp 0x44d
3be add ebx, 0xc
3c1 mov dword ptr [esp + 0x5a4], ebx
3c8 mov edx, dword ptr [ecx]
3ca mov eax, dword ptr [ecx + 0xc]
3cd fld dword ptr [esp + edx + 0x280]
3d4 fld dword ptr [esp + 0x1c]
3d8 mov dword ptr [ebx], eax
3da mov eax, dword ptr [esp + 0x5a4]
3e1 fcomp dword ptr [esp + 0x18]
3e5 mov edx, dword ptr [eax - 8]
3e8 mov dword ptr [eax + 4], edx
3eb mov eax, dword ptr [esp + 0x5a4]
3f2 mov edx, dword ptr [eax - 4]
3f5 mov dword ptr [eax + 8], edx
3f8 fnstsw ax
3fa and eax, 0x4100
3ff jne 0x418
401 fld dword ptr [esp + 0x1c]
405 fsub dword ptr [esp + 0x18]
409 mov eax, dword ptr [esp + 0x5a4]
410 fmul st(1)
412 fadd dword ptr [eax + 8]
415 fstp dword ptr [eax + 8]
418 fld dword ptr [esp + 0x14]
41c mov eax, dword ptr [ecx + 8]
41f mov ecx, dword ptr [esp + 0x5a4]
426 fcomp dword ptr [esp + 0x10]
42a mov dword ptr [ecx - 0xc], eax
42d fnstsw ax
42f test ah, 5
432 jp 0x44b
434 fld dword ptr [esp + 0x14]
438 fsub dword ptr [esp + 0x10]
43c mov eax, dword ptr [esp + 0x5a4]
443 fmul st(1)
445 fadd dword ptr [eax - 8]
448 fstp dword ptr [eax - 8]
44b fstp st(0)
44d mov ebx, dword ptr [esp + 0x5a4]
454 mov ecx, dword ptr [ebx]
456 cmp dword ptr [ecx], 0
459 jge 0x27d
45f mov ecx, dword ptr [ebx]
461 mov edx, dword ptr [0]
467 mov dword ptr [esp + 0x80], ecx
46e mov eax, dword ptr [ecx + edx]
471 test eax, eax
473 mov dword ptr [esp + 0x90], eax
47a je 0xb77
480 mov edx, dword ptr [ecx + 4]
483 mov ecx, dword ptr [ecx + 8]
486 mov dword ptr [esp + 0x9c], eax
48d mov word ptr [esp + 0xd2], 0
497 mov byte ptr [esp + 0xd1], 0xff
49f cmp word ptr [eax + 0x1e], 0
4a4 mov dword ptr [esp + 0x94], edx
4ab mov dword ptr [esp + 0x54], ecx
4af jne 0x4bb
4b1 mov dl, byte ptr [eax + 0x1c]
4b4 mov byte ptr [esp + 0xd1], dl
4bb mov eax, dword ptr [esp + 0x268]
4c2 mov ecx, dword ptr [esp + 0x26c]
4c9 mov edx, dword ptr [esp + 0x270]
4d0 mov dword ptr [esp + 0xa0], eax
4d7 mov eax, dword ptr [esp + 0x274]
4de mov dword ptr [esp + 0xa4], ecx
4e5 mov ecx, dword ptr [esp + 0x278]
4ec mov dword ptr [esp + 0xa8], edx
4f3 mov edx, dword ptr [esp + 0x27c]
4fa mov dword ptr [esp + 0xac], eax
501 mov eax, dword ptr [esp + 0x280]
508 mov dword ptr [esp + 0xb0], ecx
50f mov ecx, dword ptr [esp + 0x284]
516 mov dword ptr [esp + 0xb4], edx
51d mov edx, dword ptr [esp + 0x288]
524 mov dword ptr [esp + 0xb8], eax
52b mov eax, dword ptr [esp + 0x28c]
532 mov dword ptr [esp + 0xbc], ecx
539 mov ecx, dword ptr [esp + 0x290]
540 mov dword ptr [esp + 0xc0], edx
547 mov edx, dword ptr [esp + 0x294]
54e mov dword ptr [esp + 0xc4], eax
555 lea eax, [esp + 0xd0]
55c mov dword ptr [esp + 0xc8], ecx
563 mov dword ptr [esp + 0xcc], edx
56a mov dword ptr [esp + 0xd8], eax
571 mov ecx, dword ptr [ebx + 4]
574 lea ebp, [esp + 0xe4]
57b mov dword ptr [esp + 0xdc], ecx
582 mov edx, dword ptr [ebx + 8]
585 mov dword ptr [esp + 0xe0], edx
58c sub ebp, 0xc
58f mov dword ptr [esp + 0x264], ebp
596 mov eax, dword ptr [ebp]
599 cmp byte ptr [eax + 1], 0xff
59d jne 0x79a
5a3 xor ecx, ecx
5a5 mov cx, word ptr [eax + 2]
5a9 mov eax, dword ptr [esp + 0x9c]
5b0 shl ecx, 4
5b3 add ecx, dword ptr [eax + 0x20]
5b6 mov dl, byte ptr [ecx]
5b8 and edx, 0xc
5bb fld dword ptr [esp + edx + 0xac]
5c2 fld dword ptr [esp + edx + 0xa0]
5c9 fld dword ptr [esp + edx + 0xc4]
5d0 fld st(2)
5d2 fmul dword ptr [ebp + 8]
5d5 fadd st(2)
5d7 fstp dword ptr [esp + 0x14]
5db fld st(2)
5dd fmul dword ptr [ebp + 4]
5e0 fadd st(2)
5e2 fstp dword ptr [esp + 0x1c]
5e6 fld dword ptr [ecx + 0xc]
5e9 fsub st(1)
5eb fstp dword ptr [esp + 0x10]
5ef fld dword ptr [ecx + 4]
5f2 fadd st(1)
5f4 fstp dword ptr [esp + 0x18]
5f8 fstp st(0)
5fa fstp st(0)
5fc fcomp dword ptr [0]
602 fnstsw ax
604 and eax, 0x4100
609 jne 0x6c1
60f fld dword ptr [esp + 0x10]
613 fcomp dword ptr [esp + 0x14]
617 fnstsw ax
619 and eax, 0x4100
61e jne 0x628
620 mov dword ptr [ebp], ecx
623 jmp 0x77f
628 fld dword ptr [esp + 0x18]
62c fcomp dword ptr [esp + 0x1c]
630 fnstsw ax
632 test ah, 5
635 jp 0x642
637 add ecx, 8
63a mov dword ptr [ebp], ecx
63d jmp 0x77f
642 add ebp, 0xc
645 mov dword ptr [esp + 0x264], ebp
64c fld dword ptr [esp + edx + 0xb8]
653 fld dword ptr [esp + 0x18]
657 mov dword ptr [ebp], ecx
65a mov eax, dword ptr [esp + 0x264]
661 fcomp dword ptr [esp + 0x14]
665 mov edx, dword ptr [eax - 8]
668 mov dword ptr [eax + 4], edx
66b mov eax, dword ptr [esp + 0x264]
672 mov edx, dword ptr [eax - 4]
675 mov dword ptr [eax + 8], edx
678 fnstsw ax
67a test ah, 5
67d jp 0x696
67f fld dword ptr [esp + 0x18]
683 fsub dword ptr [esp + 0x14]
687 mov eax, dword ptr [esp + 0x264]
68e fmul st(1)
690 fadd dword ptr [eax + 8]
693 fstp dword ptr [eax + 8]
696 fld dword ptr [esp + 0x10]
69a fcomp dword ptr [esp + 0x1c]
69e mov eax, dword ptr [esp + 0x264]
6a5 add ecx, 8
6a8 mov dword ptr [eax - 0xc], ecx
6ab fnstsw ax
6ad and eax, 0x4100
6b2 jne 0x77d
6b8 fld dword ptr [esp + 0x10]
6bc jmp 0x76a
6c1 fld dword ptr [esp + 0x18]
6c5 fcomp dword ptr [esp + 0x14]
6c9 fnstsw ax
6cb test ah, 5
6ce jp 0x6db
6d0 add ecx, 8
6d3 mov dword ptr [ebp], ecx
6d6 jmp 0x77f
6db fld dword ptr [esp + 0x10]
6df fcomp dword ptr [esp + 0x1c]
6e3 fnstsw ax
6e5 and eax, 0x4100
6ea jne 0x6f4
6ec mov dword ptr [ebp], ecx
6ef jmp 0x77f
6f4 add ebp, 0xc
6f7 mov dword ptr [esp + 0x264], ebp
6fe fld dword ptr [esp + edx + 0xb8]
705 lea edx, [ecx + 8]
708 fld dword ptr [esp + 0x10]
70c mov dword ptr [ebp], edx
70f mov eax, dword ptr [esp + 0x264]
716 fcomp dword ptr [esp + 0x14]
71a mov edx, dword ptr [eax - 8]
71d mov dword ptr [eax + 4], edx
720 mov eax, dword ptr [esp + 0x264]
727 mov edx, dword ptr [eax - 4]
72a mov dword ptr [eax + 8], edx
72d fnstsw ax
72f and eax, 0x4100
734 jne 0x74d
736 fld dword ptr [esp + 0x10]
73a fsub dword ptr [esp + 0x14]
73e mov eax, dword ptr [esp + 0x264]
745 fmul st(1)
747 fadd dword ptr [eax + 8]
74a fstp dword ptr [eax + 8]
74d fld dword ptr [esp + 0x18]
751 fcomp dword ptr [esp + 0x1c]
755 mov eax, dword ptr [esp + 0x264]
75c mov dword ptr [eax - 0xc], ecx
75f fnstsw ax
761 test ah, 5
764 jp 0x77d
766 fld dword ptr [esp + 0x18]
76a fsub dword ptr [esp + 0x1c]
76e mov eax, dword ptr [esp + 0x264]
775 fmul st(1)
777 fadd dword ptr [eax - 8]
77a fstp dword ptr [eax - 8]
77d fstp st(0)
77f mov ebp, dword ptr [esp + 0x264]
786 mov eax, dword ptr [ebp]
789 cmp byte ptr [eax + 1], 0xff
78d je 0x5a3
793 mov ebx, dword ptr [esp + 0x5a4]
79a mov ecx, dword ptr [ebp]
79d mov ax, word ptr [ecx + 2]
7a1 movzx cx, byte ptr [ecx + 1]
7a6 mov dword ptr [esp + 0x44], eax
7aa and eax, 0xffff
7af and ecx, 0xffff
7b5 add ecx, eax
7b7 cmp eax, ecx
7b9 mov dword ptr [esp + 0x98], ecx
7c0 jge 0xb68
7c6 mov ecx, dword ptr [esp + 0x90]
7cd mov ecx, dword ptr [ecx + 0x24]
7d0 test ecx, ecx
7d2 je 0x7dc
7d4 xor edi, edi
7d6 mov di, word ptr [ecx + eax*2]
7da jmp 0x7de
7dc mov edi, eax
7de mov esi, dword ptr [esp + 0x94]
7e5 mov edx, dword ptr [esp + 0x54]
7e9 xor eax, eax
7eb mov ax, word ptr [esi + edi*8]
7ef lea eax, [eax + eax*2]
7f2 lea ecx, [edx + eax*4]
7f5 xor eax, eax
7f7 mov ax, word ptr [esi + edi*8 + 2]
7fc lea eax, [eax + eax*2]
7ff fld dword ptr [edx + eax*4]
802 fsub dword ptr [ecx]
804 lea edx, [edx + eax*4]
807 xor eax, eax
809 mov ax, word ptr [esi + edi*8 + 4]
80e mov esi, dword ptr [esp + 0x54]
812 fstp dword ptr [esp + 0x38]
816 fld dword ptr [edx + 4]
819 fsub dword ptr [ecx + 4]
81c lea eax, [eax + eax*2]
81f lea esi, [esi + eax*4]
822 fstp dword ptr [esp + 0x3c]
826 fld dword ptr [edx + 8]
829 fsub dword ptr [ecx + 8]
82c fstp dword ptr [esp + 0x40]
830 fld dword ptr [esi]
832 fsub dword ptr [ecx]
834 fstp dword ptr [esp + 0x20]
838 fld dword ptr [esi + 4]
83b fsub dword ptr [ecx + 4]
83e fstp dword ptr [esp + 0x24]
842 fld dword ptr [esi + 8]
845 fsub dword ptr [ecx + 8]
848 fst dword ptr [esp + 0x28]
84c fmul dword ptr [esp + 0x278]
853 fld dword ptr [esp + 0x24]
857 fmul dword ptr [esp + 0x27c]
85e fsubp st(1)
860 fld dword ptr [esp + 0x20]
864 fmul dword ptr [esp + 0x27c]
86b fld dword ptr [esp + 0x28]
86f fmul dword ptr [esp + 0x274]
876 fsubp st(1)
878 fld dword ptr [esp + 0x24]
87c fmul dword ptr [esp + 0x274]
883 fld dword ptr [esp + 0x20]
887 fmul dword ptr [esp + 0x278]
88e fsubp st(1)
890 fld st(1)
892 fmul dword ptr [esp + 0x3c]
896 fld st(3)
898 fmul dword ptr [esp + 0x38]
89c faddp st(1)
89e fld st(1)
8a0 fmul dword ptr [esp + 0x40]
8a4 faddp st(1)
8a6 fst dword ptr [esp + 0x18]
8aa fcomp dword ptr [0]
8b0 fnstsw ax
8b2 and eax, 0x4100
8b7 jne 0xb45
8bd fld dword ptr [esp + 0x18]
8c1 fmul dword ptr [0]
8c7 fstp dword ptr [esp + 0x14]
8cb fld dword ptr [esp + 0x18]
8cf fsub dword ptr [esp + 0x14]
8d3 fstp dword ptr [esp + 0x1c]
8d7 fld dword ptr [esp + 0x268]
8de fsub dword ptr [ecx]
8e0 fstp dword ptr [esp + 0x2c]
8e4 fld dword ptr [esp + 0x26c]
8eb fsub dword ptr [ecx + 4]
8ee fstp dword ptr [esp + 0x30]
8f2 fld dword ptr [esp + 0x270]
8f9 fsub dword ptr [ecx + 8]
8fc fstp dword ptr [esp + 0x34]
900 fld dword ptr [esp + 0x30]
904 fmul st(2)
906 fld dword ptr [esp + 0x2c]
90a fmul st(4)
90c faddp st(1)
90e fld dword ptr [esp + 0x34]
912 fmul st(2)
914 faddp st(1)
916 fstp dword ptr [esp + 0x10]
91a fstp st(0)
91c fstp st(0)
91e fstp st(0)
920 fld dword ptr [esp + 0x10]
924 fcomp dword ptr [esp + 0x14]
928 fnstsw ax
92a and eax, 0x100
92f jne 0xb4b
935 fld dword ptr [esp + 0x10]
939 fcomp dword ptr [esp + 0x1c]
93d fnstsw ax
93f test ah, 0x41
942 jp 0xb4b
948 fld dword ptr [esp + 0x30]
94c fmul dword ptr [esp + 0x40]
950 fld dword ptr [esp + 0x34]
954 fmul dword ptr [esp + 0x3c]
958 fsubp st(1)
95a fstp dword ptr [esp + 0x48]
95e fld dword ptr [esp + 0x34]
962 fmul dword ptr [esp + 0x38]
966 fld dword ptr [esp + 0x2c]
96a fmul dword ptr [esp + 0x40]
96e fsubp st(1)
970 fstp dword ptr [esp + 0x4c]
974 fld dword ptr [esp + 0x2c]
978 fmul dword ptr [esp + 0x3c]
97c fld dword ptr [esp + 0x30]
980 fmul dword ptr [esp + 0x38]
984 fsubp st(1)
986 fstp dword ptr [esp + 0x50]
98a fld dword ptr [esp + 0x4c]
98e fmul dword ptr [esp + 0x278]
995 fld dword ptr [esp + 0x48]
999 fmul dword ptr [esp + 0x274]
9a0 faddp st(1)
9a2 fld dword ptr [esp + 0x50]
9a6 fmul dword ptr [esp + 0x27c]
9ad faddp st(1)
9af fcom dword ptr [esp + 0x14]
9b3 fnstsw ax
9b5 and eax, 0x100
9ba jne 0xb49
9c0 fld dword ptr [esp + 0x10]
9c4 fadd st(1)
9c6 fcomp dword ptr [esp + 0x1c]
9ca fnstsw ax
9cc test ah, 0x41
9cf fstp st(0)
9d1 jp 0xb4b
9d7 fld dword ptr [esp + 0x4c]
9db fmul dword ptr [esp + 0x24]
9df fld dword ptr [esp + 0x48]
9e3 fmul dword ptr [esp + 0x20]
9e7 faddp st(1)
9e9 fld dword ptr [esp + 0x50]
9ed fmul dword ptr [esp + 0x28]
9f1 faddp st(1)
9f3 fst dword ptr [esp + 0x10]
9f7 fcomp dword ptr [esp + 0x14]
9fb fnstsw ax
9fd and eax, 0x100
a02 jne 0xb4b
a08 fld dword ptr [esp + 0x10]
a0c fcomp dword ptr [esp + 0x1c]
a10 fnstsw ax
a12 test ah, 0x41
a15 jp 0xb4b
a1b fld dword ptr [esp + 0x10]
a1f fdiv dword ptr [esp + 0x18]
a23 mov eax, ecx
a25 mov ebx, dword ptr [eax]
a27 mov dword ptr [esp + 0x64], ebx
a2b mov ebx, dword ptr [eax + 4]
a2e mov dword ptr [esp + 0x68], ebx
a32 mov eax, dword ptr [eax + 8]
a35 mov dword ptr [esp + 0x70], edi
a39 mov dword ptr [esp + 0x6c], eax
a3d mov dword ptr [esp + 0x74], ecx
a41 mov dword ptr [esp + 0x78], edx
a45 mov dword ptr [esp + 0x7c], esi
a49 fstp dword ptr [esp + 0x10]
a4d fld dword ptr [edx]
a4f fsub dword ptr [ecx]
a51 fld dword ptr [edx + 4]
a54 fsub dword ptr [ecx + 4]
a57 fld dword ptr [edx + 8]
a5a fsub dword ptr [ecx + 8]
a5d fld dword ptr [esi]
a5f fsub dword ptr [ecx]
a61 fstp dword ptr [esp + 0x84]
a68 fld dword ptr [esi + 4]
a6b fsub dword ptr [ecx + 4]
a6e fstp dword ptr [esp + 0x88]
a75 fld dword ptr [esi + 8]
a78 fsub dword ptr [ecx + 8]
a7b fld st(0)
a7d fmul st(3)
a7f fld dword ptr [esp + 0x88]
a86 fmul st(3)
a88 fsubp st(1)
a8a fstp dword ptr [esp + 0x58]
a8e fld dword ptr [esp + 0x84]
a95 fmul st(2)
a97 fxch st(1)
a99 fmul st(4)
a9b fsubp st(1)
a9d fstp dword ptr [esp + 0x5c]
aa1 fstp st(0)
aa3 fld dword ptr [esp + 0x88]
aaa fmul st(2)
aac fld dword ptr [esp + 0x84]
ab3 fmul st(2)
ab5 fsubp st(1)
ab7 fstp dword ptr [esp + 0x60]
abb fstp st(0)
abd fstp st(0)
abf fld dword ptr [esp + 0x5c]
ac3 fmul dword ptr [esp + 0x5c]
ac7 fld dword ptr [esp + 0x58]
acb fmul dword ptr [esp + 0x58]
acf faddp st(1)
ad1 fld dword ptr [esp + 0x60]
ad5 fmul dword ptr [esp + 0x60]
ad9 faddp st(1)
adb fstp dword ptr [esp + 0x14]
adf mov ecx, dword ptr [esp + 0x14]
ae3 push ecx
ae4 call 0xae9
ae9 fld dword ptr [esp + 0x5c]
aed fmul st(1)
aef mov edx, dword ptr [esp + 0x5bc]
af6 mov eax, dword ptr [esp + 0x14]
afa push edx
afb mov edx, dword ptr [esp + 0x88]
b02 lea ecx, [esp + 0x60]
b06 push eax
b07 fstp dword ptr [esp + 0x64]
b0b fld dword ptr [esp + 0x68]
b0f fmul st(1)
b11 mov eax, dword ptr [esp + 0x5bc]
b18 push ecx
b19 push edx
b1a push eax
b1b fstp dword ptr [esp + 0x74]
b1f fmul dword ptr [esp + 0x78]
b23 fstp dword ptr [esp + 0x78]
b27 call dword ptr [esp + 0x5cc]
b2e add esp, 0x18
b31 test eax, eax
b33 je 0xb86
b35 mov ebx, dword ptr [esp + 0x5a4]
b3c mov ebp, dword ptr [esp + 0x264]
b43 jmp 0xb4b
b45 fstp st(0)
b47 fstp st(0)
b49 fstp st(0)
b4b mov eax, dword ptr [esp + 0x44]
b4f mov ecx, dword ptr [esp + 0x98]
b56 inc eax
b57 mov dword ptr [esp + 0x44], eax
b5b and eax, 0xffff
b60 cmp eax, ecx
b62 jl 0x7c6
b68 lea ecx, [esp + 0xd8]
b6f cmp ebp, ecx
b71 ja 0x58c
b77 lea edx, [esp + 0x298]
b7e cmp ebx, edx
b80 ja 0x268
b86 pop edi
b87 pop esi
b88 pop ebp
b89 pop ebx
b8a add esp, 0x598
b90 ret 
b91 nop 
b92 nop 
b93 nop 
b94 nop 
b95 nop 
b96 nop 
b97 nop 
b98 nop 
b99 nop 
b9a nop 
b9b nop 
b9c nop 
b9d nop 
b9e nop 
b9f nop 
