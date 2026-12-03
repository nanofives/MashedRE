# layout compare: before D:\MashedWT\PAD-FIRST-LINK-LAYOUT_clean\1bd70d44b\mashedmod\build / after D:\MashedWT\PAD-FIRST-LINK-LAYOUT_clean\4f44e463b\mashedmod\build

## default VS2022 exe (mashedmod/build/mashed_re.exe)
section tables equal: False
  .text    0x00011000 vsize 0x0036472f chars 0x60000020
  .rdata   0x00376000 vsize 0x000882ac chars 0x40000040
  .data    0x003ff000 vsize 0x00d91d28 chars 0xc0000040
  .fptable 0x01191000 vsize 0x00000080 chars 0xc0000040
  .rsrc    0x01192000 vsize 0x00008510 chars 0x40000040
  .reloc   0x0119b000 vsize 0x0002edb0 chars 0x42000040
map symbols: before 37145, after 37145, differing addresses or presence: 9307
  ?$TSS0@?1??A4First@?A0x18c50ebe@Vehicle@mashed_re@@YA_NXZ@4HA: None -> 15284368
  ?$TSS0@?1??A4First@?A0xb2831b01@Vehicle@mashed_re@@YA_NXZ@4HA: 15284368 -> None
  ?$TSS0@?1??AiVehiclesOn@?A0x95589a00@Race@mashed_re@@YA_NXZ@4HA: None -> 16177152
  ?$TSS0@?1??AiVehiclesOn@?A0x9a3fb608@Race@mashed_re@@YA_NXZ@4HA: 16177152 -> None
  ?$TSS0@?1??ApplyMorph@?A0x1d169875@LibRw@mashed_re@@YAXHM@Z@4HA: None -> 18374608
  ?$TSS0@?1??ApplyMorph@?A0xe71771f9@LibRw@mashed_re@@YAXHM@Z@4HA: 18374608 -> None
  ?$TSS0@?1??ApplyX87Pc24AfterDevice@?A0x46694fed@@YAXXZ@4HA: 14966804 -> None
  ?$TSS0@?1??ApplyX87Pc24AfterDevice@?A0x941aca79@@YAXXZ@4HA: None -> 14966804
  ?$TSS0@?1??BoxProducersEnabled@?A0x067b35bf@D3d9Render@mashed_re@@YA_NXZ@4HA: None -> 15204636
  ?$TSS0@?1??BoxProducersEnabled@?A0x4a22d5d1@D3d9Render@mashed_re@@YA_NXZ@4HA: 15204636 -> None
  ?$TSS0@?1??BoxTrace@?A0x067b35bf@D3d9Render@mashed_re@@YAXPBDHHH@Z@4HA: None -> 15204644
  ?$TSS0@?1??BoxTrace@?A0x4a22d5d1@D3d9Render@mashed_re@@YAXPBDHHH@Z@4HA: 15204644 -> None
  ?$TSS0@?1??BuildDffBatches@?A0x067b35bf@D3d9Render@mashed_re@@YAXPAUIDirect3DDevice9@@ABVDffModel@Track@4@ABV?$vector@VDictionary@Txd@mashed_re@@V?$allocator@VDictionary@Txd@mashed_re@@@std@@@std@@PAV?$vector@V?$vector@UV@TrackRenderer@D3d9Render@mashed_re@@V?$allocator@UV@TrackRenderer@D3d9Render@mashed_re@@@std@@@std@@V?$allocator@V?$vector@UV@TrackRenderer@D3d9Render@mashed_re@@V?$allocator@UV@TrackRenderer@D3d9Render@mashed_re@@@std@@@std@@@2@@9@PAV?$vector@PAUIDirect3DTexture9@@V?$allocator@PAUIDirect3DTexture9@@@std@@@9@PBUAtomicLight@234@@Z@4HA: None -> 15205240
  ?$TSS0@?1??BuildDffBatches@?A0x4a22d5d1@D3d9Render@mashed_re@@YAXPAUIDirect3DDevice9@@ABVDffModel@Track@4@ABV?$vector@VDictionary@Txd@mashed_re@@V?$allocator@VDictionary@Txd@mashed_re@@@std@@@std@@PAV?$vector@V?$vector@UV@TrackRenderer@D3d9Render@mashed_re@@V?$allocator@UV@TrackRenderer@D3d9Render@mashed_re@@@std@@@std@@V?$allocator@V?$vector@UV@TrackRenderer@D3d9Render@mashed_re@@V?$allocator@UV@TrackRenderer@D3d9Render@mashed_re@@@std@@@std@@@2@@9@PAV?$vector@PAUIDirect3DTexture9@@V?$allocator@PAUIDirect3DTexture9@@@std@@@9@PBUAtomicLight@234@@Z@4HA: 15205240 -> None
  ?$TSS0@?1??CamReplayP3On@?A0x067b35bf@D3d9Render@mashed_re@@YA_NXZ@4HA: None -> 15222832
  ?$TSS0@?1??CamReplayP3On@?A0x4a22d5d1@D3d9Render@mashed_re@@YA_NXZ@4HA: 15222832 -> None
  ?$TSS0@?1??CamReplayState@?A0x067b35bf@D3d9Render@mashed_re@@YAAAUCamReplay@234@XZ@4HA: None -> 15222824
  ?$TSS0@?1??CamReplayState@?A0x4a22d5d1@D3d9Render@mashed_re@@YAAAUCamReplay@234@XZ@4HA: 15222824 -> None
  ?$TSS0@?1??CarState0Log@?A0x067b35bf@D3d9Render@mashed_re@@YAPAU_iobuf@@XZ@4HA: None -> 15205372
  ?$TSS0@?1??CarState0Log@?A0x4a22d5d1@D3d9Render@mashed_re@@YAPAU_iobuf@@XZ@4HA: 15205372 -> None
