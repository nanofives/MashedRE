538d60 sub esp, 0x598
538d66 mov ecx, dword ptr [esp + 0x5a0]
538d6d mov eax, ecx
538d6f fld dword ptr [ecx + 0xc]
538d72 fsub dword ptr [ecx]
538d74 mov edx, dword ptr [eax]
538d76 mov dword ptr [esp + 0x258], edx
538d7d fstp dword ptr [esp + 0x264]
538d84 fld dword ptr [ecx + 0x10]
538d87 fsub dword ptr [ecx + 4]
538d8a mov edx, dword ptr [eax + 4]
538d8d mov dword ptr [esp + 0x25c], edx
538d94 fstp dword ptr [esp + 0x268]
538d9b fld dword ptr [ecx + 0x14]
538d9e fsub dword ptr [ecx + 8]
538da1 mov eax, dword ptr [eax + 8]
538da4 mov dword ptr [esp + 0x260], eax
538dab fstp dword ptr [esp + 0x26c]
538db2 fld dword ptr [esp + 0x264]
538db9 fcomp dword ptr [0x5d757c]
538dbf fnstsw ax
538dc1 test ah, 0x44
538dc4 jnp 0x538ddc
538dc6 fld dword ptr [0x5cc320]
538dcc fdiv dword ptr [esp + 0x264]
538dd3 fstp dword ptr [esp + 0x270]
538dda jmp 0x538de7
538ddc mov dword ptr [esp + 0x270], 0
538de7 fld dword ptr [esp + 0x268]
538dee fcomp dword ptr [0x5d757c]
538df4 fnstsw ax
538df6 test ah, 0x44
538df9 jnp 0x538e11
538dfb fld dword ptr [0x5cc320]
538e01 fdiv dword ptr [esp + 0x268]
538e08 fstp dword ptr [esp + 0x274]
538e0f jmp 0x538e1c
538e11 mov dword ptr [esp + 0x274], 0
538e1c fld dword ptr [esp + 0x26c]
538e23 fcomp dword ptr [0x5d757c]
538e29 fnstsw ax
538e2b test ah, 0x44
538e2e jnp 0x538e46
538e30 fld dword ptr [0x5cc320]
538e36 fdiv dword ptr [esp + 0x26c]
538e3d fstp dword ptr [esp + 0x278]
538e44 jmp 0x538e51
538e46 mov dword ptr [esp + 0x278], 0
538e51 fld dword ptr [ecx]
538e53 fcomp dword ptr [0x5d757c]
538e59 fld dword ptr [ecx]
538e5b fnstsw ax
538e5d and eax, 0x100
538e62 je 0x538e66
538e64 fchs 
538e66 fld dword ptr [ecx + 0xc]
538e69 fcomp dword ptr [0x5d757c]
538e6f fld dword ptr [ecx + 0xc]
538e72 fnstsw ax
538e74 and eax, 0x100
538e79 je 0x538e7d
538e7b fchs 
538e7d fxch st(1)
538e7f fcompp 
538e81 fnstsw ax
538e83 and eax, 0x100
538e88 jne 0x538e96
538e8a fld dword ptr [ecx]
538e8c fcomp dword ptr [0x5d757c]
538e92 fld dword ptr [ecx]
538e94 jmp 0x538ea2
538e96 fld dword ptr [ecx + 0xc]
538e99 fcomp dword ptr [0x5d757c]
538e9f fld dword ptr [ecx + 0xc]
538ea2 fnstsw ax
538ea4 and eax, 0x100
538ea9 je 0x538ead
538eab fchs 
538ead fld dword ptr [ecx + 4]
538eb0 fcomp dword ptr [0x5d757c]
538eb6 fld dword ptr [ecx + 4]
538eb9 fnstsw ax
538ebb and eax, 0x100
538ec0 je 0x538ec4
538ec2 fchs 
538ec4 fld dword ptr [ecx + 0x10]
538ec7 fcomp dword ptr [0x5d757c]
538ecd fld dword ptr [ecx + 0x10]
538ed0 fnstsw ax
538ed2 and eax, 0x100
538ed7 je 0x538edb
538ed9 fchs 
538edb fxch st(1)
538edd fcompp 
538edf fnstsw ax
538ee1 and eax, 0x100
538ee6 jne 0x538ef6
538ee8 fld dword ptr [ecx + 4]
538eeb fcomp dword ptr [0x5d757c]
538ef1 fld dword ptr [ecx + 4]
538ef4 jmp 0x538f02
538ef6 fld dword ptr [ecx + 0x10]
538ef9 fcomp dword ptr [0x5d757c]
538eff fld dword ptr [ecx + 0x10]
538f02 fnstsw ax
538f04 and eax, 0x100
538f09 je 0x538f0d
538f0b fchs 
538f0d fld dword ptr [ecx + 8]
538f10 fcomp dword ptr [0x5d757c]
538f16 fld dword ptr [ecx + 8]
538f19 fnstsw ax
538f1b and eax, 0x100
538f20 je 0x538f24
538f22 fchs 
538f24 fld dword ptr [ecx + 0x14]
538f27 fcomp dword ptr [0x5d757c]
538f2d fld dword ptr [ecx + 0x14]
538f30 fnstsw ax
538f32 and eax, 0x100
538f37 je 0x538f3b
538f39 fchs 
538f3b fxch st(1)
538f3d fcompp 
538f3f fnstsw ax
538f41 and eax, 0x100
538f46 jne 0x538f56
538f48 fld dword ptr [ecx + 8]
538f4b fcomp dword ptr [0x5d757c]
538f51 fld dword ptr [ecx + 8]
538f54 jmp 0x538f62
538f56 fld dword ptr [ecx + 0x14]
538f59 fcomp dword ptr [0x5d757c]
538f5f fld dword ptr [ecx + 0x14]
538f62 fnstsw ax
538f64 and eax, 0x100
538f69 je 0x538f6d
538f6b fchs 
538f6d fxch st(2)
538f6f fmul dword ptr [0x5ce54c]
538f75 mov ecx, dword ptr [esp + 0x59c]
538f7c push ebx
538f7d push ebp
538f7e push esi
538f7f fstp dword ptr [esp + 0x288]
538f86 mov edx, dword ptr [ecx + 0x1c]
538f89 push edi
538f8a fmul dword ptr [0x5ce54c]
538f90 mov dword ptr [esp + 0x298], edx
538f97 mov dword ptr [esp + 0x29c], 0
538fa2 mov dword ptr [esp + 0x2a0], 0x3f800000
538fad lea ebx, [esp + 0x2a4]
538fb4 fstp dword ptr [esp + 0x290]
538fbb fmul dword ptr [0x5ce54c]
538fc1 fstp dword ptr [esp + 0x294]
538fc8 sub ebx, 0xc
538fcb mov dword ptr [esp + 0x5a4], ebx
538fd2 mov ecx, dword ptr [ebx]
538fd4 cmp dword ptr [ecx], 0
538fd7 jl 0x5391bf
538fdd mov eax, dword ptr [ecx]
538fdf fld dword ptr [esp + eax + 0x274]
538fe6 fld dword ptr [esp + eax + 0x268]
538fed fld dword ptr [esp + eax + 0x28c]
538ff4 fld st(2)
538ff6 fmul dword ptr [ebx + 8]
538ff9 fadd st(2)
538ffb fstp dword ptr [esp + 0x18]
538fff fld st(2)
539001 fmul dword ptr [ebx + 4]
539004 fadd st(2)
539006 fstp dword ptr [esp + 0x10]
53900a fld dword ptr [ecx + 0x14]
53900d fsub st(1)
53900f fstp dword ptr [esp + 0x1c]
539013 fld dword ptr [ecx + 0x10]
539016 fadd st(1)
539018 fstp dword ptr [esp + 0x14]
53901c fstp st(0)
53901e fstp st(0)
539020 fcomp dword ptr [0x5d757c]
539026 fnstsw ax
539028 and eax, 0x4100
53902d jne 0x5390ea
539033 fld dword ptr [esp + 0x1c]
539037 fcomp dword ptr [esp + 0x18]
53903b fnstsw ax
53903d and eax, 0x4100
539042 jne 0x53904e
539044 mov eax, dword ptr [ecx + 8]
539047 mov dword ptr [ebx], eax
539049 jmp 0x5391ad
53904e fld dword ptr [esp + 0x14]
539052 fcomp dword ptr [esp + 0x10]
539056 fnstsw ax
539058 test ah, 5
53905b jp 0x539067
53905d mov ecx, dword ptr [ecx + 0xc]
539060 mov dword ptr [ebx], ecx
539062 jmp 0x5391ad
539067 add ebx, 0xc
53906a mov dword ptr [esp + 0x5a4], ebx
539071 mov edx, dword ptr [ecx]
539073 mov eax, dword ptr [ecx + 8]
539076 fld dword ptr [esp + edx + 0x280]
53907d fld dword ptr [esp + 0x14]
539081 mov dword ptr [ebx], eax
539083 mov eax, dword ptr [esp + 0x5a4]
53908a fcomp dword ptr [esp + 0x18]
53908e mov edx, dword ptr [eax - 8]
539091 mov dword ptr [eax + 4], edx
539094 mov eax, dword ptr [esp + 0x5a4]
53909b mov edx, dword ptr [eax - 4]
53909e mov dword ptr [eax + 8], edx
5390a1 fnstsw ax
5390a3 test ah, 5
5390a6 jp 0x5390bf
5390a8 fld dword ptr [esp + 0x14]
5390ac fsub dword ptr [esp + 0x18]
5390b0 mov eax, dword ptr [esp + 0x5a4]
5390b7 fmul st(1)
5390b9 fadd dword ptr [eax + 8]
5390bc fstp dword ptr [eax + 8]
5390bf fld dword ptr [esp + 0x1c]
5390c3 mov eax, dword ptr [ecx + 0xc]
5390c6 mov ecx, dword ptr [esp + 0x5a4]
5390cd fcomp dword ptr [esp + 0x10]
5390d1 mov dword ptr [ecx - 0xc], eax
5390d4 fnstsw ax
5390d6 and eax, 0x4100
5390db jne 0x5391ab
5390e1 fld dword ptr [esp + 0x1c]
5390e5 jmp 0x539198
5390ea fld dword ptr [esp + 0x14]
5390ee fcomp dword ptr [esp + 0x18]
5390f2 fnstsw ax
5390f4 test ah, 5
5390f7 jp 0x539103
5390f9 mov edx, dword ptr [ecx + 0xc]
5390fc mov dword ptr [ebx], edx
5390fe jmp 0x5391ad
539103 fld dword ptr [esp + 0x1c]
539107 fcomp dword ptr [esp + 0x10]
53910b fnstsw ax
53910d and eax, 0x4100
539112 jne 0x53911e
539114 mov eax, dword ptr [ecx + 8]
539117 mov dword ptr [ebx], eax
539119 jmp 0x5391ad
53911e add ebx, 0xc
539121 mov dword ptr [esp + 0x5a4], ebx
539128 mov edx, dword ptr [ecx]
53912a mov eax, dword ptr [ecx + 0xc]
53912d fld dword ptr [esp + edx + 0x280]
539134 fld dword ptr [esp + 0x1c]
539138 mov dword ptr [ebx], eax
53913a mov eax, dword ptr [esp + 0x5a4]
539141 fcomp dword ptr [esp + 0x18]
539145 mov edx, dword ptr [eax - 8]
539148 mov dword ptr [eax + 4], edx
53914b mov eax, dword ptr [esp + 0x5a4]
539152 mov edx, dword ptr [eax - 4]
539155 mov dword ptr [eax + 8], edx
539158 fnstsw ax
53915a and eax, 0x4100
53915f jne 0x539178
539161 fld dword ptr [esp + 0x1c]
539165 fsub dword ptr [esp + 0x18]
539169 mov eax, dword ptr [esp + 0x5a4]
539170 fmul st(1)
539172 fadd dword ptr [eax + 8]
539175 fstp dword ptr [eax + 8]
539178 fld dword ptr [esp + 0x14]
53917c mov eax, dword ptr [ecx + 8]
53917f mov ecx, dword ptr [esp + 0x5a4]
539186 fcomp dword ptr [esp + 0x10]
53918a mov dword ptr [ecx - 0xc], eax
53918d fnstsw ax
53918f test ah, 5
539192 jp 0x5391ab
539194 fld dword ptr [esp + 0x14]
539198 fsub dword ptr [esp + 0x10]
53919c mov eax, dword ptr [esp + 0x5a4]
5391a3 fmul st(1)
5391a5 fadd dword ptr [eax - 8]
5391a8 fstp dword ptr [eax - 8]
5391ab fstp st(0)
5391ad mov ebx, dword ptr [esp + 0x5a4]
5391b4 mov ecx, dword ptr [ebx]
5391b6 cmp dword ptr [ecx], 0
5391b9 jge 0x538fdd
5391bf mov ecx, dword ptr [ebx]
5391c1 mov edx, dword ptr [0x7dc5b4]
5391c7 mov dword ptr [esp + 0x80], ecx
5391ce mov eax, dword ptr [ecx + edx]
5391d1 test eax, eax
5391d3 mov dword ptr [esp + 0x90], eax
5391da je 0x5398d7
5391e0 mov edx, dword ptr [ecx + 4]
5391e3 mov ecx, dword ptr [ecx + 8]
5391e6 mov dword ptr [esp + 0x9c], eax
5391ed mov word ptr [esp + 0xd2], 0
5391f7 mov byte ptr [esp + 0xd1], 0xff
5391ff cmp word ptr [eax + 0x1e], 0
539204 mov dword ptr [esp + 0x94], edx
53920b mov dword ptr [esp + 0x54], ecx
53920f jne 0x53921b
539211 mov dl, byte ptr [eax + 0x1c]
539214 mov byte ptr [esp + 0xd1], dl
53921b mov eax, dword ptr [esp + 0x268]
539222 mov ecx, dword ptr [esp + 0x26c]
539229 mov edx, dword ptr [esp + 0x270]
539230 mov dword ptr [esp + 0xa0], eax
539237 mov eax, dword ptr [esp + 0x274]
53923e mov dword ptr [esp + 0xa4], ecx
539245 mov ecx, dword ptr [esp + 0x278]
53924c mov dword ptr [esp + 0xa8], edx
539253 mov edx, dword ptr [esp + 0x27c]
53925a mov dword ptr [esp + 0xac], eax
539261 mov eax, dword ptr [esp + 0x280]
539268 mov dword ptr [esp + 0xb0], ecx
53926f mov ecx, dword ptr [esp + 0x284]
539276 mov dword ptr [esp + 0xb4], edx
53927d mov edx, dword ptr [esp + 0x288]
539284 mov dword ptr [esp + 0xb8], eax
53928b mov eax, dword ptr [esp + 0x28c]
539292 mov dword ptr [esp + 0xbc], ecx
539299 mov ecx, dword ptr [esp + 0x290]
5392a0 mov dword ptr [esp + 0xc0], edx
5392a7 mov edx, dword ptr [esp + 0x294]
5392ae mov dword ptr [esp + 0xc4], eax
5392b5 lea eax, [esp + 0xd0]
5392bc mov dword ptr [esp + 0xc8], ecx
5392c3 mov dword ptr [esp + 0xcc], edx
5392ca mov dword ptr [esp + 0xd8], eax
5392d1 mov ecx, dword ptr [ebx + 4]
5392d4 lea ebp, [esp + 0xe4]
5392db mov dword ptr [esp + 0xdc], ecx
5392e2 mov edx, dword ptr [ebx + 8]
5392e5 mov dword ptr [esp + 0xe0], edx
5392ec sub ebp, 0xc
5392ef mov dword ptr [esp + 0x264], ebp
5392f6 mov eax, dword ptr [ebp]
5392f9 cmp byte ptr [eax + 1], 0xff
5392fd jne 0x5394fa
539303 xor ecx, ecx
539305 mov cx, word ptr [eax + 2]
539309 mov eax, dword ptr [esp + 0x9c]
539310 shl ecx, 4
539313 add ecx, dword ptr [eax + 0x20]
539316 mov dl, byte ptr [ecx]
539318 and edx, 0xc
53931b fld dword ptr [esp + edx + 0xac]
539322 fld dword ptr [esp + edx + 0xa0]
539329 fld dword ptr [esp + edx + 0xc4]
539330 fld st(2)
539332 fmul dword ptr [ebp + 8]
539335 fadd st(2)
539337 fstp dword ptr [esp + 0x14]
53933b fld st(2)
53933d fmul dword ptr [ebp + 4]
539340 fadd st(2)
539342 fstp dword ptr [esp + 0x1c]
539346 fld dword ptr [ecx + 0xc]
539349 fsub st(1)
53934b fstp dword ptr [esp + 0x10]
53934f fld dword ptr [ecx + 4]
539352 fadd st(1)
539354 fstp dword ptr [esp + 0x18]
539358 fstp st(0)
53935a fstp st(0)
53935c fcomp dword ptr [0x5d757c]
539362 fnstsw ax
539364 and eax, 0x4100
539369 jne 0x539421
53936f fld dword ptr [esp + 0x10]
539373 fcomp dword ptr [esp + 0x14]
539377 fnstsw ax
539379 and eax, 0x4100
53937e jne 0x539388
539380 mov dword ptr [ebp], ecx
539383 jmp 0x5394df
539388 fld dword ptr [esp + 0x18]
53938c fcomp dword ptr [esp + 0x1c]
539390 fnstsw ax
539392 test ah, 5
539395 jp 0x5393a2
539397 add ecx, 8
53939a mov dword ptr [ebp], ecx
53939d jmp 0x5394df
5393a2 add ebp, 0xc
5393a5 mov dword ptr [esp + 0x264], ebp
5393ac fld dword ptr [esp + edx + 0xb8]
5393b3 fld dword ptr [esp + 0x18]
5393b7 mov dword ptr [ebp], ecx
5393ba mov eax, dword ptr [esp + 0x264]
5393c1 fcomp dword ptr [esp + 0x14]
5393c5 mov edx, dword ptr [eax - 8]
5393c8 mov dword ptr [eax + 4], edx
5393cb mov eax, dword ptr [esp + 0x264]
5393d2 mov edx, dword ptr [eax - 4]
5393d5 mov dword ptr [eax + 8], edx
5393d8 fnstsw ax
5393da test ah, 5
5393dd jp 0x5393f6
5393df fld dword ptr [esp + 0x18]
5393e3 fsub dword ptr [esp + 0x14]
5393e7 mov eax, dword ptr [esp + 0x264]
5393ee fmul st(1)
5393f0 fadd dword ptr [eax + 8]
5393f3 fstp dword ptr [eax + 8]
5393f6 fld dword ptr [esp + 0x10]
5393fa fcomp dword ptr [esp + 0x1c]
5393fe mov eax, dword ptr [esp + 0x264]
539405 add ecx, 8
539408 mov dword ptr [eax - 0xc], ecx
53940b fnstsw ax
53940d and eax, 0x4100
539412 jne 0x5394dd
539418 fld dword ptr [esp + 0x10]
53941c jmp 0x5394ca
539421 fld dword ptr [esp + 0x18]
539425 fcomp dword ptr [esp + 0x14]
539429 fnstsw ax
53942b test ah, 5
53942e jp 0x53943b
539430 add ecx, 8
539433 mov dword ptr [ebp], ecx
539436 jmp 0x5394df
53943b fld dword ptr [esp + 0x10]
53943f fcomp dword ptr [esp + 0x1c]
539443 fnstsw ax
539445 and eax, 0x4100
53944a jne 0x539454
53944c mov dword ptr [ebp], ecx
53944f jmp 0x5394df
539454 add ebp, 0xc
539457 mov dword ptr [esp + 0x264], ebp
53945e fld dword ptr [esp + edx + 0xb8]
539465 lea edx, [ecx + 8]
539468 fld dword ptr [esp + 0x10]
53946c mov dword ptr [ebp], edx
53946f mov eax, dword ptr [esp + 0x264]
539476 fcomp dword ptr [esp + 0x14]
53947a mov edx, dword ptr [eax - 8]
53947d mov dword ptr [eax + 4], edx
539480 mov eax, dword ptr [esp + 0x264]
539487 mov edx, dword ptr [eax - 4]
53948a mov dword ptr [eax + 8], edx
53948d fnstsw ax
53948f and eax, 0x4100
539494 jne 0x5394ad
539496 fld dword ptr [esp + 0x10]
53949a fsub dword ptr [esp + 0x14]
53949e mov eax, dword ptr [esp + 0x264]
5394a5 fmul st(1)
5394a7 fadd dword ptr [eax + 8]
5394aa fstp dword ptr [eax + 8]
5394ad fld dword ptr [esp + 0x18]
5394b1 fcomp dword ptr [esp + 0x1c]
5394b5 mov eax, dword ptr [esp + 0x264]
5394bc mov dword ptr [eax - 0xc], ecx
5394bf fnstsw ax
5394c1 test ah, 5
5394c4 jp 0x5394dd
5394c6 fld dword ptr [esp + 0x18]
5394ca fsub dword ptr [esp + 0x1c]
5394ce mov eax, dword ptr [esp + 0x264]
5394d5 fmul st(1)
5394d7 fadd dword ptr [eax - 8]
5394da fstp dword ptr [eax - 8]
5394dd fstp st(0)
5394df mov ebp, dword ptr [esp + 0x264]
5394e6 mov eax, dword ptr [ebp]
5394e9 cmp byte ptr [eax + 1], 0xff
5394ed je 0x539303
5394f3 mov ebx, dword ptr [esp + 0x5a4]
5394fa mov ecx, dword ptr [ebp]
5394fd mov ax, word ptr [ecx + 2]
539501 movzx cx, byte ptr [ecx + 1]
539506 mov dword ptr [esp + 0x44], eax
53950a and eax, 0xffff
53950f and ecx, 0xffff
539515 add ecx, eax
539517 cmp eax, ecx
539519 mov dword ptr [esp + 0x98], ecx
539520 jge 0x5398c8
539526 mov ecx, dword ptr [esp + 0x90]
53952d mov ecx, dword ptr [ecx + 0x24]
539530 test ecx, ecx
539532 je 0x53953c
539534 xor edi, edi
539536 mov di, word ptr [ecx + eax*2]
53953a jmp 0x53953e
53953c mov edi, eax
53953e mov esi, dword ptr [esp + 0x94]
539545 mov edx, dword ptr [esp + 0x54]
539549 xor eax, eax
53954b mov ax, word ptr [esi + edi*8]
53954f lea eax, [eax + eax*2]
539552 lea ecx, [edx + eax*4]
539555 xor eax, eax
539557 mov ax, word ptr [esi + edi*8 + 2]
53955c lea eax, [eax + eax*2]
53955f fld dword ptr [edx + eax*4]
539562 fsub dword ptr [ecx]
539564 lea edx, [edx + eax*4]
539567 xor eax, eax
539569 mov ax, word ptr [esi + edi*8 + 4]
53956e mov esi, dword ptr [esp + 0x54]
539572 fstp dword ptr [esp + 0x38]
539576 fld dword ptr [edx + 4]
539579 fsub dword ptr [ecx + 4]
53957c lea eax, [eax + eax*2]
53957f fstp dword ptr [esp + 0x3c]
539583 fld dword ptr [edx + 8]
539586 fsub dword ptr [ecx + 8]
539589 lea esi, [esi + eax*4]
53958c fstp dword ptr [esp + 0x40]
539590 fld dword ptr [esi]
539592 fsub dword ptr [ecx]
539594 fstp dword ptr [esp + 0x20]
539598 fld dword ptr [esi + 4]
53959b fsub dword ptr [ecx + 4]
53959e fstp dword ptr [esp + 0x24]
5395a2 fld dword ptr [esi + 8]
5395a5 fsub dword ptr [ecx + 8]
5395a8 fst dword ptr [esp + 0x28]
5395ac fmul dword ptr [esp + 0x278]
5395b3 fld dword ptr [esp + 0x24]
5395b7 fmul dword ptr [esp + 0x27c]
5395be fsubp st(1)
5395c0 fld dword ptr [esp + 0x20]
5395c4 fmul dword ptr [esp + 0x27c]
5395cb fld dword ptr [esp + 0x28]
5395cf fmul dword ptr [esp + 0x274]
5395d6 fsubp st(1)
5395d8 fld dword ptr [esp + 0x24]
5395dc fmul dword ptr [esp + 0x274]
5395e3 fld dword ptr [esp + 0x20]
5395e7 fmul dword ptr [esp + 0x278]
5395ee fsubp st(1)
5395f0 fld st(1)
5395f2 fmul dword ptr [esp + 0x3c]
5395f6 fld st(3)
5395f8 fmul dword ptr [esp + 0x38]
5395fc faddp st(1)
5395fe fld st(1)
539600 fmul dword ptr [esp + 0x40]
539604 faddp st(1)
539606 fst dword ptr [esp + 0x18]
53960a fcomp dword ptr [0x5e4574]
539610 fnstsw ax
539612 and eax, 0x4100
539617 jne 0x5398a5
53961d fld dword ptr [esp + 0x18]
539621 fmul dword ptr [0x5cea1c]
539627 fstp dword ptr [esp + 0x14]
53962b fld dword ptr [esp + 0x18]
53962f fsub dword ptr [esp + 0x14]
539633 fstp dword ptr [esp + 0x1c]
539637 fld dword ptr [esp + 0x268]
53963e fsub dword ptr [ecx]
539640 fstp dword ptr [esp + 0x2c]
539644 fld dword ptr [ecx + 4]
539647 fsubr dword ptr [esp + 0x26c]
53964e fstp dword ptr [esp + 0x30]
539652 fld dword ptr [ecx + 8]
539655 fsubr dword ptr [esp + 0x270]
53965c fstp dword ptr [esp + 0x34]
539660 fld dword ptr [esp + 0x30]
539664 fmul st(2)
539666 fld dword ptr [esp + 0x2c]
53966a fmul st(4)
53966c faddp st(1)
53966e fld dword ptr [esp + 0x34]
539672 fmul st(2)
539674 faddp st(1)
539676 fstp dword ptr [esp + 0x10]
53967a fstp st(0)
53967c fstp st(0)
53967e fstp st(0)
539680 fld dword ptr [esp + 0x10]
539684 fcomp dword ptr [esp + 0x14]
539688 fnstsw ax
53968a and eax, 0x100
53968f jne 0x5398ab
539695 fld dword ptr [esp + 0x10]
539699 fcomp dword ptr [esp + 0x1c]
53969d fnstsw ax
53969f test ah, 0x41
5396a2 jp 0x5398ab
5396a8 fld dword ptr [esp + 0x30]
5396ac fmul dword ptr [esp + 0x40]
5396b0 fld dword ptr [esp + 0x34]
5396b4 fmul dword ptr [esp + 0x3c]
5396b8 fsubp st(1)
5396ba fstp dword ptr [esp + 0x48]
5396be fld dword ptr [esp + 0x34]
5396c2 fmul dword ptr [esp + 0x38]
5396c6 fld dword ptr [esp + 0x2c]
5396ca fmul dword ptr [esp + 0x40]
5396ce fsubp st(1)
5396d0 fstp dword ptr [esp + 0x4c]
5396d4 fld dword ptr [esp + 0x2c]
5396d8 fmul dword ptr [esp + 0x3c]
5396dc fld dword ptr [esp + 0x30]
5396e0 fmul dword ptr [esp + 0x38]
5396e4 fsubp st(1)
5396e6 fstp dword ptr [esp + 0x50]
5396ea fld dword ptr [esp + 0x4c]
5396ee fmul dword ptr [esp + 0x278]
5396f5 fld dword ptr [esp + 0x48]
5396f9 fmul dword ptr [esp + 0x274]
539700 faddp st(1)
539702 fld dword ptr [esp + 0x50]
539706 fmul dword ptr [esp + 0x27c]
53970d faddp st(1)
53970f fcom dword ptr [esp + 0x14]
539713 fnstsw ax
539715 and eax, 0x100
53971a jne 0x5398a9
539720 fld dword ptr [esp + 0x10]
539724 fadd st(1)
539726 fcomp dword ptr [esp + 0x1c]
53972a fnstsw ax
53972c test ah, 0x41
53972f fstp st(0)
539731 jp 0x5398ab
539737 fld dword ptr [esp + 0x4c]
53973b fmul dword ptr [esp + 0x24]
53973f fld dword ptr [esp + 0x48]
539743 fmul dword ptr [esp + 0x20]
539747 faddp st(1)
539749 fld dword ptr [esp + 0x50]
53974d fmul dword ptr [esp + 0x28]
539751 faddp st(1)
539753 fst dword ptr [esp + 0x10]
539757 fcomp dword ptr [esp + 0x14]
53975b fnstsw ax
53975d and eax, 0x100
539762 jne 0x5398ab
539768 fld dword ptr [esp + 0x10]
53976c fcomp dword ptr [esp + 0x1c]
539770 fnstsw ax
539772 test ah, 0x41
539775 jp 0x5398ab
53977b fld dword ptr [esp + 0x10]
53977f fdiv dword ptr [esp + 0x18]
539783 mov eax, ecx
539785 mov ebx, dword ptr [eax]
539787 mov dword ptr [esp + 0x64], ebx
53978b mov ebx, dword ptr [eax + 4]
53978e mov dword ptr [esp + 0x68], ebx
539792 mov eax, dword ptr [eax + 8]
539795 mov dword ptr [esp + 0x70], edi
539799 mov dword ptr [esp + 0x6c], eax
53979d mov dword ptr [esp + 0x74], ecx
5397a1 mov dword ptr [esp + 0x78], edx
5397a5 mov dword ptr [esp + 0x7c], esi
5397a9 fstp dword ptr [esp + 0x10]
5397ad fld dword ptr [edx]
5397af fsub dword ptr [ecx]
5397b1 fld dword ptr [edx + 4]
5397b4 fsub dword ptr [ecx + 4]
5397b7 fld dword ptr [edx + 8]
5397ba fsub dword ptr [ecx + 8]
5397bd fld dword ptr [esi]
5397bf fsub dword ptr [ecx]
5397c1 fstp dword ptr [esp + 0x84]
5397c8 fld dword ptr [esi + 4]
5397cb fsub dword ptr [ecx + 4]
5397ce fstp dword ptr [esp + 0x88]
5397d5 fld dword ptr [esi + 8]
5397d8 fsub dword ptr [ecx + 8]
5397db fld st(0)
5397dd fmul st(3)
5397df fld dword ptr [esp + 0x88]
5397e6 fmul st(3)
5397e8 fsubp st(1)
5397ea fstp dword ptr [esp + 0x58]
5397ee fld dword ptr [esp + 0x84]
5397f5 fmul st(2)
5397f7 fxch st(1)
5397f9 fmul st(4)
5397fb fsubp st(1)
5397fd fstp dword ptr [esp + 0x5c]
539801 fstp st(0)
539803 fld dword ptr [esp + 0x88]
53980a fmul st(2)
53980c fld dword ptr [esp + 0x84]
539813 fmul st(2)
539815 fsubp st(1)
539817 fstp dword ptr [esp + 0x60]
53981b fstp st(0)
53981d fstp st(0)
53981f fld dword ptr [esp + 0x5c]
539823 fmul dword ptr [esp + 0x5c]
539827 fld dword ptr [esp + 0x58]
53982b fmul dword ptr [esp + 0x58]
53982f faddp st(1)
539831 fld dword ptr [esp + 0x60]
539835 fmul dword ptr [esp + 0x60]
539839 faddp st(1)
53983b fstp dword ptr [esp + 0x14]
53983f mov ecx, dword ptr [esp + 0x14]
539843 push ecx
539844 call 0x4c3b90
539849 fld dword ptr [esp + 0x5c]
53984d fmul st(1)
53984f mov edx, dword ptr [esp + 0x5bc]
539856 mov eax, dword ptr [esp + 0x14]
53985a push edx
53985b mov edx, dword ptr [esp + 0x88]
539862 fstp dword ptr [esp + 0x60]
539866 fld dword ptr [esp + 0x64]
53986a fmul st(1)
53986c lea ecx, [esp + 0x60]
539870 push eax
539871 mov eax, dword ptr [esp + 0x5bc]
539878 push ecx
539879 fstp dword ptr [esp + 0x6c]
53987d push edx
53987e push eax
53987f fmul dword ptr [esp + 0x78]
539883 fstp dword ptr [esp + 0x78]
539887 call dword ptr [esp + 0x5cc]
53988e add esp, 0x18
539891 test eax, eax
539893 je 0x5398e6
539895 mov ebx, dword ptr [esp + 0x5a4]
53989c mov ebp, dword ptr [esp + 0x264]
5398a3 jmp 0x5398ab
5398a5 fstp st(0)
5398a7 fstp st(0)
5398a9 fstp st(0)
5398ab mov eax, dword ptr [esp + 0x44]
5398af mov ecx, dword ptr [esp + 0x98]
5398b6 inc eax
5398b7 mov dword ptr [esp + 0x44], eax
5398bb and eax, 0xffff
5398c0 cmp eax, ecx
5398c2 jl 0x539526
5398c8 lea ecx, [esp + 0xd8]
5398cf cmp ebp, ecx
5398d1 ja 0x5392ec
5398d7 lea edx, [esp + 0x298]
5398de cmp ebx, edx
5398e0 ja 0x538fc8
5398e6 pop edi
5398e7 pop esi
5398e8 pop ebp
5398e9 pop ebx
5398ea add esp, 0x598