PE bytes with timestamp/checksum/debug-id masked: before 27266bd7d4961db8 after 51341f8200bf60c0 equal: False
  _g_b17_low_arena_pad: before 0x004428a0 after 0x004428a0

## object exe, before (D:\MashedWT\PAD-FIRST-LINK-LAYOUT_clean\1bd70d44b\mashedmod\build\ddkobj\mashed_re_ddk.exe)
  .text    0x00011000..0x00371a1e chars 0x60000020
  .rdata   0x00372000..0x003fd89f chars 0x40000040
  .data    0x003fe000..0x011900c7 chars 0xc0000040
  .fptable 0x01191000..0x0119107f chars 0xc0000040
  .rsrc    0x01192000..0x0119a50f chars 0x40000040
  .reloc   0x0119b000..0x011c573b chars 0x42000040
pad 0x00441b00..0x00e41aff in .data; exe image below the pad ends 0x011900c7
untrapped original range below the pad: 0x00401000..0x00441fff (65 pages)
ddkobj summary: {"identical": 2777, "different": 127, "not_in_map": 53, "functions": 2957, "units_linked": 2789, "refusals": {"fail:externalized-static-register-convention": 14, "fail:static-global-unmapped": 1, "fail:wrapper-redefines-globals": 4}}

## object exe, after (D:\MashedWT\PAD-FIRST-LINK-LAYOUT_clean\4f44e463b\mashedmod\build\ddkobj\mashed_re_ddk.exe)
  .text    0x00011000..0x00371a1e chars 0x60000020
  .b17pad  0x00372000..0x00d71fff chars 0xc0000080
  .rdata   0x00d72000..0x00dfd8af chars 0x40000040
  .data    0x00dfe000..0x01b900c7 chars 0xc0000040
  .fptable 0x01b91000..0x01b9107f chars 0xc0000040
  .rsrc    0x01b92000..0x01b9a50f chars 0x40000040
  .reloc   0x01b9b000..0x01bc572f chars 0x42000040
pad 0x00372000..0x00d71fff in .b17pad; exe image below the pad ends 0x00371a1e
untrapped original range below the pad: none (pad starts 0x00372000, 0x8f000 bytes below 0x00401000)
ddkobj summary: {"identical": 2777, "different": 127, "not_in_map": 53, "functions": 2957, "units_linked": 2789, "refusals": {"fail:externalized-static-register-convention": 14, "fail:static-global-unmapped": 1, "fail:wrapper-redefines-globals": 4}}

DIFFERENT rvas: before 127, after 127; only before []; only after []
dual_body_rvas equal: True
