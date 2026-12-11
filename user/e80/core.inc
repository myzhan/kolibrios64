; Generated native x86-64 assembly.
Z80WriteMem:
        cmp di, 16384
        jb e80_LBB0_2
        push rbp
        mov rbp, rsp
        mov rax, qword[rdx + 8]
        movzx ecx, di
        mov byte[rax + rcx], sil
        pop rbp
e80_LBB0_2:
        ret
        align 16
e80_LCPI1_0:
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 61440
Z80Reset:
        push rbp
        mov rbp, rsp
        and word[rdi + 44], 0
        and qword[rdi + 36], 0
        movaps xmm0, dqword[e80_LCPI1_0]
        movups dqword[rdi + 20], xmm0
        mov rax, -281474976710656
        mov qword[rdi + 46], rax
        mov dword[rdi + 56], esi
        mov dword[rdi + 60], esi
        and word[rdi + 69], 0
        and dword[rdi + 16], 0
        mov byte[rdi + 64], 1
        pop rbp
        ret
Z80Frame:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov r14, rdi
        lea r15, [rdi + 60]
        lea r11, [rdi + 32]
        lea rax, [rdi + 20]
        mov qword[rbp - 48], rax
        lea r10, [rdi + 26]
        lea rax, [rdi + 21]
        mov qword[rbp - 56], rax
        lea rax, [rdi + 24]
        mov qword[rbp - 72], rax
        lea rax, [rdi + 22]
        mov qword[rbp - 64], rax
        lea rax, [rdi + 23]
        mov qword[rbp - 80], rax
        lea r9, [rdi + 34]
        mov r12d, dword[rdi + 60]
        pcmpeqd xmm1, xmm1
        mov qword[rbp - 88], r9
e80_LBB2_1:
        test r12d, r12d
        jle e80_LBB2_2077
        cmp byte[r14 + 49], 0
        je e80_LBB2_8
        lea eax, [r12 - 4]
        mov dword[r14 + 60], eax
        movzx eax, word[r14 + 36]
        mov ecx, eax
        and ecx, 128
        inc eax
        and eax, 127
        or eax, ecx
        mov word[r14 + 36], ax
        jmp e80_LBB2_4
e80_LBB2_8:
        mov rax, qword[r14 + 8]
        movzx ebx, word[r14 + 32]
        mov r13, rax
        movzx r8d, byte[rax + rbx]
        lea eax, [rbx + 1]
        movzx esi, word[r14 + 36]
        mov r9d, esi
        and r9d, 128
        lea ecx, [rsi + 1]
        and ecx, 127
        or ecx, r9d
        mov edi, eax
        shr edi, 8
        mov word[r14 + 32], ax
        mov word[r14 + 36], cx
        cmp r8d, 255
        je e80_LBB2_587
        movzx edx, ax
        cmp r8d, 1
        je e80_LBB2_352
        cmp r8d, 2
        je e80_LBB2_767
        cmp r8d, 3
        je e80_LBB2_366
        cmp r8d, 4
        je e80_LBB2_353
        cmp r8d, 5
        je e80_LBB2_374
        cmp r8d, 6
        je e80_LBB2_362
        cmp r8d, 7
        je e80_LBB2_1178
        cmp r8d, 8
        je e80_LBB2_1154
        cmp r8d, 9
        je e80_LBB2_381
        cmp r8d, 10
        je e80_LBB2_1176
        cmp r8d, 11
        je e80_LBB2_1195
        cmp r8d, 12
        je e80_LBB2_1206
        cmp r8d, 13
        je e80_LBB2_1153
        cmp r8d, 14
        je e80_LBB2_1185
        cmp r8d, 15
        je e80_LBB2_354
        cmp r8d, 16
        je e80_LBB2_356
        cmp r8d, 17
        je e80_LBB2_1149
        cmp r8d, 18
        je e80_LBB2_359
        cmp r8d, 19
        je e80_LBB2_1203
        cmp r8d, 20
        je e80_LBB2_482
        cmp r8d, 21
        je e80_LBB2_1162
        cmp r8d, 22
        je e80_LBB2_361
        cmp r8d, 23
        je e80_LBB2_643
        cmp r8d, 24
        je e80_LBB2_1137
        cmp r8d, 25
        je e80_LBB2_622
        cmp r8d, 26
        je e80_LBB2_1197
        cmp r8d, 27
        je e80_LBB2_411
        cmp r8d, 28
        je e80_LBB2_435
        cmp r8d, 29
        je e80_LBB2_1182
        cmp r8d, 30
        je e80_LBB2_765
        cmp r8d, 31
        je e80_LBB2_382
        cmp r8d, 32
        je e80_LBB2_363
        cmp r8d, 33
        je e80_LBB2_360
        cmp r8d, 34
        je e80_LBB2_384
        cmp r8d, 35
        je e80_LBB2_364
        cmp r8d, 36
        je e80_LBB2_1171
        cmp r8d, 37
        je e80_LBB2_1187
        cmp r8d, 38
        je e80_LBB2_1192
        cmp r8d, 39
        je e80_LBB2_624
        cmp r8d, 40
        je e80_LBB2_436
        cmp r8d, 41
        je e80_LBB2_769
        cmp r8d, 42
        je e80_LBB2_1165
        cmp r8d, 43
        je e80_LBB2_414
        cmp r8d, 44
        je e80_LBB2_412
        cmp r8d, 45
        je e80_LBB2_369
        cmp r8d, 46
        je e80_LBB2_368
        cmp r8d, 47
        je e80_LBB2_1175
        cmp r8d, 48
        je e80_LBB2_370
        cmp r8d, 49
        je e80_LBB2_1105
        cmp r8d, 50
        je e80_LBB2_429
        cmp r8d, 51
        je e80_LBB2_586
        cmp r8d, 52
        je e80_LBB2_372
        cmp r8d, 53
        je e80_LBB2_1118
        cmp r8d, 54
        je e80_LBB2_1112
        cmp r8d, 55
        je e80_LBB2_1142
        cmp r8d, 56
        je e80_LBB2_1136
        cmp r8d, 57
        je e80_LBB2_822
        cmp r8d, 58
        je e80_LBB2_627
        cmp r8d, 59
        je e80_LBB2_1134
        cmp r8d, 60
        je e80_LBB2_1133
        cmp r8d, 61
        je e80_LBB2_373
        cmp r8d, 62
        je e80_LBB2_1161
        cmp r8d, 63
        je e80_LBB2_1148
        cmp r8d, 64
        je e80_LBB2_1159
        cmp r8d, 65
        je e80_LBB2_426
        cmp r8d, 66
        je e80_LBB2_365
        cmp r8d, 67
        je e80_LBB2_1155
        cmp r8d, 68
        je e80_LBB2_1163
        cmp r8d, 69
        je e80_LBB2_397
        cmp r8d, 70
        je e80_LBB2_619
        cmp r8d, 71
        je e80_LBB2_383
        cmp r8d, 72
        je e80_LBB2_402
        cmp r8d, 73
        je e80_LBB2_1159
        cmp r8d, 74
        je e80_LBB2_378
        cmp r8d, 75
        je e80_LBB2_367
        cmp r8d, 76
        je e80_LBB2_389
        cmp r8d, 77
        je e80_LBB2_1151
        cmp r8d, 78
        je e80_LBB2_427
        cmp r8d, 79
        je e80_LBB2_491
        cmp r8d, 80
        je e80_LBB2_375
        cmp r8d, 81
        je e80_LBB2_825
        cmp r8d, 82
        je e80_LBB2_1159
        cmp r8d, 83
        je e80_LBB2_1138
        cmp r8d, 84
        je e80_LBB2_770
        cmp r8d, 85
        je e80_LBB2_438
        cmp r8d, 86
        je e80_LBB2_399
        cmp r8d, 87
        je e80_LBB2_421
        cmp r8d, 88
        je e80_LBB2_406
        cmp r8d, 89
        je e80_LBB2_371
        cmp r8d, 90
        je e80_LBB2_1180
        cmp r8d, 91
        je e80_LBB2_1159
        cmp r8d, 92
        je e80_LBB2_1177
        cmp r8d, 93
        je e80_LBB2_1140
        cmp r8d, 94
        je e80_LBB2_437
        cmp r8d, 95
        je e80_LBB2_403
        cmp r8d, 96
        je e80_LBB2_413
        cmp r8d, 97
        je e80_LBB2_1173
        cmp r8d, 98
        je e80_LBB2_379
        cmp r8d, 99
        je e80_LBB2_415
        cmp r8d, 100
        je e80_LBB2_1159
        cmp r8d, 101
        je e80_LBB2_1109
        cmp r8d, 102
        je e80_LBB2_633
        cmp r8d, 103
        je e80_LBB2_423
        cmp r8d, 104
        je e80_LBB2_439
        cmp r8d, 105
        je e80_LBB2_634
        cmp r8d, 106
        je e80_LBB2_391
        cmp r8d, 107
        je e80_LBB2_470
        cmp r8d, 108
        je e80_LBB2_392
        cmp r8d, 109
        je e80_LBB2_1159
        cmp r8d, 110
        je e80_LBB2_812
        cmp r8d, 111
        je e80_LBB2_772
        cmp r8d, 112
        je e80_LBB2_441
        cmp r8d, 113
        je e80_LBB2_1091
        cmp r8d, 114
        je e80_LBB2_1131
        cmp r8d, 115
        je e80_LBB2_1166
        cmp r8d, 116
        je e80_LBB2_467
        cmp r8d, 117
        je e80_LBB2_395
        cmp r8d, 118
        je e80_LBB2_405
        cmp r8d, 119
        je e80_LBB2_817
        cmp r8d, 120
        je e80_LBB2_473
        cmp r8d, 121
        je e80_LBB2_1122
        cmp r8d, 122
        je e80_LBB2_1143
        cmp r8d, 123
        je e80_LBB2_380
        cmp r8d, 124
        je e80_LBB2_376
        cmp r8d, 125
        je e80_LBB2_474
        cmp r8d, 126
        je e80_LBB2_596
        cmp r8d, 127
        je e80_LBB2_1159
        cmp r8d, 128
        je e80_LBB2_615
        cmp r8d, 129
        je e80_LBB2_774
        cmp r8d, 130
        je e80_LBB2_637
        cmp r8d, 131
        je e80_LBB2_826
        cmp r8d, 132
        je e80_LBB2_377
        cmp r8d, 133
        je e80_LBB2_398
        cmp r8d, 134
        je e80_LBB2_604
        cmp r8d, 135
        je e80_LBB2_417
        cmp r8d, 136
        je e80_LBB2_783
        cmp r8d, 137
        je e80_LBB2_785
        cmp r8d, 138
        je e80_LBB2_585
        cmp r8d, 139
        je e80_LBB2_801
        cmp r8d, 140
        je e80_LBB2_780
        cmp r8d, 141
        je e80_LBB2_440
        cmp r8d, 142
        je e80_LBB2_444
        cmp r8d, 143
        je e80_LBB2_784
        cmp r8d, 144
        je e80_LBB2_814
        cmp r8d, 145
        je e80_LBB2_394
        cmp r8d, 146
        je e80_LBB2_404
        cmp r8d, 147
        je e80_LBB2_443
        cmp r8d, 148
        je e80_LBB2_450
        cmp r8d, 149
        je e80_LBB2_410
        cmp r8d, 150
        je e80_LBB2_419
        cmp r8d, 151
        je e80_LBB2_1097
        cmp r8d, 152
        je e80_LBB2_1099
        cmp r8d, 153
        je e80_LBB2_434
        cmp r8d, 154
        je e80_LBB2_1104
        cmp r8d, 155
        je e80_LBB2_1116
        cmp r8d, 156
        je e80_LBB2_1145
        cmp r8d, 157
        je e80_LBB2_645
        cmp r8d, 158
        je e80_LBB2_1135
        cmp r8d, 159
        je e80_LBB2_418
        cmp r8d, 160
        je e80_LBB2_1110
        cmp r8d, 161
        je e80_LBB2_651
        cmp r8d, 162
        je e80_LBB2_424
        cmp r8d, 163
        je e80_LBB2_644
        cmp r8d, 164
        je e80_LBB2_409
        cmp r8d, 165
        je e80_LBB2_1125
        cmp r8d, 166
        je e80_LBB2_1129
        cmp r8d, 167
        je e80_LBB2_428
        cmp r8d, 168
        je e80_LBB2_1093
        cmp r8d, 169
        je e80_LBB2_779
        cmp r8d, 170
        je e80_LBB2_775
        cmp r8d, 171
        je e80_LBB2_401
        cmp r8d, 172
        je e80_LBB2_408
        cmp r8d, 173
        je e80_LBB2_597
        cmp r8d, 174
        je e80_LBB2_606
        cmp r8d, 175
        je e80_LBB2_446
        cmp r8d, 176
        je e80_LBB2_416
        cmp r8d, 177
        je e80_LBB2_1100
        cmp r8d, 178
        je e80_LBB2_422
        cmp r8d, 179
        je e80_LBB2_654
        cmp r8d, 180
        je e80_LBB2_458
        cmp r8d, 181
        je e80_LBB2_1096
        cmp r8d, 182
        je e80_LBB2_1089
        cmp r8d, 183
        je e80_LBB2_820
        cmp r8d, 184
        je e80_LBB2_447
        cmp r8d, 185
        je e80_LBB2_420
        cmp r8d, 186
        je e80_LBB2_471
        cmp r8d, 187
        je e80_LBB2_1106
        cmp r8d, 188
        je e80_LBB2_480
        cmp r8d, 189
        je e80_LBB2_445
        cmp r8d, 190
        je e80_LBB2_659
        cmp r8d, 191
        je e80_LBB2_617
        cmp r8d, 192
        je e80_LBB2_639
        cmp r8d, 193
        je e80_LBB2_660
        cmp r8d, 194
        je e80_LBB2_656
        cmp r8d, 195
        je e80_LBB2_616
        cmp r8d, 196
        je e80_LBB2_793
        cmp r8d, 197
        je e80_LBB2_592
        cmp r8d, 198
        je e80_LBB2_788
        cmp r8d, 199
        je e80_LBB2_453
        cmp r8d, 200
        je e80_LBB2_821
        cmp r8d, 201
        je e80_LBB2_811
        cmp r8d, 202
        je e80_LBB2_449
        movzx r9d, r9w
        cmp r8d, 203
        je e80_LBB2_830
        cmp r8d, 204
        je e80_LBB2_1098
        cmp r8d, 205
        je e80_LBB2_599
        cmp r8d, 206
        je e80_LBB2_607
        cmp r8d, 207
        je e80_LBB2_580
        cmp r8d, 208
        je e80_LBB2_452
        cmp r8d, 209
        je e80_LBB2_1087
        cmp r8d, 210
        je e80_LBB2_771
        cmp r8d, 211
        je e80_LBB2_483
        cmp r8d, 212
        je e80_LBB2_433
        cmp r8d, 213
        je e80_LBB2_789
        cmp r8d, 214
        je e80_LBB2_652
        cmp r8d, 215
        je e80_LBB2_610
        cmp r8d, 216
        je e80_LBB2_786
        cmp r8d, 217
        je e80_LBB2_804
        cmp r8d, 218
        je e80_LBB2_448
        cmp r8d, 219
        je e80_LBB2_466
        cmp r8d, 220
        je e80_LBB2_460
        cmp r8d, 221
        je e80_LBB2_264
        cmp r8d, 222
        je e80_LBB2_487
        cmp r8d, 223
        je e80_LBB2_760
        cmp r8d, 224
        je e80_LBB2_646
        cmp r8d, 225
        je e80_LBB2_759
        cmp r8d, 226
        je e80_LBB2_800
        cmp r8d, 227
        je e80_LBB2_795
        cmp r8d, 228
        je e80_LBB2_472
        cmp r8d, 229
        je e80_LBB2_805
        cmp r8d, 230
        je e80_LBB2_626
        cmp r8d, 231
        je e80_LBB2_628
        cmp r8d, 232
        je e80_LBB2_794
        cmp r8d, 233
        je e80_LBB2_778
        cmp r8d, 234
        je e80_LBB2_662
        cmp r8d, 235
        je e80_LBB2_655
        cmp r8d, 236
        je e80_LBB2_787
        cmp r8d, 237
        je e80_LBB2_668
        cmp r8d, 238
        je e80_LBB2_647
        cmp r8d, 239
        je e80_LBB2_475
        cmp r8d, 240
        je e80_LBB2_635
        cmp r8d, 241
        je e80_LBB2_486
        cmp r8d, 242
        je e80_LBB2_663
        cmp r8d, 243
        je e80_LBB2_618
        cmp r8d, 244
        je e80_LBB2_598
        cmp r8d, 245
        je e80_LBB2_750
        cmp r8d, 246
        je e80_LBB2_621
        cmp r8d, 247
        je e80_LBB2_754
        cmp r8d, 248
        je e80_LBB2_641
        cmp r8d, 249
        je e80_LBB2_667
        cmp r8d, 250
        je e80_LBB2_657
        cmp r8d, 251
        je e80_LBB2_609
        cmp r8d, 252
        je e80_LBB2_640
        cmp r8d, 253
        je e80_LBB2_264
        cmp r8d, 254
        jne e80_LBB2_1159
        movzx eax, byte[r13 + rdx]
        add ebx, 2
        mov word[r11], bx
        mov rcx, qword[rbp - 56]
        movzx edx, byte[rcx]
        mov ecx, edx
        sub ecx, eax
        shr edx, 3
        and edx, -15
        mov esi, eax
        shr esi, 2
        and esi, -30
        or esi, edx
        mov edi, ecx
        shr edi, 1
        and edi, 68
        or edi, esi
        xor edx, edx
        test cx, -257
        sete dl
        shl edx, 6
        or edx, 2
        bt ecx, 8
        push 3
        pop rsi
        cmovb edx, esi
        mov esi, edi
        and esi, 7
        lea r8, [halfcarry_sub_table]
        movzx esi, byte[rsi + r8]
        shr edi, 4
        lea r8, [overflow_sub_table]
        movzx edi, byte[rdi + r8]
        and eax, 40
        or eax, esi
        and ecx, 128
        or ecx, edi
        or ecx, eax
        or ecx, edx
        mov rax, qword[rbp - 48]
        mov byte[rax], cl
        jmp e80_LBB2_1202
e80_LBB2_264:
        add esi, 2
        and esi, 127
        or esi, r9d
        mov word[r14 + 36], si
        lea edi, [rbx + 2]
        movzx esi, di
        cmp r8b, -35
        jne e80_LBB2_493
        mov dword[r14 + 16], 1
        movzx edx, byte[r13 + rdx]
        mov word[r14 + 32], di
        cmp edx, 249
        mov r9, qword[rbp - 88]
        je e80_LBB2_1625
        cmp edx, 25
        je e80_LBB2_1616
        cmp edx, 33
        je e80_LBB2_1335
        cmp edx, 34
        je e80_LBB2_1338
        cmp edx, 35
        je e80_LBB2_1409
        cmp edx, 36
        je e80_LBB2_1413
        cmp edx, 37
        je e80_LBB2_1360
        cmp edx, 38
        je e80_LBB2_1345
        cmp edx, 41
        je e80_LBB2_1699
        cmp edx, 42
        je e80_LBB2_1351
        cmp edx, 43
        je e80_LBB2_1479
        cmp edx, 44
        je e80_LBB2_1375
        cmp edx, 45
        je e80_LBB2_1688
        cmp edx, 46
        je e80_LBB2_1685
        cmp edx, 52
        je e80_LBB2_1673
        cmp edx, 53
        je e80_LBB2_1361
        cmp edx, 54
        je e80_LBB2_1347
        cmp edx, 57
        je e80_LBB2_1386
        cmp edx, 68
        je e80_LBB2_1702
        cmp edx, 69
        je e80_LBB2_1397
        cmp edx, 70
        je e80_LBB2_1357
        cmp edx, 76
        je e80_LBB2_1489
        cmp edx, 77
        je e80_LBB2_1436
        cmp edx, 78
        je e80_LBB2_1455
        cmp edx, 84
        je e80_LBB2_1490
        cmp edx, 85
        je e80_LBB2_1483
        cmp edx, 86
        je e80_LBB2_1433
        cmp edx, 92
        je e80_LBB2_1647
        cmp edx, 93
        je e80_LBB2_1407
        cmp edx, 94
        je e80_LBB2_1642
        cmp edx, 96
        je e80_LBB2_1373
        cmp edx, 97
        je e80_LBB2_1679
        cmp edx, 98
        je e80_LBB2_1671
        cmp edx, 99
        je e80_LBB2_1369
        cmp edx, 100
        je e80_LBB2_1217
        cmp edx, 101
        je e80_LBB2_1695
        cmp edx, 102
        je e80_LBB2_1354
        cmp edx, 103
        je e80_LBB2_1416
        cmp edx, 104
        je e80_LBB2_1405
        cmp edx, 105
        je e80_LBB2_1371
        cmp edx, 106
        je e80_LBB2_1681
        cmp edx, 107
        je e80_LBB2_1614
        cmp edx, 108
        je e80_LBB2_1399
        cmp edx, 109
        je e80_LBB2_1217
        cmp edx, 110
        je e80_LBB2_1648
        cmp edx, 111
        je e80_LBB2_1477
        cmp edx, 112
        je e80_LBB2_1429
        cmp edx, 113
        je e80_LBB2_1629
        cmp edx, 114
        je e80_LBB2_1663
        cmp edx, 115
        je e80_LBB2_1365
        cmp edx, 116
        je e80_LBB2_1381
        cmp edx, 117
        je e80_LBB2_1377
        cmp edx, 119
        je e80_LBB2_1390
        cmp edx, 124
        je e80_LBB2_1403
        cmp edx, 125
        je e80_LBB2_1611
        cmp edx, 126
        je e80_LBB2_1472
        cmp edx, 132
        je e80_LBB2_1609
        cmp edx, 133
        je e80_LBB2_1660
        cmp edx, 134
        je e80_LBB2_1657
        cmp edx, 140
        je e80_LBB2_1388
        cmp edx, 141
        je e80_LBB2_1667
        cmp edx, 142
        je e80_LBB2_1443
        cmp edx, 148
        je e80_LBB2_1446
        cmp edx, 149
        je e80_LBB2_1653
        cmp edx, 150
        je e80_LBB2_1622
        cmp edx, 156
        je e80_LBB2_1495
        cmp edx, 157
        je e80_LBB2_1481
        cmp edx, 158
        je e80_LBB2_1637
        cmp edx, 164
        je e80_LBB2_1599
        cmp edx, 165
        je e80_LBB2_1475
        cmp edx, 166
        je e80_LBB2_1394
        cmp edx, 172
        je e80_LBB2_1451
        cmp edx, 173
        je e80_LBB2_1401
        cmp edx, 174
        je e80_LBB2_1498
        cmp edx, 180
        je e80_LBB2_1438
        cmp edx, 181
        je e80_LBB2_1411
        cmp edx, 182
        je e80_LBB2_1602
        cmp edx, 188
        je e80_LBB2_1441
        cmp edx, 189
        je e80_LBB2_1606
        cmp edx, 190
        je e80_LBB2_1468
        cmp edx, 203
        je e80_LBB2_1501
        cmp edx, 225
        je e80_LBB2_1484
        cmp edx, 227
        je e80_LBB2_1418
        cmp edx, 229
        je e80_LBB2_1458
        cmp edx, 233
        je e80_LBB2_1448
        cmp edx, 9
        jne e80_LBB2_1471
        movzx ecx, word[r14 + 28]
        movzx edx, word[r14 + 22]
        jmp e80_LBB2_1617
e80_LBB2_352:
        movzx eax, byte[r13 + rdx]
        lea ecx, [rbx + 2]
        mov word[r11], cx
        movzx ecx, cx
        add ebx, 3
        movzx ecx, byte[r13 + rcx]
        mov word[r11], bx
        shl ecx, 8
        or ecx, eax
        mov rax, qword[rbp - 64]
        jmp e80_LBB2_1150
e80_LBB2_353:
        mov rdx, qword[rbp - 80]
        jmp e80_LBB2_1207
e80_LBB2_354:
        mov rdi, qword[rbp - 48]
        mov al, byte[rdi]
        and al, -60
        mov rsi, qword[rbp - 56]
        mov cl, byte[rsi]
        mov edx, ecx
        and dl, 1
        or dl, al
        ror cl, 1
        mov byte[rsi], cl
        and cl, 40
        jmp e80_LBB2_355
e80_LBB2_356:
        mov rax, qword[rbp - 80]
        dec byte[rax]
        je e80_LBB2_1211
        movsx eax, byte[r13 + rdx]
        add eax, ebx
        add eax, 2
        mov word[r11], ax
        jmp e80_LBB2_358
e80_LBB2_359:
        mov rax, qword[rbp - 72]
        jmp e80_LBB2_768
e80_LBB2_360:
        movzx eax, byte[r13 + rdx]
        lea ecx, [rbx + 2]
        mov word[r11], cx
        movzx ecx, cx
        add ebx, 3
        movzx ecx, byte[r13 + rcx]
        mov word[r11], bx
        shl ecx, 8
        or ecx, eax
        mov word[r10], cx
        jmp e80_LBB2_666
e80_LBB2_361:
        add ebx, 2
        mov word[r14 + 32], bx
        mov al, byte[r13 + rdx]
        jmp e80_LBB2_400
e80_LBB2_362:
        add ebx, 2
        mov word[r11], bx
        mov al, byte[r13 + rdx]
        jmp e80_LBB2_620
e80_LBB2_363:
        mov rax, qword[rbp - 48]
        test byte[rax], 64
        jne e80_LBB2_650
        jmp e80_LBB2_1137
e80_LBB2_364:
        inc word[r10]
        jmp e80_LBB2_1205
e80_LBB2_365:
        mov al, byte[r14 + 25]
        jmp e80_LBB2_1164
e80_LBB2_366:
        mov rax, qword[rbp - 64]
        jmp e80_LBB2_1204
e80_LBB2_367:
        mov rax, qword[rbp - 72]
        jmp e80_LBB2_492
e80_LBB2_368:
        add ebx, 2
        mov word[r11], bx
        mov al, byte[r13 + rdx]
        jmp e80_LBB2_813
e80_LBB2_369:
        mov rdi, qword[rbp - 48]
        mov al, byte[rdi]
        and al, 1
        mov cl, byte[r10]
        test cl, 15
        sete dl
        shl dl, 4
        or dl, al
        or dl, 2
        mov byte[rdi], dl
        dec cl
        mov byte[r10], cl
        jmp e80_LBB2_1184
e80_LBB2_370:
        mov rax, qword[rbp - 48]
        test byte[rax], 1
        jne e80_LBB2_650
        jmp e80_LBB2_1137
e80_LBB2_371:
        mov rax, qword[rbp - 64]
        jmp e80_LBB2_407
e80_LBB2_372:
        movzx eax, word[r10]
        mov cl, byte[r13 + rax]
        inc cl
        sete dl
        mov r9, qword[rbp - 48]
        mov sil, byte[r9]
        and sil, 1
        cmp cl, -128
        sete dil
        shl dil, 2
        test cl, 15
        sete r8b
        shl r8b, 4
        shl dl, 6
        or dl, dil
        or dl, r8b
        movzx edi, cl
        lea r8, [sz53_table]
        or sil, byte[rdi + r8]
        or sil, dl
        mov byte[r9], sil
        jmp e80_LBB2_1119
e80_LBB2_373:
        mov rdi, qword[rbp - 48]
        mov al, byte[rdi]
        and al, 1
        mov rsi, qword[rbp - 56]
        jmp e80_LBB2_1183
e80_LBB2_374:
        mov rdi, qword[rbp - 48]
        mov al, byte[rdi]
        and al, 1
        mov rsi, qword[rbp - 80]
        jmp e80_LBB2_1183
e80_LBB2_375:
        mov al, byte[r14 + 23]
        jmp e80_LBB2_1139
e80_LBB2_376:
        mov al, byte[r14 + 27]
        jmp e80_LBB2_1144
e80_LBB2_377:
        movzx ecx, byte[r14 + 21]
        movzx edx, byte[r14 + 27]
        jmp e80_LBB2_638
e80_LBB2_378:
        mov al, byte[r14 + 25]
        jmp e80_LBB2_390
e80_LBB2_379:
        mov al, byte[r14 + 25]
        jmp e80_LBB2_1174
e80_LBB2_380:
        mov rax, qword[rbp - 72]
        jmp e80_LBB2_1123
e80_LBB2_381:
        movzx ecx, word[r10]
        mov rax, qword[rbp - 64]
        jmp e80_LBB2_623
e80_LBB2_382:
        mov rdi, qword[rbp - 56]
        mov al, byte[rdi]
        mov r8, qword[rbp - 48]
        mov cl, byte[r8]
        mov edx, eax
        shr dl, 1
        mov esi, ecx
        shl sil, 7
        or sil, dl
        mov byte[rdi], sil
        and cl, -60
        and sil, 40
        and al, 1
        or al, cl
        or al, sil
        jmp e80_LBB2_490
e80_LBB2_383:
        mov rax, qword[rbp - 56]
        jmp e80_LBB2_1156
e80_LBB2_384:
        movzx edx, byte[r13 + rdx]
        lea eax, [rbx + 2]
        mov word[r11], ax
        movzx eax, ax
        movzx esi, byte[r13 + rax]
        add ebx, 3
        mov word[r11], bx
        movzx eax, word[r10]
        mov ecx, esi
        shl ecx, 8
        or rcx, rdx
        cmp esi, 64
        jb e80_LBB2_386
        mov byte[r13 + rcx], al
e80_LBB2_386:
        inc ecx
        cmp cx, 16384
        jb e80_LBB2_388
        shr eax, 8
        mov rdx, qword[r14 + 8]
        movzx ecx, cx
        mov byte[rdx + rcx], al
e80_LBB2_388:
        add dword[r15], -16
        jmp e80_LBB2_4
e80_LBB2_389:
        mov al, byte[r14 + 27]
e80_LBB2_390:
        mov byte[r14 + 22], al
        jmp e80_LBB2_1190
e80_LBB2_391:
        mov al, byte[r14 + 25]
        jmp e80_LBB2_393
e80_LBB2_392:
        mov al, byte[r14 + 27]
e80_LBB2_393:
        mov byte[r14 + 26], al
        jmp e80_LBB2_1190
e80_LBB2_394:
        mov rsi, qword[rbp - 56]
        movzx edx, byte[rsi]
        mov rax, qword[rbp - 64]
        jmp e80_LBB2_815
e80_LBB2_395:
        movzx ecx, word[r10]
        mov eax, r12d
        cmp rcx, 16384
        jb e80_LBB2_1170
        mov byte[r13 + rcx], cl
        jmp e80_LBB2_1169
e80_LBB2_397:
        mov al, byte[r10]
        jmp e80_LBB2_1157
e80_LBB2_398:
        mov rsi, qword[rbp - 56]
        movzx ecx, byte[rsi]
        movzx edx, byte[r10]
        jmp e80_LBB2_828
e80_LBB2_399:
        movzx eax, word[r14 + 26]
        mov al, byte[r13 + rax]
e80_LBB2_400:
        mov byte[r14 + 25], al
        jmp e80_LBB2_1194
e80_LBB2_401:
        mov rcx, qword[rbp - 56]
        mov al, byte[rcx]
        mov rdx, qword[rbp - 72]
        jmp e80_LBB2_1094
e80_LBB2_402:
        mov rax, qword[rbp - 80]
        jmp e80_LBB2_492
e80_LBB2_403:
        mov rax, qword[rbp - 56]
        jmp e80_LBB2_407
e80_LBB2_404:
        movzx edx, byte[r14 + 21]
        movzx eax, byte[r14 + 25]
        jmp e80_LBB2_451
e80_LBB2_405:
        mov byte[r14 + 49], 1
        jmp e80_LBB2_1190
e80_LBB2_406:
        mov rax, qword[rbp - 80]
e80_LBB2_407:
        mov al, byte[rax]
        jmp e80_LBB2_1141
e80_LBB2_408:
        mov al, byte[r14 + 21]
        xor al, byte[r14 + 27]
        jmp e80_LBB2_776
e80_LBB2_409:
        movzx eax, byte[r14 + 27]
        jmp e80_LBB2_425
e80_LBB2_410:
        mov rsi, qword[rbp - 56]
        movzx edx, byte[rsi]
        movzx eax, byte[r10]
        jmp e80_LBB2_816
e80_LBB2_411:
        mov rax, qword[rbp - 72]
        jmp e80_LBB2_1196
e80_LBB2_412:
        mov al, byte[r10]
        inc al
        sete cl
        mov byte[r10], al
        jmp e80_LBB2_1208
e80_LBB2_413:
        mov al, byte[r14 + 23]
        jmp e80_LBB2_1174
e80_LBB2_414:
        dec word[r10]
        jmp e80_LBB2_1205
e80_LBB2_415:
        mov al, byte[r14 + 24]
        jmp e80_LBB2_1174
e80_LBB2_416:
        mov rcx, qword[rbp - 56]
        mov al, byte[rcx]
        mov rdx, qword[rbp - 80]
        jmp e80_LBB2_1101
e80_LBB2_417:
        mov r8, qword[rbp - 56]
        movzx eax, byte[r8]
        lea ecx, [rax + rax]
        mov edx, eax
        and edx, -120
        mov esi, edx
        shr esi, 3
        shr edx, 2
        mov edi, eax
        and edi, 68
        or edi, edx
        or edi, esi
        mov byte[r8], cl
        shr al, 7
        mov edx, edi
        and edx, 7
        lea rsi, [halfcarry_add_table]
        or al, byte[rdx + rsi]
        shr edi, 4
        lea rdx, [overflow_add_table]
        or al, byte[rdi + rdx]
        movzx ecx, cl
        lea rdx, [sz53_table]
        or al, byte[rcx + rdx]
        mov rcx, qword[rbp - 48]
        mov byte[rcx], al
        jmp e80_LBB2_1159
e80_LBB2_418:
        mov rsi, qword[rbp - 56]
        movzx eax, byte[rsi]
        mov r8, qword[rbp - 48]
        movzx ecx, byte[r8]
        and ecx, 1
        neg ecx
        and eax, -120
        mov edx, eax
        shr edx, 3
        shr eax, 2
        or eax, edx
        mov byte[rsi], cl
        movzx edx, cl
        and ecx, 68
        or ecx, eax
        mov eax, ecx
        and eax, 7
        lea rsi, [halfcarry_sub_table]
        mov al, byte[rax + rsi]
        shr ecx, 4
        mov esi, edx
        lea rdi, [overflow_sub_table]
        or al, byte[rcx + rdi]
        and sil, 1
        or al, sil
        lea rcx, [sz53_table]
        or al, byte[rdx + rcx]
        jmp e80_LBB2_489
e80_LBB2_419:
        movzx eax, word[r10]
        movzx eax, byte[r13 + rax]
        jmp e80_LBB2_653
e80_LBB2_420:
        mov rax, qword[rbp - 56]
        movzx edx, byte[rax]
        mov rax, qword[rbp - 64]
        jmp e80_LBB2_1107
e80_LBB2_421:
        mov al, byte[r14 + 21]
        jmp e80_LBB2_1139
e80_LBB2_422:
        mov al, byte[r14 + 21]
        or al, byte[r14 + 25]
        jmp e80_LBB2_459
e80_LBB2_423:
        mov al, byte[r14 + 21]
        jmp e80_LBB2_1174
e80_LBB2_424:
        movzx eax, byte[r14 + 25]
e80_LBB2_425:
        movzx ecx, byte[r14 + 21]
        and ecx, eax
        mov byte[r14 + 21], cl
        lea rax, [sz53p_table]
        mov al, byte[rcx + rax]
        or al, 16
        jmp e80_LBB2_1189
e80_LBB2_426:
        mov rax, qword[rbp - 64]
        jmp e80_LBB2_1156
e80_LBB2_427:
        movzx eax, word[r10]
        mov al, byte[r13 + rax]
        jmp e80_LBB2_1186
e80_LBB2_428:
        mov rax, qword[rbp - 56]
        movzx eax, byte[rax]
        lea rcx, [sz53p_table]
        mov al, byte[rax + rcx]
        jmp e80_LBB2_1127
e80_LBB2_429:
        movzx eax, byte[r13 + rdx]
        lea ecx, [rbx + 2]
        mov word[r11], cx
        movzx ecx, cx
        movzx ecx, byte[r13 + rcx]
        add ebx, 3
        mov word[r11], bx
        mov edx, r12d
        cmp rcx, 64
        jb e80_LBB2_431
        shl ecx, 8
        mov rdx, qword[rbp - 56]
        mov dl, byte[rdx]
        add r13, rcx
        mov byte[rax + r13], dl
        mov edx, dword[r15]
e80_LBB2_431:
        add edx, -13
        jmp e80_LBB2_432
e80_LBB2_433:
        mov rax, qword[rbp - 48]
        test byte[rax], 1
        je e80_LBB2_599
        jmp e80_LBB2_658
e80_LBB2_434:
        mov rdi, qword[rbp - 56]
        movzx edx, byte[rdi]
        mov rax, qword[rbp - 64]
        jmp e80_LBB2_1117
e80_LBB2_435:
        mov rdx, qword[rbp - 72]
        jmp e80_LBB2_1207
e80_LBB2_436:
        mov rax, qword[rbp - 48]
        test byte[rax], 64
        je e80_LBB2_650
        jmp e80_LBB2_1137
e80_LBB2_437:
        movzx eax, word[r10]
        mov al, byte[r13 + rax]
        jmp e80_LBB2_766
e80_LBB2_438:
        mov al, byte[r14 + 26]
        jmp e80_LBB2_1139
e80_LBB2_439:
        mov rax, qword[rbp - 80]
        jmp e80_LBB2_773
e80_LBB2_440:
        mov rdi, qword[rbp - 56]
        movzx edx, byte[rdi]
        movzx eax, byte[r10]
        jmp e80_LBB2_803
e80_LBB2_441:
        movzx ecx, word[r10]
        mov eax, r12d
        cmp rcx, 16384
        jb e80_LBB2_1170
        mov rax, qword[rbp - 80]
        jmp e80_LBB2_1168
e80_LBB2_443:
        mov rsi, qword[rbp - 56]
        movzx edx, byte[rsi]
        mov rax, qword[rbp - 72]
        jmp e80_LBB2_815
e80_LBB2_444:
        movzx eax, word[r10]
        movzx eax, byte[r13 + rax]
        jmp e80_LBB2_608
e80_LBB2_445:
        mov rax, qword[rbp - 56]
        movzx edx, byte[rax]
        movzx ecx, byte[r10]
        jmp e80_LBB2_1108
e80_LBB2_446:
        mov rax, qword[rbp - 56]
        mov byte[rax], 0
        mov al, byte[sz53p_table]
        jmp e80_LBB2_1128
e80_LBB2_447:
        mov rax, qword[rbp - 56]
        movzx edx, byte[rax]
        mov rax, qword[rbp - 80]
        jmp e80_LBB2_1107
e80_LBB2_448:
        mov rax, qword[rbp - 48]
        test byte[rax], 1
        je e80_LBB2_658
        jmp e80_LBB2_664
e80_LBB2_449:
        mov rax, qword[rbp - 48]
        test byte[rax], 64
        je e80_LBB2_658
        jmp e80_LBB2_664
e80_LBB2_450:
        movzx edx, byte[r14 + 21]
        movzx eax, byte[r14 + 27]
e80_LBB2_451:
        mov ecx, edx
        sub ecx, eax
        jmp e80_LBB2_1147
e80_LBB2_452:
        mov rax, qword[rbp - 48]
        test byte[rax], 1
        je e80_LBB2_636
        jmp e80_LBB2_642
e80_LBB2_453:
        mov r9, qword[rbp - 88]
        movzx eax, word[r9]
        dec eax
        mov word[r9], ax
        cmp ax, 16384
        jb e80_LBB2_455
        movzx eax, ax
        mov byte[r13 + rax], dil
        movzx eax, word[r9]
e80_LBB2_455:
        dec eax
        mov word[r9], ax
        cmp ax, 16384
        jb e80_LBB2_457
        mov cl, byte[r14 + 32]
        mov rdx, qword[r14 + 8]
        movzx eax, ax
        mov byte[rdx + rax], cl
e80_LBB2_457:
        and word[r11], 0
        jmp e80_LBB2_810
e80_LBB2_458:
        mov al, byte[r14 + 21]
        or al, byte[r14 + 27]
e80_LBB2_459:
        movzx eax, al
        mov byte[r14 + 21], al
        jmp e80_LBB2_777
e80_LBB2_460:
        mov rax, qword[rbp - 48]
        test byte[rax], 1
        je e80_LBB2_658
        movzx eax, byte[r13 + rdx]
        lea ecx, [rbx + 2]
        mov word[r11], cx
        movzx ecx, cx
        movzx ecx, byte[r13 + rcx]
        add ebx, 3
        mov word[r11], bx
        mov r9, qword[rbp - 88]
        movzx edx, word[r9]
        dec edx
        mov word[r9], dx
        cmp dx, 16384
        jb e80_LBB2_463
        mov rsi, r13
        movzx edx, dx
        mov byte[rsi + rdx], bh
        movzx edx, word[r9]
e80_LBB2_463:
        dec edx
        mov word[r9], dx
        cmp dx, 16384
        jb e80_LBB2_465
        mov sil, byte[r14 + 32]
        mov rdi, qword[r14 + 8]
        movzx edx, dx
        mov byte[rdi + rdx], sil
e80_LBB2_465:
        movzx ecx, cx
        shl ecx, 8
        movzx eax, ax
        or eax, ecx
        mov word[r11], ax
e80_LBB2_1334:
        add dword[r15], -20
        jmp e80_LBB2_4
e80_LBB2_466:
        movzx eax, byte[r13 + rdx]
        mov r13, qword[rbp - 56]
        movzx ecx, byte[r13]
        shl ecx, 8
        or ecx, eax
        movzx edi, cx
        mov qword[rbp - 112], r15
        mov qword[rbp - 96], r11
        mov r15, r10
        call Z80InPort
        pcmpeqd xmm1, xmm1
        mov r10, r15
        mov r11, qword[rbp - 96]
        mov r15, qword[rbp - 112]
        mov byte[r13], al
        jmp e80_LBB2_485
e80_LBB2_467:
        movzx eax, word[r10]
        mov ecx, r12d
        cmp rax, 16384
        jb e80_LBB2_469
        mov rcx, r13
        mov byte[rcx + rax], ah
        mov ecx, dword[r15]
e80_LBB2_469:
        add ecx, -7
        jmp e80_LBB2_1115
e80_LBB2_470:
        mov rax, qword[rbp - 72]
        jmp e80_LBB2_773
e80_LBB2_471:
        movzx edx, byte[r14 + 21]
        movzx ecx, byte[r14 + 25]
        jmp e80_LBB2_481
e80_LBB2_472:
        mov rax, qword[rbp - 48]
        test byte[rax], 4
        je e80_LBB2_599
        jmp e80_LBB2_658
e80_LBB2_473:
        mov rax, qword[rbp - 80]
        jmp e80_LBB2_1123
e80_LBB2_474:
        mov al, byte[r10]
        jmp e80_LBB2_1124
e80_LBB2_475:
        mov r9, qword[rbp - 88]
        movzx eax, word[r9]
        dec eax
        mov word[r9], ax
        cmp ax, 16384
        jb e80_LBB2_477
        movzx eax, ax
        mov byte[r13 + rax], dil
        movzx eax, word[r9]
e80_LBB2_477:
        dec eax
        mov word[r9], ax
        cmp ax, 16384
        jb e80_LBB2_479
        mov cl, byte[r14 + 32]
        mov rdx, qword[r14 + 8]
        movzx eax, ax
        mov byte[rdx + rax], cl
e80_LBB2_479:
        mov word[r11], 40
        jmp e80_LBB2_810
e80_LBB2_480:
        movzx edx, byte[r14 + 21]
        movzx ecx, byte[r14 + 27]
e80_LBB2_481:
        mov eax, edx
        sub eax, ecx
        shr edx, 3
        and edx, -15
        mov esi, ecx
        shr esi, 2
        and esi, -30
        or esi, edx
        mov edi, eax
        shr edi, 1
        and edi, 68
        or edi, esi
        xor edx, edx
        test ax, -257
        sete dl
        shl edx, 6
        or edx, 2
        bt eax, 8
        push 3
        pop rsi
        cmovb edx, esi
        mov esi, edi
        and esi, 7
        shr edi, 4
        lea r8, [overflow_sub_table]
        movzx edi, byte[rdi + r8]
        and ecx, 40
        and eax, 128
        or eax, edi
        lea rdi, [halfcarry_sub_table]
        movzx esi, byte[rsi + rdi]
        or esi, ecx
        or esi, eax
        or esi, edx
        mov byte[r14 + 20], sil
        jmp e80_LBB2_1190
e80_LBB2_482:
        mov al, byte[r14 + 20]
        mov cl, byte[r14 + 25]
        inc cl
        sete dl
        mov byte[r14 + 25], cl
        jmp e80_LBB2_1172
e80_LBB2_483:
        test byte[r13 + rdx], 1
        jne e80_LBB2_485
        mov al, byte[r14 + 21]
        and al, 7
        mov byte[r14 + 70], al
e80_LBB2_485:
        add ebx, 2
        mov word[r11], bx
        jmp e80_LBB2_824
e80_LBB2_486:
        mov r9, qword[rbp - 88]
        movzx eax, word[r9]
        mov cl, byte[r13 + rax]
        mov rdx, qword[rbp - 48]
        mov byte[rdx], cl
        lea ecx, [rax + 1]
        mov word[r9], cx
        movzx ecx, cx
        mov cl, byte[r13 + rcx]
        mov rdx, qword[rbp - 56]
        jmp e80_LBB2_661
e80_LBB2_487:
        movzx eax, byte[r13 + rdx]
        add ebx, 2
        mov word[r11], bx
        mov rdi, qword[rbp - 56]
        movzx edx, byte[rdi]
        jmp e80_LBB2_488
e80_LBB2_491:
        mov rax, qword[rbp - 56]
e80_LBB2_492:
        mov al, byte[rax]
        jmp e80_LBB2_1152
e80_LBB2_493:
        mov dword[r14 + 16], 2
        movzx edx, byte[r13 + rdx]
        mov word[r14 + 32], di
        cmp edx, 249
        mov r9, qword[rbp - 88]
        je e80_LBB2_1626
        cmp edx, 25
        je e80_LBB2_1618
        cmp edx, 33
        je e80_LBB2_1337
        cmp edx, 34
        je e80_LBB2_1344
        cmp edx, 35
        je e80_LBB2_1410
        cmp edx, 36
        je e80_LBB2_1414
        cmp edx, 37
        je e80_LBB2_1363
        cmp edx, 38
        je e80_LBB2_1346
        cmp edx, 41
        je e80_LBB2_1701
        cmp edx, 42
        je e80_LBB2_1353
        cmp edx, 43
        je e80_LBB2_1480
        cmp edx, 44
        je e80_LBB2_1376
        cmp edx, 45
        je e80_LBB2_1689
        cmp edx, 46
        je e80_LBB2_1686
        cmp edx, 52
        je e80_LBB2_1678
        cmp edx, 53
        je e80_LBB2_1364
        cmp edx, 54
        je e80_LBB2_1350
        cmp edx, 57
        je e80_LBB2_1387
        cmp edx, 68
        je e80_LBB2_1703
        cmp edx, 69
        je e80_LBB2_1398
        cmp edx, 70
        je e80_LBB2_1359
        cmp edx, 76
        je e80_LBB2_1491
        cmp edx, 77
        je e80_LBB2_1437
        cmp edx, 78
        je e80_LBB2_1457
        cmp edx, 84
        je e80_LBB2_1493
        cmp edx, 85
        je e80_LBB2_1485
        cmp edx, 86
        je e80_LBB2_1435
        cmp edx, 92
        je e80_LBB2_1650
        cmp edx, 93
        je e80_LBB2_1408
        cmp edx, 94
        je e80_LBB2_1643
        cmp edx, 96
        je e80_LBB2_1374
        cmp edx, 97
        je e80_LBB2_1680
        cmp edx, 98
        je e80_LBB2_1672
        cmp edx, 99
        je e80_LBB2_1370
        cmp edx, 100
        je e80_LBB2_1217
        cmp edx, 101
        je e80_LBB2_1697
        cmp edx, 102
        je e80_LBB2_1356
        cmp edx, 103
        je e80_LBB2_1417
        cmp edx, 104
        je e80_LBB2_1406
        cmp edx, 105
        je e80_LBB2_1372
        cmp edx, 106
        je e80_LBB2_1683
        cmp edx, 107
        je e80_LBB2_1615
        cmp edx, 108
        je e80_LBB2_1400
        cmp edx, 109
        je e80_LBB2_1217
        cmp edx, 110
        je e80_LBB2_1652
        cmp edx, 111
        je e80_LBB2_1478
        cmp edx, 112
        je e80_LBB2_1432
        cmp edx, 113
        je e80_LBB2_1630
        cmp edx, 114
        je e80_LBB2_1666
        cmp edx, 115
        je e80_LBB2_1368
        cmp edx, 116
        je e80_LBB2_1385
        cmp edx, 117
        je e80_LBB2_1380
        cmp edx, 119
        je e80_LBB2_1393
        cmp edx, 124
        je e80_LBB2_1404
        cmp edx, 125
        je e80_LBB2_1612
        cmp edx, 126
        je e80_LBB2_1474
        cmp edx, 132
        je e80_LBB2_1610
        cmp edx, 133
        je e80_LBB2_1661
        cmp edx, 134
        je e80_LBB2_1659
        cmp edx, 140
        je e80_LBB2_1389
        cmp edx, 141
        je e80_LBB2_1668
        cmp edx, 142
        je e80_LBB2_1445
        cmp edx, 148
        je e80_LBB2_1447
        cmp edx, 149
        je e80_LBB2_1654
        cmp edx, 150
        je e80_LBB2_1624
        cmp edx, 156
        je e80_LBB2_1496
        cmp edx, 157
        je e80_LBB2_1482
        cmp edx, 158
        je e80_LBB2_1638
        cmp edx, 164
        je e80_LBB2_1600
        cmp edx, 165
        je e80_LBB2_1476
        cmp edx, 166
        je e80_LBB2_1396
        cmp edx, 172
        je e80_LBB2_1452
        cmp edx, 173
        je e80_LBB2_1402
        cmp edx, 174
        je e80_LBB2_1500
        cmp edx, 180
        je e80_LBB2_1439
        cmp edx, 181
        je e80_LBB2_1412
        cmp edx, 182
        je e80_LBB2_1603
        cmp edx, 188
        je e80_LBB2_1442
        cmp edx, 189
        je e80_LBB2_1607
        cmp edx, 190
        je e80_LBB2_1470
        cmp edx, 203
        je e80_LBB2_1540
        cmp edx, 225
        je e80_LBB2_1486
        cmp edx, 227
        je e80_LBB2_1424
        cmp edx, 229
        je e80_LBB2_1464
        cmp edx, 233
        je e80_LBB2_1450
        cmp edx, 9
        jne e80_LBB2_1471
        movzx ecx, word[r14 + 30]
        movzx edx, word[r14 + 22]
        jmp e80_LBB2_1619
e80_LBB2_580:
        mov r9, qword[rbp - 88]
        movzx eax, word[r9]
        dec eax
        mov word[r9], ax
        cmp ax, 16384
        jb e80_LBB2_582
        movzx eax, ax
        mov byte[r13 + rax], dil
        movzx eax, word[r9]
e80_LBB2_582:
        dec eax
        mov word[r9], ax
        cmp ax, 16384
        jb e80_LBB2_584
        mov cl, byte[r14 + 32]
        mov rdx, qword[r14 + 8]
        movzx eax, ax
        mov byte[rdx + rax], cl
e80_LBB2_584:
        mov word[r11], 8
        jmp e80_LBB2_810
e80_LBB2_585:
        movzx edx, byte[r14 + 21]
        movzx eax, byte[r14 + 25]
        jmp e80_LBB2_781
e80_LBB2_586:
        mov r9, qword[rbp - 88]
        inc word[r9]
        jmp e80_LBB2_1205
e80_LBB2_587:
        mov r9, qword[rbp - 88]
        movzx eax, word[r9]
        dec eax
        mov word[r9], ax
        cmp ax, 16384
        jb e80_LBB2_589
        movzx eax, ax
        mov byte[r13 + rax], dil
        movzx eax, word[r9]
e80_LBB2_589:
        dec eax
        mov word[r9], ax
        cmp ax, 16384
        jb e80_LBB2_591
        mov cl, byte[r14 + 32]
        mov rdx, qword[r14 + 8]
        movzx eax, ax
        mov byte[rdx + rax], cl
e80_LBB2_591:
        mov word[r11], 56
        jmp e80_LBB2_810
e80_LBB2_592:
        mov r9, qword[rbp - 88]
        movzx eax, word[r9]
        dec eax
        mov word[r9], ax
        cmp ax, 16384
        jb e80_LBB2_594
        mov rcx, qword[rbp - 80]
        mov cl, byte[rcx]
        movzx eax, ax
        mov byte[r13 + rax], cl
        movzx eax, word[r9]
e80_LBB2_594:
        dec eax
        mov word[r9], ax
        cmp ax, 16384
        jb e80_LBB2_810
        mov cl, byte[r14 + 22]
        jmp e80_LBB2_809
e80_LBB2_596:
        movzx eax, word[r10]
        jmp e80_LBB2_1199
e80_LBB2_597:
        mov rcx, qword[rbp - 56]
        mov al, byte[rcx]
        xor al, byte[r10]
        jmp e80_LBB2_1095
e80_LBB2_598:
        mov rax, qword[rbp - 48]
        cmp byte[rax], 0
        js e80_LBB2_658
        jmp e80_LBB2_599
e80_LBB2_604:
        movzx eax, word[r10]
        movzx ecx, byte[r13 + rax]
        jmp e80_LBB2_605
e80_LBB2_606:
        movzx eax, word[r10]
        mov rdx, qword[rbp - 56]
        mov cl, byte[rdx]
        xor cl, byte[r13 + rax]
        mov byte[rdx], cl
        movzx eax, cl
        jmp e80_LBB2_1090
e80_LBB2_607:
        movzx eax, byte[r13 + rdx]
        add ebx, 2
        mov word[r11], bx
e80_LBB2_608:
        mov rsi, qword[rbp - 56]
        movzx edx, byte[rsi]
        mov r8, qword[rbp - 48]
        movzx ecx, byte[r8]
        and ecx, 1
        add ecx, edx
        add ecx, eax
        shr edx, 3
        and edx, -15
        shr eax, 2
        and eax, -30
        or eax, edx
        mov byte[rsi], cl
        mov edx, ecx
        movzx esi, cl
        shr ecx, 1
        and ecx, 68
        or ecx, eax
        shr edx, 8
        mov eax, ecx
        and eax, 7
        shr ecx, 4
        lea rdi, [overflow_add_table]
        mov cl, byte[rcx + rdi]
        lea rdi, [halfcarry_add_table]
        or cl, byte[rax + rdi]
        lea rax, [sz53_table]
        or cl, byte[rsi + rax]
        or cl, dl
        mov byte[r8], cl
        jmp e80_LBB2_1202
e80_LBB2_609:
        mov word[r14 + 46], 257
        mov byte[r14 + 50], 2
        jmp e80_LBB2_1190
e80_LBB2_610:
        mov r9, qword[rbp - 88]
        movzx eax, word[r9]
        dec eax
        mov word[r9], ax
        cmp ax, 16384
        jb e80_LBB2_612
        movzx eax, ax
        mov byte[r13 + rax], dil
        movzx eax, word[r9]
e80_LBB2_612:
        dec eax
        mov word[r9], ax
        cmp ax, 16384
        jb e80_LBB2_614
        mov cl, byte[r14 + 32]
        mov rdx, qword[r14 + 8]
        movzx eax, ax
        mov byte[rdx + rax], cl
e80_LBB2_614:
        mov word[r11], 16
        jmp e80_LBB2_810
e80_LBB2_615:
        mov rsi, qword[rbp - 56]
        movzx ecx, byte[rsi]
        mov rax, qword[rbp - 80]
        jmp e80_LBB2_827
e80_LBB2_616:
        movzx eax, byte[r13 + rdx]
        add ebx, 2
        mov word[r11], bx
        movzx ecx, bx
        movzx ecx, byte[r13 + rcx]
        shl ecx, 8
        or ecx, eax
        mov word[r11], cx
        jmp e80_LBB2_666
e80_LBB2_617:
        mov rax, qword[rbp - 56]
        mov al, byte[rax]
        mov ecx, eax
        and cl, -120
        mov edx, ecx
        shr dl, 3
        shr cl, 2
        or cl, dl
        movzx ecx, cl
        mov edx, ecx
        and edx, 3
        shr ecx, 4
        and al, 40
        lea rsi, [halfcarry_sub_table]
        or al, byte[rdx + rsi]
        lea rdx, [overflow_sub_table]
        or al, byte[rcx + rdx]
        or al, 66
        jmp e80_LBB2_1128
e80_LBB2_618:
        and word[r14 + 46], 0
        jmp e80_LBB2_1190
e80_LBB2_619:
        movzx eax, word[r10]
        mov al, byte[r13 + rax]
e80_LBB2_620:
        mov rcx, qword[rbp - 80]
        jmp e80_LBB2_1201
e80_LBB2_621:
        mov rcx, qword[rbp - 56]
        mov al, byte[rcx]
        or al, byte[r13 + rdx]
        movzx eax, al
        mov byte[rcx], al
        jmp e80_LBB2_648
e80_LBB2_622:
        movzx ecx, word[r10]
        mov rax, qword[rbp - 72]
e80_LBB2_623:
        movzx edx, word[rax]
        jmp e80_LBB2_823
e80_LBB2_624:
        mov rax, qword[rbp - 48]
        mov sil, byte[rax]
        mov eax, esi
        and al, 1
        mov r9, qword[rbp - 56]
        mov cl, byte[r9]
        movzx edx, cl
        mov ecx, edx
        and cl, 14
        cmp cl, 10
        mov edi, 0
        push 6
        pop r8
        cmovae edi, r8d
        test sil, 16
        cmovne edi, r8d
        lea r8d, [rdi + 96]
        cmp dl, -96
        movzx r8d, r8b
        cmovae edi, r8d
        test al, al
        cmovne edi, r8d
        cmp dl, -102
        movzx eax, al
        push 1
        pop r8
        cmovae eax, r8d
        movzx edi, dil
        test sil, 2
        jne e80_LBB2_1209
        mov esi, edi
        or sil, 96
        cmp cl, 10
        movzx esi, sil
        cmovb esi, edi
        cmp dl, -111
        cmovb esi, edi
        mov ecx, esi
        mov ebx, 255
        and ecx, ebx
        add ecx, edx
        shr edx, 3
        and edx, -15
        shr esi, 2
        and esi, 2
        or esi, edx
        mov edx, ecx
        shr dl, 1
        movzx edi, dl
        and edi, 68
        or edi, esi
        mov byte[r9], cl
        cmp ecx, 256
        setae dl
        mov esi, edi
        and esi, 7
        lea r8, [halfcarry_add_table]
        or dl, byte[rsi + r8]
        shr edi, 4
        lea rsi, [overflow_add_table]
        or dl, byte[rdi + rsi]
        mov esi, ecx
        and esi, ebx
        lea rdi, [sz53_table]
        or dl, byte[rsi + rdi]
        jmp e80_LBB2_1210
e80_LBB2_626:
        movzx eax, byte[r13 + rdx]
        mov rdx, qword[rbp - 56]
        movzx ecx, byte[rdx]
        and ecx, eax
        mov byte[rdx], cl
        lea rax, [sz53p_table]
        mov al, byte[rcx + rax]
        or al, 16
        jmp e80_LBB2_649
e80_LBB2_627:
        movzx eax, byte[r13 + rdx]
        lea ecx, [rbx + 2]
        mov word[r11], cx
        movzx ecx, cx
        movzx ecx, byte[r13 + rcx]
        add ebx, 3
        mov word[r11], bx
        shl ecx, 8
        add rcx, r13
        mov al, byte[rax + rcx]
        mov rcx, qword[rbp - 56]
        mov byte[rcx], al
e80_LBB2_358:
        lea eax, [r12 - 13]
        jmp e80_LBB2_1160
e80_LBB2_628:
        mov r9, qword[rbp - 88]
        movzx eax, word[r9]
        dec eax
        mov word[r9], ax
        cmp ax, 16384
        jb e80_LBB2_630
        movzx eax, ax
        mov byte[r13 + rax], dil
        movzx eax, word[r9]
e80_LBB2_630:
        dec eax
        mov word[r9], ax
        cmp ax, 16384
        jb e80_LBB2_632
        mov cl, byte[r14 + 32]
        mov rdx, qword[r14 + 8]
        movzx eax, ax
        mov byte[rdx + rax], cl
e80_LBB2_632:
        mov word[r11], 32
        jmp e80_LBB2_810
e80_LBB2_633:
        movzx eax, word[r14 + 26]
        mov al, byte[r13 + rax]
        jmp e80_LBB2_1193
e80_LBB2_634:
        mov rax, qword[rbp - 64]
        jmp e80_LBB2_773
e80_LBB2_635:
        mov rax, qword[rbp - 48]
        cmp byte[rax], 0
        js e80_LBB2_642
e80_LBB2_636:
        movzx eax, word[r14 + 34]
        mov cl, byte[r13 + rax]
        mov byte[r14 + 32], cl
        lea ecx, [rax + 1]
        mov word[r14 + 34], cx
        movzx ecx, cx
        mov cl, byte[r13 + rcx]
        mov byte[r14 + 33], cl
        add eax, 2
        mov word[r14 + 34], ax
        lea eax, [r12 - 11]
        jmp e80_LBB2_1191
e80_LBB2_637:
        movzx ecx, byte[r14 + 21]
        movzx edx, byte[r14 + 25]
e80_LBB2_638:
        lea eax, [rdx + rcx]
        shr ecx, 3
        and ecx, -15
        shr edx, 2
        and edx, -30
        or edx, ecx
        mov ecx, eax
        shr cl, 1
        movzx ecx, cl
        and ecx, 68
        or ecx, edx
        mov byte[r14 + 21], al
        cmp eax, 256
        setae dl
        mov esi, ecx
        and esi, 7
        shr ecx, 4
        lea rdi, [overflow_add_table]
        mov cl, byte[rcx + rdi]
        lea rdi, [halfcarry_add_table]
        or cl, byte[rsi + rdi]
        movzx eax, al
        or cl, dl
        lea rdx, [sz53_table]
        or cl, byte[rax + rdx]
        jmp e80_LBB2_782
e80_LBB2_639:
        mov rax, qword[rbp - 48]
        test byte[rax], 64
        je e80_LBB2_636
        jmp e80_LBB2_642
e80_LBB2_640:
        mov rax, qword[rbp - 48]
        cmp byte[rax], 0
        js e80_LBB2_599
        jmp e80_LBB2_658
e80_LBB2_641:
        mov rax, qword[rbp - 48]
        cmp byte[rax], 0
        js e80_LBB2_636
e80_LBB2_642:
        lea eax, [r12 - 5]
        jmp e80_LBB2_1160
e80_LBB2_643:
        mov rdi, qword[rbp - 56]
        mov al, byte[rdi]
        lea ecx, [rax + rax]
        mov r8, qword[rbp - 48]
        mov dl, byte[r8]
        mov esi, edx
        and sil, 1
        or sil, cl
        mov byte[rdi], sil
        and dl, -60
        rol al, 1
        and al, 41
        or al, dl
        mov byte[r8], al
        jmp e80_LBB2_1159
e80_LBB2_644:
        mov rax, qword[rbp - 72]
        jmp e80_LBB2_1111
e80_LBB2_645:
        mov rdi, qword[rbp - 56]
        movzx edx, byte[rdi]
        movzx eax, byte[r10]
        jmp e80_LBB2_488
e80_LBB2_646:
        mov rax, qword[rbp - 48]
        test byte[rax], 4
        je e80_LBB2_636
        jmp e80_LBB2_642
e80_LBB2_647:
        mov rcx, qword[rbp - 56]
        mov al, byte[rcx]
        xor al, byte[r13 + rdx]
        mov byte[rcx], al
        movzx eax, al
e80_LBB2_648:
        lea rcx, [sz53p_table]
        mov al, byte[rax + rcx]
e80_LBB2_649:
        mov rcx, qword[rbp - 48]
        mov byte[rcx], al
e80_LBB2_650:
        add ebx, 2
        mov word[r11], bx
        jmp e80_LBB2_1202
e80_LBB2_651:
        mov rax, qword[rbp - 64]
        jmp e80_LBB2_1111
e80_LBB2_652:
        movzx eax, byte[r13 + rdx]
        add ebx, 2
        mov word[r11], bx
e80_LBB2_653:
        mov rsi, qword[rbp - 56]
        movzx edx, byte[rsi]
        mov ecx, edx
        sub ecx, eax
        shr edx, 3
        and edx, -15
        shr eax, 2
        and eax, -30
        or eax, edx
        mov byte[rsi], cl
        mov edx, ecx
        movzx esi, cl
        shr ecx, 1
        and ecx, 68
        or ecx, eax
        shr edx, 8
        mov eax, ecx
        and eax, 7
        lea rdi, [halfcarry_sub_table]
        mov al, byte[rax + rdi]
        shr ecx, 4
        lea rdi, [overflow_sub_table]
        or al, byte[rcx + rdi]
        and dl, 1
        lea rcx, [sz53_table]
        or al, byte[rsi + rcx]
        or al, dl
        or al, 2
        jmp e80_LBB2_1130
e80_LBB2_654:
        mov rcx, qword[rbp - 56]
        mov al, byte[rcx]
        mov rdx, qword[rbp - 72]
        jmp e80_LBB2_1101
e80_LBB2_655:
        mov rax, qword[rbp - 72]
        movq xmm0, qword[rax]
        pshuflw xmm0, xmm0, 225
        movd dword[rax], xmm0
        jmp e80_LBB2_1159
e80_LBB2_656:
        mov rax, qword[rbp - 48]
        test byte[rax], 64
        jne e80_LBB2_658
        jmp e80_LBB2_664
e80_LBB2_657:
        mov rax, qword[rbp - 48]
        cmp byte[rax], 0
        js e80_LBB2_664
        jmp e80_LBB2_658
e80_LBB2_659:
        movzx eax, word[r10]
        movzx ecx, byte[r13 + rax]
        mov rax, qword[rbp - 56]
        movzx edx, byte[rax]
        mov eax, edx
        sub eax, ecx
        shr edx, 3
        and edx, -15
        mov esi, ecx
        shr esi, 2
        and esi, -30
        or esi, edx
        mov edi, eax
        shr edi, 1
        and edi, 68
        or edi, esi
        xor edx, edx
        test ax, -257
        sete dl
        shl edx, 6
        or edx, 2
        bt eax, 8
        push 3
        pop rsi
        cmovb edx, esi
        mov esi, edi
        and esi, 7
        lea r8, [halfcarry_sub_table]
        movzx esi, byte[rsi + r8]
        shr edi, 4
        lea r8, [overflow_sub_table]
        movzx edi, byte[rdi + r8]
        and ecx, 40
        or ecx, esi
        and eax, 128
        or eax, edi
        or eax, ecx
        or eax, edx
        mov rcx, qword[rbp - 48]
        mov byte[rcx], al
        jmp e80_LBB2_1202
e80_LBB2_660:
        mov r9, qword[rbp - 88]
        movzx eax, word[r9]
        mov cl, byte[r13 + rax]
        mov rdx, qword[rbp - 64]
        mov byte[rdx], cl
        lea ecx, [rax + 1]
        mov word[r9], cx
        movzx ecx, cx
        mov cl, byte[r13 + rcx]
        mov rdx, qword[rbp - 80]
e80_LBB2_661:
        mov byte[rdx], cl
        add eax, 2
        mov word[r9], ax
        jmp e80_LBB2_666
e80_LBB2_662:
        mov rax, qword[rbp - 48]
        test byte[rax], 4
        je e80_LBB2_658
        jmp e80_LBB2_664
e80_LBB2_663:
        mov rax, qword[rbp - 48]
        cmp byte[rax], 0
        js e80_LBB2_658
        jmp e80_LBB2_664
e80_LBB2_667:
        movzx eax, word[r10]
        mov r9, qword[rbp - 88]
        mov word[r9], ax
        jmp e80_LBB2_1205
e80_LBB2_668:
        add esi, 2
        and esi, 127
        or esi, r9d
        mov word[r14 + 36], si
        movzx ecx, byte[r13 + rdx]
        lea edx, [rbx + 2]
        mov word[r14 + 32], dx
        cmp ecx, 64
        je e80_LBB2_1254
        cmp ecx, 65
        je e80_LBB2_1223
        cmp ecx, 66
        je e80_LBB2_1218
        movzx edx, dx
        cmp ecx, 67
        je e80_LBB2_1328
        cmp ecx, 68
        mov r9, qword[rbp - 88]
        je e80_LBB2_1212
        cmp ecx, 69
        je e80_LBB2_1213
        cmp ecx, 70
        je e80_LBB2_1214
        cmp ecx, 71
        je e80_LBB2_1326
        cmp ecx, 72
        je e80_LBB2_1322
        cmp ecx, 73
        je e80_LBB2_1316
        cmp ecx, 74
        je e80_LBB2_1225
        cmp ecx, 237
        je e80_LBB2_1219
        cmp ecx, 76
        je e80_LBB2_1212
        cmp ecx, 77
        je e80_LBB2_1213
        cmp ecx, 78
        je e80_LBB2_1214
        cmp ecx, 79
        je e80_LBB2_1222
        cmp ecx, 80
        je e80_LBB2_1285
        cmp ecx, 81
        je e80_LBB2_1259
        cmp ecx, 82
        je e80_LBB2_1275
        cmp ecx, 83
        je e80_LBB2_1287
        cmp ecx, 84
        je e80_LBB2_1212
        cmp ecx, 85
        je e80_LBB2_1213
        cmp ecx, 86
        mov rax, qword[rbp - 64]
        je e80_LBB2_1216
        cmp ecx, 87
        je e80_LBB2_1250
        cmp ecx, 88
        je e80_LBB2_1305
        cmp ecx, 89
        je e80_LBB2_1226
        cmp ecx, 90
        je e80_LBB2_1318
        cmp ecx, 91
        je e80_LBB2_1313
        cmp ecx, 92
        je e80_LBB2_1212
        cmp ecx, 93
        je e80_LBB2_1213
        cmp ecx, 94
        mov rax, qword[rbp - 64]
        je e80_LBB2_1215
        cmp ecx, 95
        je e80_LBB2_1221
        cmp ecx, 96
        je e80_LBB2_1268
        cmp ecx, 97
        je e80_LBB2_1246
        cmp ecx, 98
        je e80_LBB2_1228
        cmp ecx, 99
        je e80_LBB2_1220
        cmp ecx, 100
        je e80_LBB2_1212
        cmp ecx, 101
        je e80_LBB2_1213
        cmp ecx, 102
        je e80_LBB2_1214
        cmp ecx, 103
        je e80_LBB2_1308
        cmp ecx, 104
        je e80_LBB2_1300
        cmp ecx, 105
        mov rax, qword[rbp - 64]
        je e80_LBB2_1270
        cmp ecx, 106
        je e80_LBB2_1307
        cmp ecx, 107
        je e80_LBB2_1312
        cmp ecx, 108
        je e80_LBB2_1212
        cmp ecx, 109
        je e80_LBB2_1213
        cmp ecx, 110
        je e80_LBB2_1214
        cmp ecx, 111
        je e80_LBB2_1234
        cmp ecx, 112
        je e80_LBB2_1244
        cmp ecx, 113
        mov rax, qword[rbp - 64]
        je e80_LBB2_1303
        cmp ecx, 114
        je e80_LBB2_1293
        cmp ecx, 115
        je e80_LBB2_1301
        cmp ecx, 116
        je e80_LBB2_1212
        cmp ecx, 117
        je e80_LBB2_1213
        cmp ecx, 118
        mov rax, qword[rbp - 64]
        je e80_LBB2_1216
        cmp ecx, 119
        je e80_LBB2_2066
        cmp ecx, 120
        je e80_LBB2_1281
        cmp ecx, 121
        je e80_LBB2_1282
        cmp ecx, 122
        je e80_LBB2_1230
        cmp ecx, 123
        je e80_LBB2_1229
        cmp ecx, 124
        je e80_LBB2_1212
        cmp ecx, 125
        je e80_LBB2_1213
        cmp ecx, 126
        je e80_LBB2_1215
        cmp ecx, 127
        je e80_LBB2_2066
        cmp ecx, 160
        je e80_LBB2_1231
        cmp ecx, 161
        mov rsi, r13
        je e80_LBB2_1269
        cmp ecx, 162
        mov rax, qword[rbp - 56]
        je e80_LBB2_1237
        cmp ecx, 163
        je e80_LBB2_1288
        cmp ecx, 168
        je e80_LBB2_1255
        cmp ecx, 169
        je e80_LBB2_1245
        cmp ecx, 170
        je e80_LBB2_1248
        cmp ecx, 171
        je e80_LBB2_1239
        cmp ecx, 176
        je e80_LBB2_1295
        cmp ecx, 177
        je e80_LBB2_1277
        cmp ecx, 178
        je e80_LBB2_1242
        cmp ecx, 179
        je e80_LBB2_1251
        cmp ecx, 184
        je e80_LBB2_1266
        cmp ecx, 185
        je e80_LBB2_1272
        cmp ecx, 186
        je e80_LBB2_1273
        cmp ecx, 187
        je e80_LBB2_1261
        cmp ecx, 75
        jne e80_LBB2_2066
        movzx eax, byte[rsi + rdx]
        lea ecx, [rbx + 3]
        mov word[r11], cx
        mov edx, 65535
        and ecx, edx
        movzx ecx, byte[rsi + rcx]
        add ebx, 4
        mov word[r11], bx
        shl ecx, 8
        or rcx, rax
        movzx eax, byte[rsi + rcx]
        inc ecx
        and ecx, edx
        movzx ecx, byte[rsi + rcx]
        shl ecx, 8
        or ecx, eax
        mov rax, qword[rbp - 64]
        jmp e80_LBB2_1314
e80_LBB2_750:
        mov r9, qword[rbp - 88]
        movzx eax, word[r9]
        dec eax
        mov word[r9], ax
        cmp ax, 16384
        jb e80_LBB2_752
        mov rcx, qword[rbp - 56]
        mov cl, byte[rcx]
        movzx eax, ax
        mov byte[r13 + rax], cl
        movzx eax, word[r9]
e80_LBB2_752:
        dec eax
        mov word[r9], ax
        cmp ax, 16384
        jb e80_LBB2_810
        mov cl, byte[r14 + 20]
        jmp e80_LBB2_809
e80_LBB2_754:
        mov r9, qword[rbp - 88]
        movzx eax, word[r9]
        dec eax
        mov word[r9], ax
        cmp ax, 16384
        jb e80_LBB2_756
        movzx eax, ax
        mov byte[r13 + rax], dil
        movzx eax, word[r9]
e80_LBB2_756:
        dec eax
        mov word[r9], ax
        cmp ax, 16384
        jb e80_LBB2_758
        mov cl, byte[r14 + 32]
        mov rdx, qword[r14 + 8]
        movzx eax, ax
        mov byte[rdx + rax], cl
e80_LBB2_758:
        mov word[r11], 48
        jmp e80_LBB2_810
e80_LBB2_759:
        movzx eax, word[r14 + 34]
        mov cl, byte[r13 + rax]
        mov byte[r14 + 26], cl
        lea ecx, [rax + 1]
        mov word[r14 + 34], cx
        movzx ecx, cx
        mov cl, byte[r13 + rcx]
        mov byte[r14 + 27], cl
        jmp e80_LBB2_1088
e80_LBB2_760:
        mov r9, qword[rbp - 88]
        movzx eax, word[r9]
        dec eax
        mov word[r9], ax
        cmp ax, 16384
        jb e80_LBB2_762
        movzx eax, ax
        mov byte[r13 + rax], dil
        movzx eax, word[r9]
e80_LBB2_762:
        dec eax
        mov word[r9], ax
        cmp ax, 16384
        jb e80_LBB2_764
        mov cl, byte[r14 + 32]
        mov rdx, qword[r14 + 8]
        movzx eax, ax
        mov byte[rdx + rax], cl
e80_LBB2_764:
        mov word[r11], 24
        jmp e80_LBB2_810
e80_LBB2_765:
        add ebx, 2
        mov word[r11], bx
        mov al, byte[r13 + rdx]
e80_LBB2_766:
        mov rcx, qword[rbp - 72]
        jmp e80_LBB2_1201
e80_LBB2_767:
        mov rax, qword[rbp - 64]
e80_LBB2_768:
        movzx ecx, word[rax]
        jmp e80_LBB2_818
e80_LBB2_769:
        movzx eax, word[r10]
        lea ecx, [rax + rax]
        mov edx, eax
        and edx, 2048
        mov esi, edx
        shr esi, 11
        shr edx, 10
        or edx, esi
        mov esi, eax
        shr esi, 8
        and esi, 4
        or esi, edx
        mov word[r10], cx
        mov rdi, qword[rbp - 48]
        mov cl, byte[rdi]
        and cl, -60
        mov edx, eax
        shr edx, 15
        shr eax, 7
        and eax, 40
        or eax, edx
        or al, cl
        lea rcx, [halfcarry_add_table]
        or al, byte[rsi + rcx]
        mov byte[rdi], al
        jmp e80_LBB2_824
e80_LBB2_770:
        mov al, byte[r14 + 27]
        jmp e80_LBB2_1139
e80_LBB2_771:
        mov rax, qword[rbp - 48]
        test byte[rax], 1
        jne e80_LBB2_658
        jmp e80_LBB2_664
e80_LBB2_772:
        mov rax, qword[rbp - 56]
e80_LBB2_773:
        mov al, byte[rax]
        mov byte[r10], al
        jmp e80_LBB2_1159
e80_LBB2_774:
        mov rsi, qword[rbp - 56]
        movzx ecx, byte[rsi]
        mov rax, qword[rbp - 64]
        jmp e80_LBB2_827
e80_LBB2_775:
        mov al, byte[r14 + 21]
        xor al, byte[r14 + 25]
e80_LBB2_776:
        mov byte[r14 + 21], al
        movzx eax, al
e80_LBB2_777:
        lea rcx, [sz53p_table]
        mov al, byte[rax + rcx]
        jmp e80_LBB2_1189
e80_LBB2_778:
        movzx eax, word[r10]
        mov word[r11], ax
        jmp e80_LBB2_1159
e80_LBB2_779:
        mov rcx, qword[rbp - 56]
        mov al, byte[rcx]
        mov rdx, qword[rbp - 64]
        jmp e80_LBB2_1094
e80_LBB2_780:
        movzx edx, byte[r14 + 21]
        movzx eax, byte[r14 + 27]
e80_LBB2_781:
        movzx ecx, byte[r14 + 20]
        and ecx, 1
        add ecx, eax
        add ecx, edx
        shr edx, 3
        and edx, -15
        shr eax, 2
        and eax, -30
        or eax, edx
        mov byte[r14 + 21], cl
        mov edx, ecx
        movzx esi, cl
        shr ecx, 1
        and ecx, 68
        or ecx, eax
        shr edx, 8
        mov eax, ecx
        and eax, 7
        shr ecx, 4
        lea rdi, [overflow_add_table]
        mov cl, byte[rcx + rdi]
        lea rdi, [halfcarry_add_table]
        or cl, byte[rax + rdi]
        lea rax, [sz53_table]
        or cl, byte[rsi + rax]
        or cl, dl
e80_LBB2_782:
        mov byte[r14 + 20], cl
        jmp e80_LBB2_1190
e80_LBB2_783:
        mov rdi, qword[rbp - 56]
        movzx edx, byte[rdi]
        mov rax, qword[rbp - 80]
        jmp e80_LBB2_802
e80_LBB2_784:
        mov r9, qword[rbp - 56]
        movzx eax, byte[r9]
        lea ecx, [rax + rax]
        mov rbx, qword[rbp - 48]
        movzx edx, byte[rbx]
        and edx, 1
        mov esi, eax
        and esi, -120
        mov edi, esi
        shr edi, 3
        shr esi, 2
        mov r8d, eax
        and r8d, 68
        or r8d, esi
        or r8d, edi
        movzx ecx, cl
        or rcx, rdx
        mov byte[r9], cl
        shr al, 7
        mov edx, r8d
        and edx, 7
        lea rsi, [halfcarry_add_table]
        or al, byte[rdx + rsi]
        shr r8d, 4
        lea rdx, [overflow_add_table]
        or al, byte[r8 + rdx]
        lea rdx, [sz53_table]
        or al, byte[rdx + rcx]
        mov byte[rbx], al
        jmp e80_LBB2_1159
e80_LBB2_785:
        mov rdi, qword[rbp - 56]
        movzx edx, byte[rdi]
        mov rax, qword[rbp - 64]
        jmp e80_LBB2_802
e80_LBB2_786:
        mov rax, qword[rbp - 48]
        test byte[rax], 1
        jne e80_LBB2_636
        jmp e80_LBB2_642
e80_LBB2_787:
        mov rax, qword[rbp - 48]
        test byte[rax], 4
        jne e80_LBB2_599
        jmp e80_LBB2_658
e80_LBB2_788:
        movzx ecx, byte[r13 + rdx]
        add ebx, 2
        mov word[r11], bx
e80_LBB2_605:
        mov rsi, qword[rbp - 56]
        movzx edx, byte[rsi]
        lea eax, [rdx + rcx]
        shr edx, 3
        and edx, -15
        shr ecx, 2
        and ecx, -30
        or ecx, edx
        mov edx, eax
        shr dl, 1
        movzx edx, dl
        and edx, 68
        or edx, ecx
        mov byte[rsi], al
        cmp eax, 256
        setae cl
        mov esi, edx
        and esi, 7
        shr edx, 4
        lea rdi, [overflow_add_table]
        mov dl, byte[rdx + rdi]
        lea rdi, [halfcarry_add_table]
        or dl, byte[rsi + rdi]
        movzx eax, al
        or dl, cl
        lea rcx, [sz53_table]
        or dl, byte[rax + rcx]
        mov rax, qword[rbp - 48]
        mov byte[rax], dl
        jmp e80_LBB2_1202
e80_LBB2_789:
        mov r9, qword[rbp - 88]
        movzx eax, word[r9]
        dec eax
        mov word[r9], ax
        cmp ax, 16384
        jb e80_LBB2_791
        mov cl, byte[r14 + 25]
        movzx eax, ax
        mov byte[r13 + rax], cl
        movzx eax, word[r14 + 34]
e80_LBB2_791:
        dec eax
        mov word[r9], ax
        cmp ax, 16384
        jb e80_LBB2_810
        mov cl, byte[r14 + 24]
        jmp e80_LBB2_809
e80_LBB2_793:
        mov rax, qword[rbp - 48]
        test byte[rax], 64
        je e80_LBB2_599
        jmp e80_LBB2_658
e80_LBB2_794:
        mov rax, qword[rbp - 48]
        test byte[rax], 4
        jne e80_LBB2_636
        jmp e80_LBB2_642
e80_LBB2_795:
        mov r9, qword[rbp - 88]
        movzx esi, word[r9]
        lea edx, [rsi + 1]
        mov al, byte[r13 + rsi]
        mov ecx, edx
        cmp rsi, 16384
        jb e80_LBB2_797
        mov cl, byte[r10]
        mov byte[r13 + rsi], cl
        movzx ecx, word[r9]
        inc ecx
e80_LBB2_797:
        movzx edx, dx
        mov dl, byte[r13 + rdx]
        cmp cx, 16384
        jb e80_LBB2_799
        mov sil, byte[r14 + 27]
        mov rdi, qword[r14 + 8]
        movzx ecx, cx
        mov byte[rdi + rcx], sil
e80_LBB2_799:
        mov byte[r14 + 26], al
        mov byte[r14 + 27], dl
        add dword[r14 + 60], -19
        jmp e80_LBB2_4
e80_LBB2_800:
        mov rax, qword[rbp - 48]
        test byte[rax], 4
        jne e80_LBB2_658
e80_LBB2_664:
        movzx eax, byte[r13 + rdx]
        add ebx, 2
        mov word[r11], bx
        movzx ecx, bx
        movzx ebx, byte[r13 + rcx]
        shl ebx, 8
        or ebx, eax
        jmp e80_LBB2_665
e80_LBB2_801:
        mov rdi, qword[rbp - 56]
        movzx edx, byte[rdi]
        mov rax, qword[rbp - 72]
e80_LBB2_802:
        movzx eax, byte[rax]
e80_LBB2_803:
        mov r8, qword[rbp - 48]
        movzx ecx, byte[r8]
        and ecx, 1
        add ecx, eax
        add ecx, edx
        shr edx, 3
        and edx, -15
        shr eax, 2
        and eax, -30
        or eax, edx
        mov byte[rdi], cl
        mov edx, ecx
        movzx esi, cl
        shr ecx, 1
        and ecx, 68
        or ecx, eax
        shr edx, 8
        mov eax, ecx
        and eax, 7
        shr ecx, 4
        lea rdi, [overflow_add_table]
        mov cl, byte[rcx + rdi]
        lea rdi, [halfcarry_add_table]
        or cl, byte[rax + rdi]
        lea rax, [sz53_table]
        or cl, byte[rsi + rax]
        or cl, dl
        mov byte[r8], cl
        jmp e80_LBB2_1159
e80_LBB2_804:
        mov eax, dword[r14 + 40]
        mov ecx, dword[r14 + 22]
        mov dword[r14 + 22], eax
        mov dword[r14 + 40], ecx
        movzx eax, word[r14 + 26]
        movzx ecx, word[r14 + 44]
        mov word[r14 + 26], cx
        mov word[r14 + 44], ax
        jmp e80_LBB2_1190
e80_LBB2_805:
        mov r9, qword[rbp - 88]
        movzx eax, word[r9]
        dec eax
        mov word[r9], ax
        cmp ax, 16384
        jb e80_LBB2_807
        mov cl, byte[r14 + 27]
        movzx eax, ax
        mov byte[r13 + rax], cl
        movzx eax, word[r14 + 34]
e80_LBB2_807:
        dec eax
        mov word[r9], ax
        cmp ax, 16384
        jb e80_LBB2_810
        mov cl, byte[r14 + 26]
e80_LBB2_809:
        mov rdx, qword[r14 + 8]
        movzx eax, ax
        mov byte[rdx + rax], cl
e80_LBB2_810:
        add dword[r15], -11
        jmp e80_LBB2_4
e80_LBB2_811:
        movzx eax, word[r14 + 34]
        mov cl, byte[r13 + rax]
        mov byte[r14 + 32], cl
        lea ecx, [rax + 1]
        mov word[r14 + 34], cx
        movzx ecx, cx
        mov cl, byte[r13 + rcx]
        mov byte[r14 + 33], cl
        jmp e80_LBB2_1088
e80_LBB2_812:
        movzx eax, word[r10]
        mov al, byte[r13 + rax]
e80_LBB2_813:
        mov byte[r10], al
        jmp e80_LBB2_1202
e80_LBB2_814:
        mov rsi, qword[rbp - 56]
        movzx edx, byte[rsi]
        mov rax, qword[rbp - 80]
e80_LBB2_815:
        movzx eax, byte[rax]
e80_LBB2_816:
        mov ecx, edx
        sub ecx, eax
        shr edx, 3
        and edx, -15
        shr eax, 2
        and eax, -30
        or eax, edx
        mov byte[rsi], cl
        mov edx, ecx
        movzx esi, cl
        shr ecx, 1
        and ecx, 68
        or ecx, eax
        shr edx, 8
        mov eax, ecx
        and eax, 7
        lea rdi, [halfcarry_sub_table]
        mov al, byte[rax + rdi]
        shr ecx, 4
        lea rdi, [overflow_sub_table]
        or al, byte[rcx + rdi]
        and dl, 1
        lea rcx, [sz53_table]
        or al, byte[rsi + rcx]
        or al, dl
        or al, 2
        jmp e80_LBB2_1128
e80_LBB2_817:
        movzx ecx, word[r10]
e80_LBB2_818:
        mov eax, r12d
        cmp rcx, 16384
        jb e80_LBB2_1170
        mov rax, qword[rbp - 56]
        jmp e80_LBB2_1168
e80_LBB2_820:
        mov rax, qword[rbp - 56]
        movzx eax, byte[rax]
        jmp e80_LBB2_1103
e80_LBB2_821:
        mov rax, qword[rbp - 48]
        test byte[rax], 64
        jne e80_LBB2_636
        jmp e80_LBB2_642
e80_LBB2_822:
        movzx ecx, word[r10]
        mov r9, qword[rbp - 88]
        movzx edx, word[r9]
e80_LBB2_823:
        lea eax, [rdx + rcx]
        shr ecx, 11
        and ecx, 1
        shr edx, 10
        and edx, 2
        or edx, ecx
        mov ecx, eax
        shr ecx, 9
        and ecx, 4
        or ecx, edx
        mov word[r10], ax
        mov rdi, qword[rbp - 48]
        mov dl, byte[rdi]
        and dl, -60
        cmp eax, 65536
        setae sil
        shr eax, 8
        and al, 40
        or al, sil
        lea rsi, [halfcarry_add_table]
        or dl, byte[rcx + rsi]
        or dl, al
        mov byte[rdi], dl
e80_LBB2_824:
        lea eax, [r12 - 11]
        jmp e80_LBB2_1160
e80_LBB2_825:
        mov al, byte[r14 + 22]
        jmp e80_LBB2_1139
e80_LBB2_826:
        mov rsi, qword[rbp - 56]
        movzx ecx, byte[rsi]
        mov rax, qword[rbp - 72]
e80_LBB2_827:
        movzx edx, byte[rax]
e80_LBB2_828:
        lea eax, [rdx + rcx]
        shr ecx, 3
        and ecx, -15
        shr edx, 2
        and edx, -30
        or edx, ecx
        mov ecx, eax
        shr cl, 1
        movzx ecx, cl
        and ecx, 68
        or ecx, edx
        mov byte[rsi], al
        cmp eax, 256
        setae dl
        mov esi, ecx
        and esi, 7
        shr ecx, 4
        lea rdi, [overflow_add_table]
        mov cl, byte[rcx + rdi]
        lea rdi, [halfcarry_add_table]
        or cl, byte[rsi + rdi]
        movzx eax, al
        or cl, dl
        lea rdx, [sz53_table]
        or cl, byte[rax + rdx]
e80_LBB2_829:
        mov rax, qword[rbp - 48]
        mov byte[rax], cl
        jmp e80_LBB2_1159
e80_LBB2_830:
        add esi, 2
        and esi, 127
        or esi, r9d
        mov word[r14 + 36], si
        movzx eax, byte[r13 + rdx]
        add ebx, 2
        mov word[r14 + 32], bx
        cmp eax, 255
        je e80_LBB2_1837
        cmp eax, 1
        je e80_LBB2_1722
        cmp eax, 2
        je e80_LBB2_1901
        cmp eax, 3
        je e80_LBB2_1733
        cmp eax, 4
        je e80_LBB2_1723
        cmp eax, 5
        je e80_LBB2_1742
        cmp eax, 6
        je e80_LBB2_1729
        cmp eax, 7
        je e80_LBB2_2042
        cmp eax, 8
        je e80_LBB2_2013
        cmp eax, 9
        je e80_LBB2_1749
        cmp eax, 10
        je e80_LBB2_2040
        cmp eax, 11
        je e80_LBB2_2060
        cmp eax, 12
        je e80_LBB2_2071
        cmp eax, 13
        je e80_LBB2_2012
        cmp eax, 14
        je e80_LBB2_2051
        cmp eax, 15
        je e80_LBB2_1724
        cmp eax, 16
        je e80_LBB2_1725
        cmp eax, 17
        je e80_LBB2_2006
        cmp eax, 18
        je e80_LBB2_1726
        cmp eax, 19
        je e80_LBB2_2069
        cmp eax, 20
        je e80_LBB2_1827
        cmp eax, 21
        je e80_LBB2_2020
        cmp eax, 22
        je e80_LBB2_1728
        cmp eax, 23
        je e80_LBB2_1872
        cmp eax, 24
        je e80_LBB2_1903
        cmp eax, 25
        je e80_LBB2_1855
        cmp eax, 26
        je e80_LBB2_2067
        cmp eax, 27
        je e80_LBB2_1772
        cmp eax, 28
        je e80_LBB2_1797
        cmp eax, 29
        je e80_LBB2_2049
        cmp eax, 30
        je e80_LBB2_1900
        cmp eax, 31
        je e80_LBB2_1750
        cmp eax, 32
        je e80_LBB2_1730
        cmp eax, 33
        je e80_LBB2_1727
        cmp eax, 34
        je e80_LBB2_1752
        cmp eax, 35
        je e80_LBB2_1731
        cmp eax, 36
        je e80_LBB2_2028
        cmp eax, 37
        je e80_LBB2_2057
        cmp eax, 38
        je e80_LBB2_2059
        cmp eax, 39
        je e80_LBB2_1858
        cmp eax, 40
        je e80_LBB2_1798
        cmp eax, 41
        je e80_LBB2_1905
        cmp eax, 42
        je e80_LBB2_2023
        cmp eax, 43
        je e80_LBB2_1775
        cmp eax, 44
        je e80_LBB2_1773
        cmp eax, 45
        je e80_LBB2_1736
        cmp eax, 46
        je e80_LBB2_1735
        cmp eax, 47
        je e80_LBB2_2037
        cmp eax, 48
        je e80_LBB2_1737
        cmp eax, 49
        je e80_LBB2_1967
        cmp eax, 50
        je e80_LBB2_1793
        cmp eax, 51
        je e80_LBB2_1836
        cmp eax, 52
        je e80_LBB2_1739
        cmp eax, 53
        je e80_LBB2_1977
        cmp eax, 54
        je e80_LBB2_1973
        cmp eax, 55
        je e80_LBB2_1999
        cmp eax, 56
        je e80_LBB2_1994
        cmp eax, 57
        je e80_LBB2_1946
        cmp eax, 58
        je e80_LBB2_1862
        cmp eax, 59
        je e80_LBB2_1988
        cmp eax, 60
        je e80_LBB2_1987
        cmp eax, 61
        je e80_LBB2_1740
        cmp eax, 62
        je e80_LBB2_2017
        cmp eax, 63
        je e80_LBB2_2004
        cmp eax, 64
        je e80_LBB2_1741
        cmp eax, 65
        je e80_LBB2_1790
        cmp eax, 66
        je e80_LBB2_1732
        cmp eax, 67
        je e80_LBB2_2014
        cmp eax, 68
        je e80_LBB2_2021
        cmp eax, 69
        je e80_LBB2_1760
        cmp eax, 70
        je e80_LBB2_1854
        cmp eax, 71
        je e80_LBB2_1751
        cmp eax, 72
        je e80_LBB2_1764
        cmp eax, 73
        je e80_LBB2_2008
        cmp eax, 74
        je e80_LBB2_1746
        cmp eax, 75
        je e80_LBB2_1734
        cmp eax, 76
        je e80_LBB2_1753
        cmp eax, 77
        je e80_LBB2_2011
        cmp eax, 78
        je e80_LBB2_1791
        cmp eax, 79
        je e80_LBB2_1833
        cmp eax, 80
        je e80_LBB2_1743
        cmp eax, 81
        je e80_LBB2_1947
        cmp eax, 82
        je e80_LBB2_1908
        cmp eax, 83
        je e80_LBB2_1995
        cmp eax, 84
        je e80_LBB2_1906
        cmp eax, 85
        je e80_LBB2_1800
        cmp eax, 86
        je e80_LBB2_1762
        cmp eax, 87
        je e80_LBB2_1785
        cmp eax, 88
        je e80_LBB2_1768
        cmp eax, 89
        je e80_LBB2_1738
        cmp eax, 90
        je e80_LBB2_2045
        cmp eax, 91
        je e80_LBB2_2029
        cmp eax, 92
        je e80_LBB2_2041
        cmp eax, 93
        je e80_LBB2_1998
        cmp eax, 94
        je e80_LBB2_1799
        cmp eax, 95
        je e80_LBB2_1765
        cmp eax, 96
        je e80_LBB2_1774
        cmp eax, 97
        je e80_LBB2_2032
        cmp eax, 98
        je e80_LBB2_1747
        cmp eax, 99
        je e80_LBB2_1776
        cmp eax, 100
        je e80_LBB2_1783
        cmp eax, 101
        je e80_LBB2_1970
        cmp eax, 102
        je e80_LBB2_1865
        cmp eax, 103
        je e80_LBB2_1787
        cmp eax, 104
        je e80_LBB2_1801
        cmp eax, 105
        je e80_LBB2_1866
        cmp eax, 106
        je e80_LBB2_1755
        cmp eax, 107
        je e80_LBB2_1819
        cmp eax, 108
        je e80_LBB2_1756
        cmp eax, 109
        je e80_LBB2_1989
        cmp eax, 110
        je e80_LBB2_1939
        cmp eax, 111
        je e80_LBB2_1910
        cmp eax, 112
        je e80_LBB2_1803
        cmp eax, 113
        je e80_LBB2_1956
        cmp eax, 114
        je e80_LBB2_1985
        cmp eax, 115
        je e80_LBB2_2025
        cmp eax, 116
        je e80_LBB2_1818
        cmp eax, 117
        je e80_LBB2_1759
        cmp eax, 118
        je e80_LBB2_1767
        cmp eax, 119
        je e80_LBB2_1943
        cmp eax, 120
        je e80_LBB2_1823
        cmp eax, 121
        je e80_LBB2_1979
        cmp eax, 122
        je e80_LBB2_2001
        cmp eax, 123
        je e80_LBB2_1748
        cmp eax, 124
        je e80_LBB2_1744
        cmp eax, 125
        je e80_LBB2_1824
        cmp eax, 126
        je e80_LBB2_1839
        cmp eax, 127
        je e80_LBB2_1914
        cmp eax, 128
        je e80_LBB2_1850
        cmp eax, 129
        je e80_LBB2_1913
        cmp eax, 130
        je e80_LBB2_1868
        cmp eax, 131
        je e80_LBB2_1948
        cmp eax, 132
        je e80_LBB2_1745
        cmp eax, 133
        je e80_LBB2_1761
        cmp eax, 134
        je e80_LBB2_1842
        cmp eax, 135
        je e80_LBB2_1778
        cmp eax, 136
        je e80_LBB2_1919
        cmp eax, 137
        je e80_LBB2_1921
        cmp eax, 138
        je e80_LBB2_1835
        cmp eax, 139
        je e80_LBB2_1933
        cmp eax, 140
        je e80_LBB2_1918
        cmp eax, 141
        je e80_LBB2_1802
        cmp eax, 142
        je e80_LBB2_1805
        cmp eax, 143
        je e80_LBB2_1920
        cmp eax, 144
        je e80_LBB2_1942
        cmp eax, 145
        je e80_LBB2_1758
        cmp eax, 146
        je e80_LBB2_1766
        cmp eax, 147
        je e80_LBB2_1804
        cmp eax, 148
        je e80_LBB2_1812
        cmp eax, 149
        je e80_LBB2_1771
        cmp eax, 150
        je e80_LBB2_1780
        cmp eax, 151
        je e80_LBB2_1960
        cmp eax, 152
        je e80_LBB2_1963
        cmp eax, 153
        je e80_LBB2_1796
        cmp eax, 154
        je e80_LBB2_1966
        cmp eax, 155
        je e80_LBB2_1975
        cmp eax, 156
        je e80_LBB2_2003
        cmp eax, 157
        je e80_LBB2_1875
        cmp eax, 158
        je e80_LBB2_1990
        cmp eax, 159
        je e80_LBB2_1779
        cmp eax, 160
        je e80_LBB2_1971
        cmp eax, 161
        je e80_LBB2_1879
        cmp eax, 162
        je e80_LBB2_1788
        cmp eax, 163
        je e80_LBB2_1874
        cmp eax, 164
        je e80_LBB2_1770
        cmp eax, 165
        je e80_LBB2_1982
        cmp eax, 166
        je e80_LBB2_1983
        cmp eax, 167
        je e80_LBB2_1792
        cmp eax, 168
        je e80_LBB2_1957
        cmp eax, 169
        je e80_LBB2_1917
        cmp eax, 170
        je e80_LBB2_1915
        cmp eax, 171
        je e80_LBB2_1763
        cmp eax, 172
        je e80_LBB2_1769
        cmp eax, 173
        je e80_LBB2_1840
        cmp eax, 174
        je e80_LBB2_1844
        cmp eax, 175
        je e80_LBB2_1808
        cmp eax, 176
        je e80_LBB2_1777
        cmp eax, 177
        je e80_LBB2_1964
        cmp eax, 178
        je e80_LBB2_1786
        cmp eax, 179
        je e80_LBB2_1882
        cmp eax, 180
        je e80_LBB2_1815
        cmp eax, 181
        je e80_LBB2_1959
        cmp eax, 182
        je e80_LBB2_1954
        cmp eax, 183
        je e80_LBB2_1944
        cmp eax, 184
        je e80_LBB2_1809
        cmp eax, 185
        je e80_LBB2_1782
        cmp eax, 186
        je e80_LBB2_1820
        cmp eax, 187
        je e80_LBB2_1968
        cmp eax, 188
        je e80_LBB2_1826
        cmp eax, 189
        je e80_LBB2_1807
        cmp eax, 190
        je e80_LBB2_1886
        cmp eax, 191
        je e80_LBB2_1852
        cmp eax, 192
        je e80_LBB2_1869
        cmp eax, 193
        je e80_LBB2_1888
        cmp eax, 194
        je e80_LBB2_1884
        cmp eax, 195
        je e80_LBB2_1851
        cmp eax, 196
        je e80_LBB2_1926
        cmp eax, 197
        je e80_LBB2_1838
        cmp eax, 198
        je e80_LBB2_1924
        cmp eax, 199
        je e80_LBB2_1814
        cmp eax, 200
        je e80_LBB2_1945
        cmp eax, 201
        je e80_LBB2_1938
        cmp eax, 202
        je e80_LBB2_1811
        cmp eax, 203
        je e80_LBB2_1950
        cmp eax, 204
        je e80_LBB2_1962
        cmp eax, 205
        je e80_LBB2_1789
        cmp eax, 206
        je e80_LBB2_1846
        cmp eax, 207
        je e80_LBB2_1834
        cmp eax, 208
        je e80_LBB2_1813
        cmp eax, 209
        je e80_LBB2_1952
        cmp eax, 210
        je e80_LBB2_1907
        cmp eax, 211
        je e80_LBB2_1829
        cmp eax, 212
        je e80_LBB2_1795
        cmp eax, 213
        je e80_LBB2_1927
        cmp eax, 214
        je e80_LBB2_1880
        cmp eax, 215
        je e80_LBB2_1849
        cmp eax, 216
        je e80_LBB2_1922
        cmp eax, 217
        je e80_LBB2_1935
        cmp eax, 218
        je e80_LBB2_1810
        cmp eax, 219
        je e80_LBB2_1817
        cmp eax, 220
        je e80_LBB2_1816
        cmp eax, 221
        je e80_LBB2_1822
        cmp eax, 222
        je e80_LBB2_1831
        cmp eax, 223
        je e80_LBB2_1899
        cmp eax, 224
        je e80_LBB2_1876
        cmp eax, 225
        je e80_LBB2_1898
        cmp eax, 226
        je e80_LBB2_1932
        cmp eax, 227
        je e80_LBB2_1930
        cmp eax, 228
        je e80_LBB2_1821
        cmp eax, 229
        je e80_LBB2_1937
        cmp eax, 230
        je e80_LBB2_1860
        cmp eax, 231
        je e80_LBB2_1863
        cmp eax, 232
        je e80_LBB2_1928
        cmp eax, 233
        je e80_LBB2_1916
        cmp eax, 234
        je e80_LBB2_1890
        cmp eax, 235
        je e80_LBB2_1883
        cmp eax, 236
        je e80_LBB2_1923
        cmp eax, 237
        je e80_LBB2_1894
        cmp eax, 238
        je e80_LBB2_1877
        cmp eax, 239
        je e80_LBB2_1825
        cmp eax, 240
        je e80_LBB2_1867
        cmp eax, 241
        je e80_LBB2_1830
        cmp eax, 242
        je e80_LBB2_1891
        cmp eax, 243
        je e80_LBB2_1853
        cmp eax, 244
        je e80_LBB2_1841
        cmp eax, 245
        je e80_LBB2_1895
        cmp eax, 246
        je e80_LBB2_1856
        cmp eax, 247
        je e80_LBB2_1896
        cmp eax, 248
        je e80_LBB2_1871
        cmp eax, 249
        je e80_LBB2_1892
        cmp eax, 250
        je e80_LBB2_1885
        cmp eax, 251
        je e80_LBB2_1848
        cmp eax, 252
        je e80_LBB2_1870
        cmp eax, 253
        je e80_LBB2_1864
        cmp eax, 254
        jne e80_LBB2_1873
        movzx ecx, word[r10]
        mov eax, r12d
        cmp rcx, 16384
        jb e80_LBB2_1993
        or byte[r13 + rcx], -128
        jmp e80_LBB2_1992
e80_LBB2_1087:
        movzx eax, word[r14 + 34]
        mov cl, byte[r13 + rax]
        mov byte[r14 + 24], cl
        lea ecx, [rax + 1]
        mov word[r14 + 34], cx
        movzx ecx, cx
        mov cl, byte[r13 + rcx]
        mov byte[r14 + 25], cl
e80_LBB2_1088:
        add eax, 2
        mov word[r14 + 34], ax
        lea eax, [r12 - 10]
        jmp e80_LBB2_1191
e80_LBB2_1089:
        movzx eax, word[r10]
        mov rdx, qword[rbp - 56]
        mov cl, byte[rdx]
        or cl, byte[r13 + rax]
        movzx eax, cl
        mov byte[rdx], al
e80_LBB2_1090:
        lea rcx, [sz53p_table]
        mov al, byte[rax + rcx]
        jmp e80_LBB2_1130
e80_LBB2_1091:
        movzx ecx, word[r10]
        mov eax, r12d
        cmp rcx, 16384
        jb e80_LBB2_1170
        mov rax, qword[rbp - 64]
        jmp e80_LBB2_1168
e80_LBB2_1093:
        mov rcx, qword[rbp - 56]
        mov al, byte[rcx]
        mov rdx, qword[rbp - 80]
e80_LBB2_1094:
        xor al, byte[rdx]
e80_LBB2_1095:
        mov byte[rcx], al
        movzx eax, al
        jmp e80_LBB2_1103
e80_LBB2_1096:
        mov rcx, qword[rbp - 56]
        mov al, byte[rcx]
        or al, byte[r10]
        jmp e80_LBB2_1102
e80_LBB2_1097:
        mov rdx, qword[rbp - 56]
        movzx eax, byte[rdx]
        and eax, -120
        mov ecx, eax
        shr ecx, 3
        shr eax, 2
        or eax, ecx
        mov byte[rdx], 0
        mov ecx, eax
        and ecx, 3
        lea rdx, [halfcarry_sub_table]
        mov cl, byte[rcx + rdx]
        shr eax, 4
        lea rdx, [overflow_sub_table]
        or cl, byte[rax + rdx]
        or cl, byte[sz53_table]
        or cl, 2
        jmp e80_LBB2_829
e80_LBB2_1098:
        mov rax, qword[rbp - 48]
        test byte[rax], 64
        jne e80_LBB2_599
e80_LBB2_658:
        add ebx, 3
e80_LBB2_665:
        mov word[r11], bx
e80_LBB2_666:
        lea eax, [r12 - 10]
        jmp e80_LBB2_1160
e80_LBB2_599:
        movzx eax, byte[r13 + rdx]
        lea ecx, [rbx + 2]
        mov word[r11], cx
        movzx ecx, cx
        movzx ecx, byte[r13 + rcx]
        add ebx, 3
        mov word[r11], bx
        mov r9, qword[rbp - 88]
        movzx edx, word[r9]
        dec edx
        mov word[r9], dx
        cmp dx, 16384
        jb e80_LBB2_601
        mov rsi, r13
        movzx edx, dx
        mov byte[rsi + rdx], bh
        movzx edx, word[r9]
e80_LBB2_601:
        dec edx
        mov word[r9], dx
        cmp dx, 16384
        jb e80_LBB2_603
        mov sil, byte[r14 + 32]
        mov rdi, qword[r14 + 8]
        movzx edx, dx
        mov byte[rdi + rdx], sil
e80_LBB2_603:
        movzx ecx, cx
        shl ecx, 8
        movzx eax, ax
        or eax, ecx
        mov word[r11], ax
        add dword[r15], -17
        jmp e80_LBB2_4
e80_LBB2_1099:
        mov rdi, qword[rbp - 56]
        movzx edx, byte[rdi]
        mov rax, qword[rbp - 80]
        jmp e80_LBB2_1117
e80_LBB2_1100:
        mov rcx, qword[rbp - 56]
        mov al, byte[rcx]
        mov rdx, qword[rbp - 64]
e80_LBB2_1101:
        or al, byte[rdx]
e80_LBB2_1102:
        movzx eax, al
        mov byte[rcx], al
e80_LBB2_1103:
        lea rcx, [sz53p_table]
        mov al, byte[rax + rcx]
        jmp e80_LBB2_1128
e80_LBB2_1104:
        movzx edx, byte[r14 + 21]
        movzx eax, byte[r14 + 25]
        jmp e80_LBB2_1146
e80_LBB2_1105:
        movzx eax, byte[r13 + rdx]
        lea ecx, [rbx + 2]
        mov word[r11], cx
        movzx ecx, cx
        add ebx, 3
        movzx ecx, byte[r13 + rcx]
        mov word[r11], bx
        shl ecx, 8
        or ecx, eax
        mov r9, qword[rbp - 88]
        mov word[r9], cx
        jmp e80_LBB2_666
e80_LBB2_1106:
        mov rax, qword[rbp - 56]
        movzx edx, byte[rax]
        mov rax, qword[rbp - 72]
e80_LBB2_1107:
        movzx ecx, byte[rax]
e80_LBB2_1108:
        mov eax, edx
        sub eax, ecx
        shr edx, 3
        and edx, -15
        mov esi, ecx
        shr esi, 2
        and esi, -30
        or esi, edx
        mov edi, eax
        shr edi, 1
        and edi, 68
        or edi, esi
        xor edx, edx
        test ax, -257
        sete dl
        shl edx, 6
        or edx, 2
        bt eax, 8
        push 3
        pop rsi
        cmovb edx, esi
        mov esi, edi
        and esi, 7
        shr edi, 4
        lea r8, [overflow_sub_table]
        movzx edi, byte[rdi + r8]
        and ecx, 40
        and eax, 128
        or eax, edi
        lea rdi, [halfcarry_sub_table]
        movzx esi, byte[rsi + rdi]
        or esi, ecx
        or esi, eax
        or esi, edx
        mov rax, qword[rbp - 48]
        mov byte[rax], sil
        jmp e80_LBB2_1159
e80_LBB2_1109:
        mov al, byte[r14 + 26]
        jmp e80_LBB2_1174
e80_LBB2_1110:
        mov rax, qword[rbp - 80]
e80_LBB2_1111:
        movzx eax, byte[rax]
        jmp e80_LBB2_1126
e80_LBB2_1112:
        mov al, byte[r13 + rdx]
        add ebx, 2
        mov word[r11], bx
        movzx edx, word[r10]
        mov ecx, r12d
        cmp rdx, 16384
        jb e80_LBB2_1114
        mov byte[r13 + rdx], al
        mov ecx, dword[r15]
e80_LBB2_1114:
        add ecx, -10
e80_LBB2_1115:
        mov dword[r15], ecx
        jmp e80_LBB2_4
e80_LBB2_1116:
        mov rdi, qword[rbp - 56]
        movzx edx, byte[rdi]
        mov rax, qword[rbp - 72]
e80_LBB2_1117:
        movzx eax, byte[rax]
e80_LBB2_488:
        mov r8, qword[rbp - 48]
        movzx esi, byte[r8]
        and esi, 1
        add esi, eax
        mov ecx, edx
        sub ecx, esi
        shr edx, 3
        and edx, -15
        shr eax, 2
        and eax, -30
        or eax, edx
        mov byte[rdi], cl
        mov edx, ecx
        movzx esi, cl
        shr ecx, 1
        and ecx, 68
        or ecx, eax
        shr edx, 8
        mov eax, ecx
        and eax, 7
        lea rdi, [halfcarry_sub_table]
        mov al, byte[rax + rdi]
        shr ecx, 4
        lea rdi, [overflow_sub_table]
        or al, byte[rcx + rdi]
        and dl, 1
        lea rcx, [sz53_table]
        or al, byte[rsi + rcx]
        or al, dl
e80_LBB2_489:
        or al, 2
e80_LBB2_490:
        mov byte[r8], al
        jmp e80_LBB2_1159
e80_LBB2_1118:
        movzx eax, word[r10]
        mov cl, byte[r13 + rax]
        mov r9, qword[rbp - 48]
        mov dl, byte[r9]
        and dl, 1
        test cl, 15
        sete sil
        shl sil, 4
        or sil, dl
        or sil, 2
        mov byte[r9], sil
        dec cl
        cmp cl, 127
        sete dl
        shl dl, 2
        movzx edi, cl
        lea r8, [sz53_table]
        or dl, byte[rdi + r8]
        or dl, sil
        mov byte[r9], dl
e80_LBB2_1119:
        mov edx, r12d
        cmp rax, 16384
        jb e80_LBB2_1121
        mov byte[r13 + rax], cl
        mov edx, dword[r15]
e80_LBB2_1121:
        add edx, -11
e80_LBB2_432:
        mov dword[r15], edx
        jmp e80_LBB2_4
e80_LBB2_1122:
        mov rax, qword[rbp - 64]
e80_LBB2_1123:
        mov al, byte[rax]
e80_LBB2_1124:
        mov rcx, qword[rbp - 56]
        jmp e80_LBB2_1158
e80_LBB2_1125:
        movzx eax, byte[r10]
e80_LBB2_1126:
        mov rdx, qword[rbp - 56]
        movzx ecx, byte[rdx]
        and ecx, eax
        mov byte[rdx], cl
        lea rax, [sz53p_table]
        mov al, byte[rcx + rax]
e80_LBB2_1127:
        or al, 16
e80_LBB2_1128:
        mov rcx, qword[rbp - 48]
e80_LBB2_1158:
        mov byte[rcx], al
e80_LBB2_1159:
        lea eax, [r12 - 4]
        jmp e80_LBB2_1160
e80_LBB2_1129:
        movzx eax, word[r10]
        movzx eax, byte[r13 + rax]
        mov rdx, qword[rbp - 56]
        movzx ecx, byte[rdx]
        and ecx, eax
        mov byte[rdx], cl
        lea rax, [sz53p_table]
        mov al, byte[rcx + rax]
        or al, 16
e80_LBB2_1130:
        mov rcx, qword[rbp - 48]
        jmp e80_LBB2_1201
e80_LBB2_1131:
        movzx ecx, word[r10]
        mov eax, r12d
        cmp rcx, 16384
        jb e80_LBB2_1170
        mov al, byte[r14 + 25]
        mov byte[r13 + rcx], al
        mov eax, dword[r14 + 60]
        jmp e80_LBB2_1170
e80_LBB2_1133:
        mov rdx, qword[rbp - 56]
        jmp e80_LBB2_1207
e80_LBB2_1134:
        mov r9, qword[rbp - 88]
        dec word[r9]
        jmp e80_LBB2_1205
e80_LBB2_1135:
        movzx eax, word[r10]
        movzx eax, byte[r13 + rax]
        mov rdi, qword[rbp - 56]
        movzx edx, byte[rdi]
        mov r8, qword[rbp - 48]
        movzx esi, byte[r8]
        and esi, 1
        add esi, eax
        mov ecx, edx
        sub ecx, esi
        shr edx, 3
        and edx, -15
        shr eax, 2
        and eax, -30
        or eax, edx
        mov byte[rdi], cl
        mov edx, ecx
        movzx esi, cl
        shr ecx, 1
        and ecx, 68
        or ecx, eax
        shr edx, 8
        mov eax, ecx
        and eax, 7
        lea rdi, [halfcarry_sub_table]
        mov al, byte[rax + rdi]
        shr ecx, 4
        lea rdi, [overflow_sub_table]
        or al, byte[rcx + rdi]
        and dl, 1
        lea rcx, [sz53_table]
        or al, byte[rsi + rcx]
        or al, dl
        or al, 2
        mov byte[r8], al
        jmp e80_LBB2_1202
e80_LBB2_1136:
        mov rax, qword[rbp - 48]
        test byte[rax], 1
        je e80_LBB2_650
e80_LBB2_1137:
        movsx eax, byte[r13 + rdx]
        add eax, ebx
        add eax, 2
        mov word[r11], ax
e80_LBB2_1325:
        lea eax, [r12 - 12]
        jmp e80_LBB2_1160
e80_LBB2_1138:
        mov al, byte[r14 + 24]
e80_LBB2_1139:
        mov byte[r14 + 25], al
        jmp e80_LBB2_1190
e80_LBB2_1140:
        mov al, byte[r10]
e80_LBB2_1141:
        mov rcx, qword[rbp - 72]
        jmp e80_LBB2_1158
e80_LBB2_1142:
        mov rcx, qword[rbp - 48]
        mov al, byte[rcx]
        and al, -60
        inc al
        jmp e80_LBB2_1158
e80_LBB2_1143:
        mov al, byte[r14 + 25]
e80_LBB2_1144:
        mov byte[r14 + 21], al
        jmp e80_LBB2_1190
e80_LBB2_1145:
        movzx edx, byte[r14 + 21]
        movzx eax, byte[r14 + 27]
e80_LBB2_1146:
        movzx esi, byte[r14 + 20]
        and esi, 1
        add esi, eax
        mov ecx, edx
        sub ecx, esi
e80_LBB2_1147:
        shr edx, 3
        and edx, -15
        shr eax, 2
        and eax, -30
        or eax, edx
        mov byte[r14 + 21], cl
        mov edx, ecx
        movzx esi, cl
        shr ecx, 1
        and ecx, 68
        or ecx, eax
        shr edx, 8
        mov eax, ecx
        and eax, 7
        lea rdi, [halfcarry_sub_table]
        mov al, byte[rax + rdi]
        shr ecx, 4
        lea rdi, [overflow_sub_table]
        or al, byte[rcx + rdi]
        and dl, 1
        lea rcx, [sz53_table]
        or al, byte[rsi + rcx]
        or al, dl
        or al, 2
        jmp e80_LBB2_1189
e80_LBB2_1148:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        mov ecx, eax
        and cl, -60
        test al, 1
        push 16
        pop rax
        push 1
        pop rdx
        cmove eax, edx
        mov rdx, qword[rbp - 56]
        mov dl, byte[rdx]
        and dl, 40
        or dl, cl
        or dl, al
        mov byte[rsi], dl
        jmp e80_LBB2_1159
e80_LBB2_1149:
        movzx eax, byte[r13 + rdx]
        lea ecx, [rbx + 2]
        mov word[r11], cx
        movzx ecx, cx
        add ebx, 3
        movzx ecx, byte[r13 + rcx]
        mov word[r11], bx
        shl ecx, 8
        or ecx, eax
        mov rax, qword[rbp - 72]
e80_LBB2_1150:
        mov word[rax], cx
        jmp e80_LBB2_666
e80_LBB2_1151:
        mov al, byte[r10]
e80_LBB2_1152:
        mov rcx, qword[rbp - 64]
        jmp e80_LBB2_1158
e80_LBB2_1153:
        mov rdi, qword[rbp - 48]
        mov al, byte[rdi]
        and al, 1
        mov rsi, qword[rbp - 64]
        jmp e80_LBB2_1183
e80_LBB2_1154:
        movzx eax, word[r14 + 20]
        movzx ecx, word[r14 + 38]
        mov word[r14 + 20], cx
        mov word[r14 + 38], ax
        jmp e80_LBB2_1190
e80_LBB2_1155:
        mov rax, qword[rbp - 72]
e80_LBB2_1156:
        mov al, byte[rax]
e80_LBB2_1157:
        mov rcx, qword[rbp - 80]
        jmp e80_LBB2_1158
e80_LBB2_1161:
        add ebx, 2
        mov word[r11], bx
        mov al, byte[r13 + rdx]
        jmp e80_LBB2_1200
e80_LBB2_1162:
        mov al, byte[r14 + 20]
        mov cl, byte[r14 + 25]
        and al, 1
        test cl, 15
        sete dl
        shl dl, 4
        or dl, al
        or dl, 2
        mov byte[r14 + 20], dl
        dec cl
        mov byte[r14 + 25], cl
        jmp e80_LBB2_1188
e80_LBB2_1163:
        mov al, byte[r14 + 27]
e80_LBB2_1164:
        mov byte[r14 + 23], al
        jmp e80_LBB2_1190
e80_LBB2_1165:
        movzx eax, byte[r13 + rdx]
        lea ecx, [rbx + 2]
        mov word[r11], cx
        mov edx, 65535
        and ecx, edx
        movzx ecx, byte[r13 + rcx]
        add ebx, 3
        mov word[r11], bx
        shl ecx, 8
        or rcx, rax
        movzx eax, byte[r13 + rcx]
        inc ecx
        and ecx, edx
        movzx ecx, byte[r13 + rcx]
        shl ecx, 8
        or ecx, eax
        mov word[r10], cx
e80_LBB2_1292:
        lea eax, [r12 - 16]
        jmp e80_LBB2_1160
e80_LBB2_1166:
        movzx ecx, word[r10]
        mov eax, r12d
        cmp rcx, 16384
        jb e80_LBB2_1170
        mov rax, qword[rbp - 72]
e80_LBB2_1168:
        mov al, byte[rax]
        mov byte[r13 + rcx], al
e80_LBB2_1169:
        mov eax, dword[r15]
e80_LBB2_1170:
        add eax, -7
        jmp e80_LBB2_1160
e80_LBB2_1171:
        mov al, byte[r14 + 20]
        mov cl, byte[r14 + 27]
        inc cl
        sete dl
        mov byte[r14 + 27], cl
e80_LBB2_1172:
        and al, 1
        cmp cl, -128
        sete sil
        shl sil, 2
        or sil, al
        test cl, 15
        sete al
        shl al, 4
        shl dl, 6
        or dl, sil
        movzx ecx, cl
        lea rsi, [sz53_table]
        or dl, byte[rcx + rsi]
        or dl, al
        mov byte[r14 + 20], dl
        jmp e80_LBB2_1190
e80_LBB2_1173:
        mov al, byte[r14 + 22]
e80_LBB2_1174:
        mov byte[r14 + 27], al
        jmp e80_LBB2_1190
e80_LBB2_1175:
        mov rcx, qword[rbp - 56]
        mov al, byte[rcx]
        not al
        mov byte[rcx], al
        mov rdx, qword[rbp - 48]
        mov cl, byte[rdx]
        and cl, -59
        and al, 40
        or al, cl
        or al, 18
        jmp e80_LBB2_1179
e80_LBB2_1176:
        mov rax, qword[rbp - 64]
        jmp e80_LBB2_1198
e80_LBB2_1177:
        mov al, byte[r14 + 27]
        jmp e80_LBB2_1181
e80_LBB2_1178:
        mov rcx, qword[rbp - 56]
        mov al, byte[rcx]
        rol al, 1
        mov byte[rcx], al
        mov rdx, qword[rbp - 48]
        mov cl, byte[rdx]
        and cl, -60
        and al, 41
        or al, cl
e80_LBB2_1179:
        mov byte[rdx], al
        jmp e80_LBB2_1159
e80_LBB2_1180:
        mov al, byte[r14 + 25]
e80_LBB2_1181:
        mov byte[r14 + 24], al
        jmp e80_LBB2_1190
e80_LBB2_1182:
        mov rdi, qword[rbp - 48]
        mov al, byte[rdi]
        and al, 1
        mov rsi, qword[rbp - 72]
e80_LBB2_1183:
        mov cl, byte[rsi]
        test cl, 15
        sete dl
        shl dl, 4
        or dl, al
        or dl, 2
        mov byte[rdi], dl
        dec cl
        mov byte[rsi], cl
e80_LBB2_1184:
        cmp cl, 127
        sete al
        shl al, 2
        movzx ecx, cl
        lea rsi, [sz53_table]
        or al, byte[rcx + rsi]
        or al, dl
        mov byte[rdi], al
        jmp e80_LBB2_1159
e80_LBB2_1185:
        add ebx, 2
        mov word[r11], bx
        mov al, byte[r13 + rdx]
e80_LBB2_1186:
        mov rcx, qword[rbp - 64]
        jmp e80_LBB2_1201
e80_LBB2_1187:
        mov al, byte[r14 + 20]
        mov cl, byte[r14 + 27]
        and al, 1
        test cl, 15
        sete dl
        shl dl, 4
        or dl, al
        or dl, 2
        mov byte[r14 + 20], dl
        dec cl
        mov byte[r14 + 27], cl
e80_LBB2_1188:
        cmp cl, 127
        sete al
        shl al, 2
        movzx ecx, cl
        lea rsi, [sz53_table]
        or al, byte[rcx + rsi]
        or al, dl
e80_LBB2_1189:
        mov byte[r14 + 20], al
e80_LBB2_1190:
        lea eax, [r12 - 4]
e80_LBB2_1191:
        mov dword[r14 + 60], eax
        jmp e80_LBB2_4
e80_LBB2_1192:
        add ebx, 2
        mov word[r14 + 32], bx
        mov al, byte[r13 + rdx]
e80_LBB2_1193:
        mov byte[r14 + 27], al
e80_LBB2_1194:
        lea eax, [r12 - 7]
        jmp e80_LBB2_1191
e80_LBB2_1195:
        mov rax, qword[rbp - 64]
e80_LBB2_1196:
        dec word[rax]
        jmp e80_LBB2_1205
e80_LBB2_1197:
        mov rax, qword[rbp - 72]
e80_LBB2_1198:
        movzx eax, word[rax]
e80_LBB2_1199:
        mov al, byte[r13 + rax]
e80_LBB2_1200:
        mov rcx, qword[rbp - 56]
e80_LBB2_1201:
        mov byte[rcx], al
e80_LBB2_1202:
        lea eax, [r12 - 7]
        jmp e80_LBB2_1160
e80_LBB2_1203:
        mov rax, qword[rbp - 72]
e80_LBB2_1204:
        inc word[rax]
e80_LBB2_1205:
        lea eax, [r12 - 6]
e80_LBB2_1160:
        mov dword[r15], eax
e80_LBB2_4:
        mov eax, dword[r15]
        cmp eax, r12d
        jl e80_LBB2_6
        add eax, -4
        mov dword[r15], eax
e80_LBB2_6:
        mov r12d, eax
        mov al, byte[r14 + 50]
        test al, al
        je e80_LBB2_1
        dec al
        mov byte[r14 + 50], al
        jmp e80_LBB2_1
e80_LBB2_1206:
        mov rdx, qword[rbp - 64]
e80_LBB2_1207:
        mov al, byte[rdx]
        inc al
        sete cl
        mov byte[rdx], al
e80_LBB2_1208:
        mov rdi, qword[rbp - 48]
        mov dl, byte[rdi]
        and dl, 1
        cmp al, -128
        sete sil
        shl sil, 2
        or sil, dl
        test al, 15
        sete dl
        shl dl, 4
        shl cl, 6
        or cl, sil
        movzx eax, al
        lea rsi, [sz53_table]
        or cl, byte[rax + rsi]
e80_LBB2_355:
        or cl, dl
        mov byte[rdi], cl
        jmp e80_LBB2_1159
e80_LBB2_1209:
        mov ecx, edx
        sub ecx, edi
        shr edx, 3
        and edx, -15
        mov esi, ecx
        shr esi, 1
        and esi, 68
        or esi, edx
        mov byte[r9], cl
        mov edx, ecx
        shr edx, 8
        mov edi, esi
        and edi, 5
        shr esi, 4
        and dl, 1
        lea r8, [halfcarry_sub_table]
        or dl, byte[rdi + r8]
        lea rdi, [overflow_sub_table]
        or dl, byte[rsi + rdi]
        movzx esi, cl
        lea rdi, [sz53_table]
        or dl, byte[rsi + rdi]
        or dl, 2
e80_LBB2_1210:
        mov rsi, qword[rbp - 48]
        mov byte[rsi], dl
        and dl, -6
        or dl, al
        movzx eax, cl
        lea rcx, [parity_table]
        or dl, byte[rax + rcx]
        mov byte[rsi], dl
        jmp e80_LBB2_1159
e80_LBB2_1211:
        add ebx, 2
        mov word[r11], bx
        jmp e80_LBB2_2066
e80_LBB2_1212:
        mov rcx, qword[rbp - 56]
        movzx eax, byte[rcx]
        mov edx, eax
        neg edx
        shr al, 2
        and al, 34
        mov byte[rcx], dl
        mov ecx, edx
        movzx esi, dl
        shr dl, 1
        and dl, 68
        or dl, al
        shr ecx, 8
        movzx eax, dl
        mov edx, eax
        and edx, 6
        lea rdi, [halfcarry_sub_table]
        mov dl, byte[rdx + rdi]
        shr eax, 4
        lea rdi, [overflow_sub_table]
        or dl, byte[rax + rdi]
        and cl, 1
        or dl, cl
        lea rax, [sz53_table]
        or dl, byte[rsi + rax]
        or dl, 2
        mov rax, qword[rbp - 48]
        mov byte[rax], dl
        jmp e80_LBB2_2066
e80_LBB2_1213:
        mov al, byte[r14 + 47]
        mov byte[r14 + 46], al
        movzx eax, word[r14 + 34]
        mov cl, byte[r13 + rax]
        mov byte[r14 + 32], cl
        lea ecx, [rax + 1]
        mov word[r14 + 34], cx
        movzx ecx, cx
        mov cl, byte[r13 + rcx]
        mov byte[r14 + 33], cl
        add eax, 2
        mov word[r14 + 34], ax
        lea eax, [r12 - 14]
        jmp e80_LBB2_1191
e80_LBB2_1214:
        mov byte[r14 + 51], 0
        jmp e80_LBB2_2076
e80_LBB2_1217:
        lea eax, [r12 - 8]
        jmp e80_LBB2_1636
e80_LBB2_1215:
        mov byte[r14 + 51], 2
        jmp e80_LBB2_2076
e80_LBB2_1216:
        mov byte[r14 + 51], 1
        jmp e80_LBB2_2076
e80_LBB2_1471:
        lea edx, [r12 - 4]
        mov dword[r14 + 60], edx
        mov word[r14 + 32], ax
        mov word[r14 + 36], cx
        jmp e80_LBB2_1694
e80_LBB2_1218:
        mov rbx, qword[rbp - 48]
        movzx r8d, byte[rbx]
        and r8d, 1
        movzx edx, word[r10]
        mov rax, qword[rbp - 64]
        jmp e80_LBB2_1276
e80_LBB2_1219:
        lea ecx, [r12 - 4]
        mov dword[r15], ecx
        mov word[r11], ax
        jmp e80_LBB2_4
e80_LBB2_1220:
        movzx edx, byte[r13 + rdx]
        lea eax, [rbx + 3]
        mov word[r11], ax
        movzx eax, ax
        movzx esi, byte[r13 + rax]
        add ebx, 4
        mov word[r11], bx
        movzx eax, word[r10]
        jmp e80_LBB2_1330
e80_LBB2_1221:
        mov byte[r14 + 21], sil
        mov al, byte[r14 + 20]
        and al, 1
        movzx ecx, si
        lea rdx, [sz53_table]
        or al, byte[rcx + rdx]
        cmp byte[r14 + 47], 0
        setne cl
        shl cl, 2
        or cl, al
        mov byte[r14 + 20], cl
        jmp e80_LBB2_1327
e80_LBB2_1222:
        movzx eax, byte[r14 + 21]
        mov word[r14 + 36], ax
        jmp e80_LBB2_1327
e80_LBB2_1223:
        mov rax, qword[rbp - 64]
        movzx eax, word[rax]
        test al, 1
        jne e80_LBB2_1325
        shr eax, 8
        and al, 7
        mov byte[r14 + 70], al
        jmp e80_LBB2_1325
e80_LBB2_1225:
        movzx ecx, word[r10]
        mov rax, qword[rbp - 64]
        jmp e80_LBB2_1319
e80_LBB2_1226:
        test byte[rax], 1
        jne e80_LBB2_1325
        mov al, byte[r14 + 24]
        jmp e80_LBB2_1284
e80_LBB2_1228:
        mov rdi, qword[rbp - 48]
        movzx eax, byte[rdi]
        and eax, 1
        mov ecx, eax
        neg ecx
        movzx ecx, cl
        mov edx, eax
        shl edx, 8
        mov esi, ecx
        sub si, dx
        sete dl
        shl dl, 6
        and cl, -112
        or cl, dl
        or cl, al
        or cl, 2
        mov byte[rdi], cl
        mov word[r10], si
        jmp e80_LBB2_1321
e80_LBB2_1229:
        movzx eax, byte[r13 + rdx]
        lea ecx, [rbx + 3]
        mov word[r11], cx
        mov edx, 65535
        and ecx, edx
        movzx ecx, byte[r13 + rcx]
        add ebx, 4
        mov word[r11], bx
        shl ecx, 8
        or rcx, rax
        movzx eax, byte[r13 + rcx]
        inc ecx
        and ecx, edx
        movzx ecx, byte[r13 + rcx]
        shl ecx, 8
        or ecx, eax
        mov word[r9], cx
        jmp e80_LBB2_1315
e80_LBB2_1230:
        movzx ecx, word[r10]
        movzx edx, word[r9]
        jmp e80_LBB2_1320
e80_LBB2_1231:
        movzx ecx, word[r10]
        mov al, byte[r13 + rcx]
        inc ecx
        mov word[r10], cx
        mov rsi, qword[rbp - 72]
        movzx edx, word[rsi]
        mov ecx, r12d
        cmp rdx, 16384
        jb e80_LBB2_1233
        mov byte[r13 + rdx], al
        movzx edx, word[rsi]
        mov ecx, dword[r15]
e80_LBB2_1233:
        inc edx
        mov word[rsi], dx
        jmp e80_LBB2_1258
e80_LBB2_1234:
        movzx edx, word[r10]
        movzx eax, byte[r13 + rdx]
        mov ecx, r12d
        cmp rdx, 16384
        jb e80_LBB2_1236
        mov rcx, qword[rbp - 56]
        mov cl, byte[rcx]
        and cl, 15
        mov esi, eax
        shl sil, 4
        or sil, cl
        mov byte[r13 + rdx], sil
        mov ecx, dword[r15]
e80_LBB2_1236:
        mov rsi, qword[rbp - 56]
        movzx edx, byte[rsi]
        and edx, -16
        shr eax, 4
        jmp e80_LBB2_1311
e80_LBB2_1237:
        mov qword[rbp - 96], r11
        mov rax, qword[rbp - 64]
        movzx ebx, word[rax]
        mov edi, ebx
        mov qword[rbp - 112], r10
        call Z80InPort
        mov r8, qword[rbp - 112]
        mov r9, qword[rbp - 48]
        mov cl, byte[r9]
        and cl, 1
        mov r10d, ebx
        shr ebx, 8
        test bl, 15
        sete sil
        shl sil, 4
        or sil, cl
        or sil, 2
        mov byte[r9], sil
        dec bl
        mov rsi, qword[rbp - 80]
        mov byte[rsi], bl
        movzx edx, bl
        lea rcx, [sz53_table]
        mov dil, byte[rdx + rcx]
        and dil, -24
        mov byte[r9], dil
        movzx ecx, word[r8]
        cmp rcx, 16384
        jb e80_LBB2_1705
        mov byte[r13 + rcx], al
        mov dil, byte[r9]
        mov rcx, qword[rbp - 64]
        mov r13b, byte[rcx]
        movzx ecx, byte[rsi]
        mov qword[rbp - 104], rcx
        movzx ecx, word[r8]
        mov esi, dword[r15]
        mov r11, qword[rbp - 96]
        mov rbx, r8
        pcmpeqd xmm1, xmm1
        mov rdx, r9
        jmp e80_LBB2_1706
e80_LBB2_1239:
        movzx eax, word[r10]
        mov cl, byte[rsi + rax]
        mov r9, qword[rbp - 48]
        mov dl, byte[r9]
        and dl, 1
        mov r8, qword[rbp - 80]
        mov sil, byte[r8]
        test sil, 15
        sete dil
        shl dil, 4
        or dil, dl
        or dil, 2
        mov byte[r9], dil
        dec sil
        mov byte[r8], sil
        movzx edx, sil
        lea rsi, [sz53_table]
        mov r8b, byte[rdx + rsi]
        mov rdx, qword[rbp - 64]
        movzx edi, word[rdx]
        mov edx, edi
        shr edx, 8
        mov esi, ecx
        and sil, 7
        test dil, 1
        jne e80_LBB2_1241
        mov byte[r14 + 70], sil
e80_LBB2_1241:
        and r8b, -24
        mov r9d, ecx
        shr r9b, 6
        and r9b, 2
        or r9b, r8b
        mov r8d, edi
        neg r8b
        cmp cl, r8b
        seta cl
        mov r8d, ecx
        shl r8b, 4
        or r8b, cl
        or r8b, r9b
        mov r9, qword[rbp - 48]
        mov byte[r9], r8b
        lea ecx, [8*rdi]
        and cl, 56
        or cl, sil
        movzx ecx, cl
        lea rsi, [ioblock_dec1_table]
        mov cl, byte[rcx + rsi]
        lea rsi, [ioblock_2_table]
        xor cl, byte[rdx + rsi]
        or cl, r8b
        mov byte[r9], cl
        dec eax
        jmp e80_LBB2_1291
e80_LBB2_1242:
        mov qword[rbp - 96], r11
        mov rax, qword[rbp - 64]
        movzx ebx, word[rax]
        mov edi, ebx
        mov qword[rbp - 112], r10
        call Z80InPort
        mov r9, qword[rbp - 112]
        mov r10, qword[rbp - 48]
        mov dl, byte[r10]
        and dl, 1
        mov ecx, ebx
        shr ecx, 8
        test cl, 15
        sete sil
        shl sil, 4
        or sil, dl
        or sil, 2
        mov byte[r10], sil
        dec cl
        mov rdx, qword[rbp - 80]
        mov byte[rdx], cl
        movzx edi, cl
        lea rsi, [sz53_table]
        mov r8b, byte[rdi + rsi]
        and r8b, -24
        mov byte[r10], r8b
        movzx esi, word[r9]
        cmp rsi, 16384
        jb e80_LBB2_1707
        mov byte[r13 + rsi], al
        mov r8b, byte[r10]
        mov rcx, qword[rbp - 64]
        mov r13b, byte[rcx]
        mov cl, byte[rdx]
        movzx esi, word[r9]
        mov edx, dword[r15]
        movzx edi, cl
        mov qword[rbp - 104], rdi
        mov rbx, r9
        mov rdi, r10
        jmp e80_LBB2_1708
e80_LBB2_1244:
        mov rax, qword[rbp - 64]
        movzx edi, word[rax]
        mov qword[rbp - 96], r11
        mov rbx, r10
        call Z80InPort
        pcmpeqd xmm1, xmm1
        mov r10, rbx
        mov r11, qword[rbp - 96]
        jmp e80_LBB2_1324
e80_LBB2_1245:
        movzx edx, word[r10]
        mov cl, byte[rsi + rdx]
        mov al, byte[rax]
        mov esi, eax
        shr sil, 3
        and sil, 1
        mov edi, ecx
        shr dil, 2
        and dil, 2
        or dil, sil
        sub al, cl
        sete cl
        mov esi, eax
        shr sil, 1
        and sil, 4
        or sil, dil
        dec edx
        mov word[r10], dx
        mov rdx, qword[rbp - 64]
        dec word[rdx]
        setne dl
        shl cl, 6
        movzx esi, sil
        lea rdi, [halfcarry_sub_table]
        mov sil, byte[rsi + rdi]
        lea edi, [8*rsi]
        sar dil, 7
        add dil, al
        and al, -128
        or al, cl
        mov r8, qword[rbp - 48]
        mov cl, byte[r8]
        and cl, 1
        or al, cl
        shl dl, 2
        or al, dl
        mov ecx, edi
        and cl, 8
        or cl, al
        shl dil, 4
        and dil, 32
        or dil, cl
        or dil, sil
        or dil, 2
        mov byte[r8], dil
        jmp e80_LBB2_1292
e80_LBB2_1246:
        test byte[rax], 1
        jne e80_LBB2_1325
        mov al, byte[r14 + 27]
        jmp e80_LBB2_1284
e80_LBB2_1248:
        mov qword[rbp - 96], r11
        mov rax, qword[rbp - 64]
        movzx ebx, word[rax]
        mov edi, ebx
        mov qword[rbp - 112], r10
        call Z80InPort
        mov r8, qword[rbp - 112]
        mov r9, qword[rbp - 48]
        mov cl, byte[r9]
        and cl, 1
        mov r10d, ebx
        shr ebx, 8
        test bl, 15
        sete sil
        shl sil, 4
        or sil, cl
        or sil, 2
        mov byte[r9], sil
        dec bl
        mov rsi, qword[rbp - 80]
        mov byte[rsi], bl
        movzx edx, bl
        lea rcx, [sz53_table]
        mov dil, byte[rdx + rcx]
        and dil, -24
        mov byte[r9], dil
        movzx ecx, word[r8]
        cmp rcx, 16384
        jb e80_LBB2_1709
        mov byte[r13 + rcx], al
        mov dil, byte[r9]
        mov rcx, qword[rbp - 64]
        mov r13b, byte[rcx]
        movzx ecx, byte[rsi]
        mov qword[rbp - 104], rcx
        movzx ecx, word[r8]
        mov esi, dword[r15]
        mov r11, qword[rbp - 96]
        mov rbx, r8
        pcmpeqd xmm1, xmm1
        mov rdx, r9
        jmp e80_LBB2_1710
e80_LBB2_1250:
        movzx eax, byte[r14 + 48]
        mov byte[r14 + 21], al
        mov cl, byte[r14 + 20]
        and cl, 1
        lea rdx, [sz53_table]
        or cl, byte[rax + rdx]
        cmp byte[r14 + 47], 0
        setne al
        shl al, 2
        or al, cl
        mov byte[r14 + 20], al
        jmp e80_LBB2_1327
e80_LBB2_1251:
        movzx eax, word[r10]
        mov dl, byte[rsi + rax]
        mov r9, qword[rbp - 48]
        mov cl, byte[r9]
        and cl, 1
        mov r8, qword[rbp - 80]
        mov sil, byte[r8]
        test sil, 15
        sete dil
        shl dil, 4
        or dil, cl
        or dil, 2
        mov byte[r9], dil
        dec sil
        mov byte[r8], sil
        movzx ecx, sil
        lea rsi, [sz53_table]
        mov r8b, byte[rcx + rsi]
        mov rcx, qword[rbp - 64]
        movzx ecx, word[rcx]
        mov esi, edx
        and sil, 7
        test cl, 1
        jne e80_LBB2_1253
        mov byte[r14 + 70], sil
e80_LBB2_1253:
        and r8b, -24
        mov edi, ecx
        shr edi, 8
        mov r9d, edx
        shr r9b, 6
        and r9b, 2
        or r9b, r8b
        mov r8b, -2
        sub r8b, cl
        cmp r8b, dl
        setb dl
        mov r8d, edx
        shl r8b, 4
        or r8b, dl
        or r8b, r9b
        mov r9, qword[rbp - 48]
        mov byte[r9], r8b
        lea edx, [8*rcx]
        and dl, 56
        or dl, sil
        movzx edx, dl
        lea rsi, [ioblock_inc1_table]
        mov dl, byte[rdx + rsi]
        lea rsi, [ioblock_2_table]
        xor dl, byte[rdi + rsi]
        or dl, r8b
        mov byte[r9], dl
        inc eax
        jmp e80_LBB2_1264
e80_LBB2_1254:
        mov rax, qword[rbp - 64]
        movzx edi, word[rax]
        mov qword[rbp - 96], r11
        mov rbx, r10
        call Z80InPort
        pcmpeqd xmm1, xmm1
        mov r10, rbx
        mov r11, qword[rbp - 96]
        mov rcx, qword[rbp - 80]
        jmp e80_LBB2_1306
e80_LBB2_1255:
        movzx ecx, word[r10]
        mov al, byte[rsi + rcx]
        dec ecx
        mov word[r10], cx
        mov rdi, qword[rbp - 72]
        movzx edx, word[rdi]
        mov ecx, r12d
        cmp rdx, 16384
        jb e80_LBB2_1257
        mov byte[rsi + rdx], al
        movzx edx, word[rdi]
        mov ecx, dword[r15]
e80_LBB2_1257:
        dec edx
        mov word[rdi], dx
e80_LBB2_1258:
        mov rdx, qword[rbp - 64]
        dec word[rdx]
        setne dl
        mov rsi, qword[rbp - 56]
        add al, byte[rsi]
        mov rdi, qword[rbp - 48]
        mov sil, byte[rdi]
        and sil, -63
        shl dl, 2
        or dl, sil
        mov esi, eax
        and sil, 8
        or sil, dl
        shl al, 4
        and al, 32
        or al, sil
        mov byte[rdi], al
        add ecx, -16
        jmp e80_LBB2_1115
e80_LBB2_1259:
        mov rax, qword[rbp - 64]
        test byte[rax], 1
        jne e80_LBB2_1325
        mov al, byte[r14 + 25]
        jmp e80_LBB2_1284
e80_LBB2_1261:
        movzx eax, word[r10]
        mov dl, byte[rsi + rax]
        mov r9, qword[rbp - 48]
        mov cl, byte[r9]
        and cl, 1
        mov r8, qword[rbp - 80]
        mov sil, byte[r8]
        test sil, 15
        sete dil
        shl dil, 4
        or dil, cl
        or dil, 2
        mov byte[r9], dil
        dec sil
        mov byte[r8], sil
        movzx ecx, sil
        lea rsi, [sz53_table]
        mov r8b, byte[rcx + rsi]
        mov rcx, qword[rbp - 64]
        movzx ecx, word[rcx]
        mov esi, edx
        and sil, 7
        test cl, 1
        jne e80_LBB2_1263
        mov byte[r14 + 70], sil
e80_LBB2_1263:
        and r8b, -24
        mov edi, ecx
        shr edi, 8
        mov r9d, edx
        shr r9b, 6
        and r9b, 2
        or r9b, r8b
        mov r8d, ecx
        neg r8b
        cmp dl, r8b
        seta dl
        mov r8d, edx
        shl r8b, 4
        or r8b, dl
        or r8b, r9b
        mov r9, qword[rbp - 48]
        mov byte[r9], r8b
        lea edx, [8*rcx]
        and dl, 56
        or dl, sil
        movzx edx, dl
        lea rsi, [ioblock_dec1_table]
        mov dl, byte[rdx + rsi]
        lea rsi, [ioblock_2_table]
        xor dl, byte[rdi + rsi]
        or dl, r8b
        mov byte[r9], dl
        dec eax
e80_LBB2_1264:
        mov word[r10], ax
        mov eax, r12d
        cmp cx, 256
        jb e80_LBB2_1280
        mov word[r11], bx
        lea eax, [r12 - 5]
        jmp e80_LBB2_1280
e80_LBB2_1266:
        mov rdx, qword[rbp - 72]
        mov rcx, qword[rdx]
        mov eax, ecx
        shr eax, 16
        mov al, byte[rsi + rax]
        cmp cx, 16384
        jb e80_LBB2_1712
        movzx ecx, cx
        mov byte[rsi + rcx], al
        movq xmm0, qword[rdx]
        mov ecx, dword[r15]
        jmp e80_LBB2_1713
e80_LBB2_1268:
        movzx edi, word[r14 + 22]
        mov qword[rbp - 96], r11
        mov rbx, r10
        call Z80InPort
        pcmpeqd xmm1, xmm1
        mov r10, rbx
        mov r11, qword[rbp - 96]
        mov byte[r14 + 27], al
        jmp e80_LBB2_1286
e80_LBB2_1269:
        movzx edx, word[r10]
        mov dil, byte[rsi + rdx]
        mov rax, qword[rbp - 56]
        mov al, byte[rax]
        mov esi, eax
        shr sil, 3
        and sil, 1
        mov ecx, edi
        and cl, 8
        mov r8d, ecx
        shr r8b, 2
        shr cl, 1
        or cl, r8b
        or cl, sil
        inc edx
        mov word[r10], dx
        mov rdx, qword[rbp - 64]
        dec word[rdx]
        mov rbx, qword[rbp - 48]
        mov dl, byte[rbx]
        setne sil
        and dl, 1
        shl sil, 2
        sub al, dil
        sete dil
        shl dil, 6
        movzx ecx, cl
        lea r8, [halfcarry_sub_table]
        mov cl, byte[rcx + r8]
        lea r8d, [8*rcx]
        sar r8b, 7
        add r8b, al
        and al, -128
        or al, dil
        or al, dl
        or al, sil
        mov edx, r8d
        and dl, 8
        or dl, al
        shl r8b, 4
        and r8b, 32
        or r8b, dl
        or r8b, cl
        or r8b, 2
        mov byte[rbx], r8b
        jmp e80_LBB2_1292
e80_LBB2_1270:
        test byte[rax], 1
        jne e80_LBB2_1325
        mov al, byte[r14 + 26]
        jmp e80_LBB2_1284
e80_LBB2_1272:
        movzx ecx, word[r10]
        mov dl, byte[rsi + rcx]
        mov al, byte[rax]
        mov esi, eax
        shr sil, 3
        and sil, 1
        mov edi, edx
        shr dil, 2
        and dil, 2
        or dil, sil
        sub al, dl
        sete dl
        mov esi, eax
        shr sil, 1
        and sil, 4
        or sil, dil
        dec ecx
        mov word[r10], cx
        mov rcx, qword[rbp - 64]
        dec word[rcx]
        mov r13, qword[rbp - 48]
        mov dil, byte[r13]
        setne r8b
        and dil, 1
        shl r8b, 2
        shl dl, 6
        mov ecx, eax
        and cl, -128
        or cl, dl
        or cl, dil
        or cl, r8b
        movzx edx, sil
        jmp e80_LBB2_1278
e80_LBB2_1273:
        mov qword[rbp - 96], r11
        mov rax, qword[rbp - 64]
        movzx ebx, word[rax]
        mov edi, ebx
        mov qword[rbp - 112], r10
        call Z80InPort
        mov r9, qword[rbp - 112]
        mov r10, qword[rbp - 48]
        mov dl, byte[r10]
        and dl, 1
        mov ecx, ebx
        shr ecx, 8
        test cl, 15
        sete sil
        shl sil, 4
        or sil, dl
        or sil, 2
        mov byte[r10], sil
        dec cl
        mov rdx, qword[rbp - 80]
        mov byte[rdx], cl
        movzx edi, cl
        lea rsi, [sz53_table]
        mov r8b, byte[rdi + rsi]
        and r8b, -24
        mov byte[r10], r8b
        movzx esi, word[r9]
        cmp rsi, 16384
        jb e80_LBB2_1714
        mov byte[r13 + rsi], al
        mov r8b, byte[r10]
        mov rcx, qword[rbp - 64]
        mov r13b, byte[rcx]
        mov cl, byte[rdx]
        movzx esi, word[r9]
        mov edx, dword[r15]
        movzx edi, cl
        mov qword[rbp - 104], rdi
        mov rbx, r9
        mov rdi, r10
        jmp e80_LBB2_1715
e80_LBB2_1275:
        mov rbx, qword[rbp - 48]
        movzx r8d, byte[rbx]
        and r8d, 1
        movzx edx, word[r10]
        mov rax, qword[rbp - 72]
e80_LBB2_1276:
        movzx ecx, word[rax]
        jmp e80_LBB2_1294
e80_LBB2_1277:
        movzx ecx, word[r10]
        mov sil, byte[rsi + rcx]
        mov al, byte[rax]
        mov edi, eax
        shr dil, 3
        and dil, 1
        mov edx, esi
        and dl, 8
        mov r8d, edx
        shr r8b, 2
        shr dl, 1
        or dl, r8b
        or dl, dil
        inc ecx
        mov word[r10], cx
        mov rcx, qword[rbp - 64]
        dec word[rcx]
        mov r13, qword[rbp - 48]
        mov dil, byte[r13]
        setne r8b
        and dil, 1
        shl r8b, 2
        sub al, sil
        sete sil
        shl sil, 6
        mov ecx, eax
        and cl, -128
        or cl, sil
        or cl, dil
        or cl, r8b
        movzx edx, dl
e80_LBB2_1278:
        lea rsi, [halfcarry_sub_table]
        mov dl, byte[rdx + rsi]
        or cl, dl
        or cl, 2
        shl dl, 3
        sar dl, 7
        add dl, al
        mov eax, edx
        and al, 8
        shl dl, 4
        and dl, 32
        or dl, al
        or dl, cl
        mov byte[r13], dl
        and cl, 68
        mov eax, r12d
        cmp cl, 4
        jne e80_LBB2_1280
        lea eax, [r12 - 5]
        mov word[r11], bx
e80_LBB2_1280:
        add eax, -16
        jmp e80_LBB2_1160
e80_LBB2_1281:
        movzx edi, word[rax]
        mov qword[rbp - 96], r11
        mov rbx, r10
        call Z80InPort
        pcmpeqd xmm1, xmm1
        mov r10, rbx
        mov r11, qword[rbp - 96]
        mov rcx, qword[rbp - 56]
        jmp e80_LBB2_1306
e80_LBB2_1282:
        test byte[rax], 1
        jne e80_LBB2_1325
        mov al, byte[r14 + 21]
e80_LBB2_1284:
        and al, 7
        mov byte[r14 + 70], al
        jmp e80_LBB2_1325
e80_LBB2_1285:
        movzx edi, word[r14 + 22]
        mov qword[rbp - 96], r11
        mov rbx, r10
        call Z80InPort
        pcmpeqd xmm1, xmm1
        mov r10, rbx
        mov r11, qword[rbp - 96]
        mov byte[r14 + 25], al
e80_LBB2_1286:
        mov cl, byte[r14 + 20]
        and cl, 1
        movzx eax, al
        lea rdx, [sz53p_table]
        or cl, byte[rax + rdx]
        mov byte[r14 + 20], cl
        lea eax, [r12 - 12]
        jmp e80_LBB2_1191
e80_LBB2_1287:
        movzx edx, byte[r13 + rdx]
        lea eax, [rbx + 3]
        mov word[r11], ax
        movzx eax, ax
        movzx esi, byte[r13 + rax]
        add ebx, 4
        mov word[r11], bx
        mov rax, qword[rbp - 72]
        jmp e80_LBB2_1329
e80_LBB2_1288:
        movzx eax, word[r10]
        mov cl, byte[rsi + rax]
        mov r9, qword[rbp - 48]
        mov dl, byte[r9]
        and dl, 1
        mov r8, qword[rbp - 80]
        mov sil, byte[r8]
        test sil, 15
        sete dil
        shl dil, 4
        or dil, dl
        or dil, 2
        mov byte[r9], dil
        dec sil
        mov byte[r8], sil
        movzx edx, sil
        lea rsi, [sz53_table]
        mov r8b, byte[rdx + rsi]
        mov rdx, qword[rbp - 64]
        movzx edi, word[rdx]
        mov edx, edi
        shr edx, 8
        mov esi, ecx
        and sil, 7
        test dil, 1
        jne e80_LBB2_1290
        mov byte[r14 + 70], sil
e80_LBB2_1290:
        and r8b, -24
        mov r9d, ecx
        shr r9b, 6
        and r9b, 2
        or r9b, r8b
        mov r8b, -2
        sub r8b, dil
        cmp r8b, cl
        setb cl
        mov r8d, ecx
        shl r8b, 4
        or r8b, cl
        or r8b, r9b
        mov r9, qword[rbp - 48]
        mov byte[r9], r8b
        lea ecx, [8*rdi]
        and cl, 56
        or cl, sil
        movzx ecx, cl
        lea rsi, [ioblock_inc1_table]
        mov cl, byte[rcx + rsi]
        lea rsi, [ioblock_2_table]
        xor cl, byte[rdx + rsi]
        or cl, r8b
        mov byte[r9], cl
        inc eax
e80_LBB2_1291:
        mov word[r10], ax
        jmp e80_LBB2_1292
e80_LBB2_1293:
        mov rbx, qword[rbp - 48]
        movzx r8d, byte[rbx]
        and r8d, 1
        movzx edx, word[r10]
        movzx ecx, word[r9]
e80_LBB2_1294:
        add r8d, ecx
        xor esi, esi
        mov eax, edx
        sub ax, r8w
        sete sil
        mov edi, eax
        shr edi, 8
        mov r9d, edx
        sub r9d, r8d
        shr r9d, 16
        and r9d, 1
        xor ecx, edx
        xor edx, eax
        and edx, ecx
        shr edx, 15
        xor ecx, eax
        shr ecx, 8
        and ecx, 16
        shl esi, 6
        or esi, r9d
        and edi, 128
        or edi, esi
        lea edx, [rdi + 4*rdx]
        or edx, ecx
        or dl, 2
        mov byte[rbx], dl
        mov word[r10], ax
        jmp e80_LBB2_1321
e80_LBB2_1295:
        movzx ecx, word[r10]
        mov al, byte[rsi + rcx]
        inc ecx
        mov word[r10], cx
        mov rdi, qword[rbp - 72]
        movzx edx, word[rdi]
        mov ecx, r12d
        cmp rdx, 16384
        jb e80_LBB2_1297
        mov byte[rsi + rdx], al
        movzx edx, word[rdi]
        mov ecx, dword[r15]
e80_LBB2_1297:
        inc edx
        mov word[rdi], dx
        mov rdx, qword[rbp - 64]
        dec word[rdx]
        sete dl
        setne sil
        mov rdi, qword[rbp - 56]
        add al, byte[rdi]
        mov r8, qword[rbp - 48]
        mov dil, byte[r8]
        and dil, -63
        shl sil, 2
        or sil, dil
        mov edi, eax
        and dil, 8
        or dil, sil
        shl al, 4
        and al, 32
        or al, dil
        lea esi, [rcx - 16]
        jmp e80_LBB2_1298
e80_LBB2_1300:
        mov rax, qword[rbp - 64]
        movzx edi, word[rax]
        mov qword[rbp - 96], r11
        mov rbx, r10
        call Z80InPort
        pcmpeqd xmm1, xmm1
        mov r10, rbx
        jmp e80_LBB2_1323
e80_LBB2_1301:
        mov rsi, r13
        movzx edx, byte[r13 + rdx]
        lea eax, [rbx + 3]
        mov word[r11], ax
        movzx eax, ax
        mov rdi, r13
        movzx esi, byte[rsi + rax]
        add ebx, 4
        mov word[r11], bx
        movzx eax, word[r9]
        mov ecx, esi
        shl ecx, 8
        or rcx, rdx
        cmp esi, 64
        jb e80_LBB2_1332
        mov byte[rdi + rcx], al
        jmp e80_LBB2_1332
e80_LBB2_1303:
        test byte[rax], 1
        jne e80_LBB2_1325
        mov byte[r14 + 70], 0
        jmp e80_LBB2_1325
e80_LBB2_1305:
        movzx edi, word[rax]
        mov qword[rbp - 96], r11
        mov rbx, r10
        call Z80InPort
        pcmpeqd xmm1, xmm1
        mov r10, rbx
        mov r11, qword[rbp - 96]
        mov rcx, qword[rbp - 72]
e80_LBB2_1306:
        mov byte[rcx], al
        jmp e80_LBB2_1324
e80_LBB2_1307:
        movzx eax, word[r10]
        mov rbx, qword[rbp - 48]
        movzx ecx, byte[rbx]
        and ecx, 1
        lea ecx, [rcx + 2*rax]
        mov edx, eax
        and edx, 34816
        mov esi, edx
        shr esi, 11
        shr edx, 10
        or edx, esi
        mov esi, eax
        shr esi, 8
        and esi, 68
        or esi, edx
        mov word[r10], cx
        mov edx, eax
        shr edx, 15
        mov edi, esi
        shr edi, 4
        shr eax, 7
        and al, -88
        lea r8, [overflow_add_table]
        or dl, byte[rdi + r8]
        and esi, 7
        or dl, al
        lea rax, [halfcarry_add_table]
        or dl, byte[rsi + rax]
        test cx, cx
        sete al
        shl al, 6
        or al, dl
        mov byte[rbx], al
        jmp e80_LBB2_1321
e80_LBB2_1308:
        movzx edx, word[r10]
        movzx eax, byte[r13 + rdx]
        mov ecx, r12d
        cmp rdx, 16384
        jb e80_LBB2_1310
        mov rcx, qword[rbp - 56]
        mov cl, byte[rcx]
        mov esi, eax
        shr sil, 4
        shl cl, 4
        or cl, sil
        mov byte[r13 + rdx], cl
        mov ecx, dword[r15]
e80_LBB2_1310:
        mov rsi, qword[rbp - 56]
        movzx edx, byte[rsi]
        and edx, -16
        and eax, 15
e80_LBB2_1311:
        or rax, rdx
        mov byte[rsi], al
        mov rdi, qword[rbp - 48]
        mov dl, byte[rdi]
        and dl, 1
        lea rsi, [sz53p_table]
        or dl, byte[rsi + rax]
        mov byte[rdi], dl
        add ecx, -18
        jmp e80_LBB2_1115
e80_LBB2_1312:
        movzx eax, byte[r13 + rdx]
        lea ecx, [rbx + 3]
        mov word[r11], cx
        mov edx, 65535
        and ecx, edx
        movzx ecx, byte[r13 + rcx]
        add ebx, 4
        mov word[r11], bx
        shl ecx, 8
        or rcx, rax
        movzx eax, byte[r13 + rcx]
        inc ecx
        and ecx, edx
        movzx ecx, byte[r13 + rcx]
        shl ecx, 8
        or ecx, eax
        mov word[r10], cx
        jmp e80_LBB2_1315
e80_LBB2_1313:
        movzx eax, byte[r13 + rdx]
        lea ecx, [rbx + 3]
        mov word[r11], cx
        mov edx, 65535
        and ecx, edx
        movzx ecx, byte[r13 + rcx]
        add ebx, 4
        mov word[r11], bx
        shl ecx, 8
        or rcx, rax
        movzx eax, byte[r13 + rcx]
        inc ecx
        and ecx, edx
        movzx ecx, byte[r13 + rcx]
        shl ecx, 8
        or ecx, eax
        mov rax, qword[rbp - 72]
e80_LBB2_1314:
        mov word[rax], cx
e80_LBB2_1315:
        lea eax, [r12 - 20]
        jmp e80_LBB2_1160
e80_LBB2_1316:
        mov rax, qword[rbp - 64]
        movzx eax, word[rax]
        test al, 1
        jne e80_LBB2_1325
        and al, 6
        mov byte[r14 + 70], al
        jmp e80_LBB2_1325
e80_LBB2_1318:
        movzx ecx, word[r10]
        mov rax, qword[rbp - 72]
e80_LBB2_1319:
        movzx edx, word[rax]
e80_LBB2_1320:
        mov r8, qword[rbp - 48]
        movzx eax, byte[r8]
        and eax, 1
        add eax, edx
        add eax, ecx
        shr ecx, 11
        and ecx, -15
        shr edx, 10
        and edx, -30
        or edx, ecx
        mov ecx, eax
        shr ecx, 9
        and ecx, 68
        or ecx, edx
        mov word[r10], ax
        mov edx, eax
        shr edx, 16
        mov esi, ecx
        shr esi, 4
        lea rdi, [overflow_add_table]
        movzx esi, byte[rsi + rdi]
        mov edi, eax
        shr edi, 8
        and edi, 168
        or edi, edx
        or edi, esi
        and ecx, 7
        lea rdx, [halfcarry_add_table]
        movzx ecx, byte[rcx + rdx]
        xor edx, edx
        test ax, ax
        sete dl
        shl edx, 6
        or edx, ecx
        or edx, edi
        mov byte[r8], dl
e80_LBB2_1321:
        lea eax, [r12 - 15]
        jmp e80_LBB2_1160
e80_LBB2_1322:
        mov rbx, qword[rbp - 64]
        movzx edi, word[rbx]
        mov qword[rbp - 96], r11
        mov qword[rbp - 112], r10
        call Z80InPort
        pcmpeqd xmm1, xmm1
        mov r10, qword[rbp - 112]
e80_LBB2_1323:
        mov r11, qword[rbp - 96]
        mov byte[rbx], al
e80_LBB2_1324:
        mov rsi, qword[rbp - 48]
        mov cl, byte[rsi]
        and cl, 1
        movzx eax, al
        lea rdx, [sz53p_table]
        or cl, byte[rax + rdx]
        mov byte[rsi], cl
        jmp e80_LBB2_1325
e80_LBB2_1326:
        mov al, byte[r14 + 21]
        mov byte[r14 + 48], al
e80_LBB2_1327:
        lea eax, [r12 - 9]
        jmp e80_LBB2_1191
e80_LBB2_1328:
        movzx edx, byte[r13 + rdx]
        lea eax, [rbx + 3]
        mov word[r11], ax
        movzx eax, ax
        movzx esi, byte[r13 + rax]
        add ebx, 4
        mov word[r11], bx
        mov rax, qword[rbp - 64]
e80_LBB2_1329:
        movzx eax, word[rax]
e80_LBB2_1330:
        mov ecx, esi
        shl ecx, 8
        or rcx, rdx
        cmp esi, 64
        jb e80_LBB2_1332
        mov byte[r13 + rcx], al
e80_LBB2_1332:
        inc ecx
        cmp cx, 16384
        jb e80_LBB2_1334
        shr eax, 8
        mov rdx, qword[r14 + 8]
        movzx ecx, cx
        mov byte[rdx + rcx], al
        jmp e80_LBB2_1334
e80_LBB2_1335:
        mov al, byte[r13 + rsi]
        mov byte[r14 + 28], al
        lea eax, [rbx + 3]
        mov word[r14 + 32], ax
        movzx eax, ax
        mov al, byte[r13 + rax]
        mov byte[r14 + 29], al
        jmp e80_LBB2_1336
e80_LBB2_1337:
        mov al, byte[r13 + rsi]
        mov byte[r14 + 30], al
        lea eax, [rbx + 3]
        mov word[r14 + 32], ax
        movzx eax, ax
        mov al, byte[r13 + rax]
        mov byte[r14 + 31], al
e80_LBB2_1336:
        add ebx, 4
        mov word[r14 + 32], bx
        jmp e80_LBB2_1488
e80_LBB2_1338:
        movzx edx, byte[r13 + rsi]
        lea eax, [rbx + 3]
        mov word[r14 + 32], ax
        movzx eax, ax
        movzx esi, byte[r13 + rax]
        add ebx, 4
        movzx eax, word[r14 + 28]
        jmp e80_LBB2_1339
e80_LBB2_1344:
        movzx edx, byte[r13 + rsi]
        lea eax, [rbx + 3]
        mov word[r14 + 32], ax
        movzx eax, ax
        movzx esi, byte[r13 + rax]
        add ebx, 4
        movzx eax, word[r14 + 30]
e80_LBB2_1339:
        mov ecx, esi
        shl ecx, 8
        or rcx, rdx
        mov word[r14 + 32], bx
        cmp esi, 64
        jb e80_LBB2_1341
        mov byte[r13 + rcx], al
e80_LBB2_1341:
        inc ecx
        cmp cx, 16384
        jb e80_LBB2_1343
        shr eax, 8
        mov rdx, qword[r14 + 8]
        movzx ecx, cx
        mov byte[rdx + rcx], al
e80_LBB2_1343:
        add dword[r15], -20
        jmp e80_LBB2_1694
e80_LBB2_1345:
        mov al, byte[r13 + rsi]
        mov byte[r14 + 29], al
        jmp e80_LBB2_1687
e80_LBB2_1346:
        mov al, byte[r13 + rsi]
        mov byte[r14 + 31], al
        jmp e80_LBB2_1687
e80_LBB2_1347:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 28]
        jmp e80_LBB2_1348
e80_LBB2_1350:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 30]
e80_LBB2_1348:
        add ebx, 3
        mov word[r14 + 32], bx
        cmp ax, 16384
        jb e80_LBB2_1720
        movzx ecx, bx
        mov cl, byte[r13 + rcx]
        movzx eax, ax
        mov byte[r13 + rax], cl
        movzx ebx, word[r11]
        mov eax, dword[r15]
        jmp e80_LBB2_1721
e80_LBB2_1720:
        mov eax, r12d
e80_LBB2_1721:
        inc ebx
        mov word[r11], bx
        jmp e80_LBB2_1635
e80_LBB2_1351:
        movzx eax, byte[r13 + rsi]
        lea ecx, [rbx + 3]
        mov word[r14 + 32], cx
        mov edx, 65535
        and ecx, edx
        movzx ecx, byte[r13 + rcx]
        add ebx, 4
        mov word[r14 + 32], bx
        shl ecx, 8
        or rcx, rax
        movzx eax, byte[r13 + rcx]
        inc ecx
        and ecx, edx
        movzx ecx, byte[r13 + rcx]
        shl ecx, 8
        or ecx, eax
        mov word[r14 + 28], cx
        jmp e80_LBB2_1352
e80_LBB2_1353:
        movzx eax, byte[r13 + rsi]
        lea ecx, [rbx + 3]
        mov word[r14 + 32], cx
        mov edx, 65535
        and ecx, edx
        movzx ecx, byte[r13 + rcx]
        add ebx, 4
        mov word[r14 + 32], bx
        shl ecx, 8
        or rcx, rax
        movzx eax, byte[r13 + rcx]
        inc ecx
        and ecx, edx
        movzx ecx, byte[r13 + rcx]
        shl ecx, 8
        or ecx, eax
        mov word[r14 + 30], cx
e80_LBB2_1352:
        lea eax, [r12 - 20]
        jmp e80_LBB2_1693
e80_LBB2_1354:
        movsx eax, byte[r13 + rsi]
        add ebx, 3
        mov word[r14 + 32], bx
        add ax, word[r14 + 28]
        jmp e80_LBB2_1355
e80_LBB2_1356:
        movsx eax, byte[r13 + rsi]
        add ebx, 3
        mov word[r14 + 32], bx
        add ax, word[r14 + 30]
e80_LBB2_1355:
        movzx eax, ax
        mov al, byte[r13 + rax]
        mov byte[r14 + 27], al
        jmp e80_LBB2_1646
e80_LBB2_1357:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 28]
        jmp e80_LBB2_1358
e80_LBB2_1359:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 30]
e80_LBB2_1358:
        movzx eax, ax
        mov al, byte[r13 + rax]
        mov byte[r14 + 23], al
        jmp e80_LBB2_1645
e80_LBB2_1360:
        mov al, byte[r14 + 20]
        mov cl, byte[r14 + 29]
        and al, 1
        test cl, 15
        sete dl
        shl dl, 4
        or dl, al
        or dl, 2
        mov byte[r14 + 20], dl
        dec cl
        mov byte[r14 + 29], cl
        jmp e80_LBB2_1690
e80_LBB2_1361:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 28]
        jmp e80_LBB2_1362
e80_LBB2_1363:
        mov al, byte[r14 + 20]
        mov cl, byte[r14 + 31]
        and al, 1
        test cl, 15
        sete dl
        shl dl, 4
        or dl, al
        or dl, 2
        mov byte[r14 + 20], dl
        dec cl
        mov byte[r14 + 31], cl
        jmp e80_LBB2_1690
e80_LBB2_1364:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 30]
e80_LBB2_1362:
        add ebx, 3
        mov word[r14 + 32], bx
        movzx eax, ax
        mov cl, byte[r13 + rax]
        mov dl, byte[r14 + 20]
        and dl, 1
        test cl, 15
        sete sil
        shl sil, 4
        or sil, dl
        or sil, 2
        mov byte[r14 + 20], sil
        dec cl
        cmp cl, 127
        sete dl
        shl dl, 2
        movzx edi, cl
        lea r8, [sz53_table]
        or dl, byte[rdi + r8]
        or dl, sil
        mov byte[r14 + 20], dl
        jmp e80_LBB2_1675
e80_LBB2_1365:
        movsx ecx, byte[r13 + rsi]
        add cx, word[r14 + 28]
        jmp e80_LBB2_1366
e80_LBB2_1368:
        movsx ecx, byte[r13 + rsi]
        add cx, word[r14 + 30]
e80_LBB2_1366:
        mov eax, r12d
        cmp cx, 16384
        jb e80_LBB2_1634
        mov rax, qword[rbp - 72]
        jmp e80_LBB2_1633
e80_LBB2_1369:
        mov al, byte[r14 + 24]
        jmp e80_LBB2_1696
e80_LBB2_1370:
        mov al, byte[r14 + 24]
        jmp e80_LBB2_1698
e80_LBB2_1371:
        mov al, byte[r14 + 22]
        jmp e80_LBB2_1682
e80_LBB2_1372:
        mov al, byte[r14 + 22]
        jmp e80_LBB2_1684
e80_LBB2_1373:
        mov al, byte[r14 + 23]
        jmp e80_LBB2_1696
e80_LBB2_1374:
        mov al, byte[r14 + 23]
        jmp e80_LBB2_1698
e80_LBB2_1375:
        mov al, byte[r14 + 20]
        mov cl, byte[r14 + 28]
        inc cl
        sete dl
        mov byte[r14 + 28], cl
        jmp e80_LBB2_1415
e80_LBB2_1376:
        mov al, byte[r14 + 20]
        mov cl, byte[r14 + 30]
        inc cl
        sete dl
        mov byte[r14 + 30], cl
        jmp e80_LBB2_1415
e80_LBB2_1377:
        movsx eax, byte[r13 + rsi]
        add ebx, 3
        mov word[r14 + 32], bx
        add ax, word[r14 + 28]
        jmp e80_LBB2_1378
e80_LBB2_1380:
        movsx eax, byte[r13 + rsi]
        add ebx, 3
        mov word[r14 + 32], bx
        add ax, word[r14 + 30]
e80_LBB2_1378:
        mov ecx, r12d
        cmp ax, 16384
        jb e80_LBB2_1384
        mov cl, byte[r10]
        movzx eax, ax
        mov byte[r13 + rax], cl
        mov ecx, dword[r15]
        jmp e80_LBB2_1384
e80_LBB2_1381:
        movsx eax, byte[r13 + rsi]
        add ebx, 3
        mov word[r14 + 32], bx
        add ax, word[r14 + 28]
        jmp e80_LBB2_1382
e80_LBB2_1385:
        movsx eax, byte[r13 + rsi]
        add ebx, 3
        mov word[r14 + 32], bx
        add ax, word[r14 + 30]
e80_LBB2_1382:
        mov ecx, r12d
        cmp ax, 16384
        jb e80_LBB2_1384
        mov cl, byte[r14 + 27]
        movzx eax, ax
        mov byte[r13 + rax], cl
        mov ecx, dword[r14 + 60]
e80_LBB2_1384:
        add ecx, -19
        mov dword[r15], ecx
        jmp e80_LBB2_1694
e80_LBB2_1386:
        movzx ecx, word[r14 + 28]
        movzx edx, word[r14 + 34]
        jmp e80_LBB2_1617
e80_LBB2_1387:
        movzx ecx, word[r14 + 30]
        movzx edx, word[r14 + 34]
        jmp e80_LBB2_1619
e80_LBB2_1388:
        movzx edx, byte[r14 + 21]
        movzx eax, byte[r14 + 29]
        jmp e80_LBB2_1669
e80_LBB2_1389:
        movzx edx, byte[r14 + 21]
        movzx eax, byte[r14 + 31]
        jmp e80_LBB2_1669
e80_LBB2_1390:
        movsx ecx, byte[r13 + rsi]
        add cx, word[r14 + 28]
        jmp e80_LBB2_1391
e80_LBB2_1393:
        movsx ecx, byte[r13 + rsi]
        add cx, word[r14 + 30]
e80_LBB2_1391:
        mov eax, r12d
        cmp cx, 16384
        jb e80_LBB2_1634
        mov rax, qword[rbp - 56]
        jmp e80_LBB2_1633
e80_LBB2_1394:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 28]
        jmp e80_LBB2_1395
e80_LBB2_1396:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 30]
e80_LBB2_1395:
        movzx eax, ax
        movzx eax, byte[r13 + rax]
        add ebx, 3
        mov word[r14 + 32], bx
        movzx ecx, byte[r14 + 21]
        and ecx, eax
        mov byte[r14 + 21], cl
        lea rax, [sz53p_table]
        mov al, byte[rcx + rax]
        or al, 16
        jmp e80_LBB2_1641
e80_LBB2_1397:
        mov al, byte[r14 + 28]
        jmp e80_LBB2_1704
e80_LBB2_1398:
        mov al, byte[r14 + 30]
        jmp e80_LBB2_1704
e80_LBB2_1399:
        mov al, byte[r14 + 29]
        jmp e80_LBB2_1682
e80_LBB2_1400:
        mov al, byte[r14 + 31]
        jmp e80_LBB2_1684
e80_LBB2_1401:
        mov al, byte[r14 + 21]
        xor al, byte[r14 + 28]
        jmp e80_LBB2_1453
e80_LBB2_1402:
        mov al, byte[r14 + 21]
        xor al, byte[r14 + 30]
        jmp e80_LBB2_1453
e80_LBB2_1403:
        mov al, byte[r14 + 29]
        jmp e80_LBB2_1613
e80_LBB2_1404:
        mov al, byte[r14 + 31]
        jmp e80_LBB2_1613
e80_LBB2_1405:
        mov al, byte[r14 + 23]
        jmp e80_LBB2_1682
e80_LBB2_1406:
        mov al, byte[r14 + 23]
        jmp e80_LBB2_1684
e80_LBB2_1407:
        mov al, byte[r14 + 28]
        jmp e80_LBB2_1651
e80_LBB2_1408:
        mov al, byte[r14 + 30]
        jmp e80_LBB2_1651
e80_LBB2_1409:
        inc word[r14 + 28]
        jmp e80_LBB2_1692
e80_LBB2_1410:
        inc word[r14 + 30]
        jmp e80_LBB2_1692
e80_LBB2_1411:
        mov al, byte[r14 + 21]
        or al, byte[r14 + 28]
        jmp e80_LBB2_1440
e80_LBB2_1412:
        mov al, byte[r14 + 21]
        or al, byte[r14 + 30]
        jmp e80_LBB2_1440
e80_LBB2_1413:
        mov al, byte[r14 + 20]
        mov cl, byte[r14 + 29]
        inc cl
        sete dl
        mov byte[r14 + 29], cl
        jmp e80_LBB2_1415
e80_LBB2_1414:
        mov al, byte[r14 + 20]
        mov cl, byte[r14 + 31]
        inc cl
        sete dl
        mov byte[r14 + 31], cl
e80_LBB2_1415:
        and al, 1
        cmp cl, -128
        sete sil
        shl sil, 2
        or sil, al
        test cl, 15
        sete al
        shl al, 4
        shl dl, 6
        or dl, sil
        movzx ecx, cl
        lea rsi, [sz53_table]
        or dl, byte[rcx + rsi]
        or dl, al
        mov byte[r14 + 20], dl
        jmp e80_LBB2_1692
e80_LBB2_1416:
        mov al, byte[r14 + 21]
        jmp e80_LBB2_1696
e80_LBB2_1417:
        mov al, byte[r14 + 21]
        jmp e80_LBB2_1698
e80_LBB2_1418:
        movzx esi, word[r9]
        lea edx, [rsi + 1]
        mov al, byte[r13 + rsi]
        mov ecx, edx
        cmp rsi, 16384
        jb e80_LBB2_1420
        mov cl, byte[r14 + 28]
        mov byte[r13 + rsi], cl
        movzx ecx, word[r14 + 34]
        inc ecx
e80_LBB2_1420:
        movzx edx, dx
        mov dl, byte[r13 + rdx]
        cmp cx, 16384
        jb e80_LBB2_1422
        mov sil, byte[r14 + 29]
        mov rdi, qword[r14 + 8]
        movzx ecx, cx
        mov byte[rdi + rcx], sil
e80_LBB2_1422:
        mov byte[r14 + 28], al
        mov byte[r14 + 29], dl
        jmp e80_LBB2_1423
e80_LBB2_1424:
        movzx esi, word[r9]
        lea edx, [rsi + 1]
        mov al, byte[r13 + rsi]
        mov ecx, edx
        cmp rsi, 16384
        jb e80_LBB2_1426
        mov cl, byte[r14 + 30]
        mov byte[r13 + rsi], cl
        movzx ecx, word[r14 + 34]
        inc ecx
e80_LBB2_1426:
        movzx edx, dx
        mov dl, byte[r13 + rdx]
        cmp cx, 16384
        jb e80_LBB2_1428
        mov sil, byte[r14 + 31]
        mov rdi, qword[r14 + 8]
        movzx ecx, cx
        mov byte[rdi + rcx], sil
e80_LBB2_1428:
        mov byte[r14 + 30], al
        mov byte[r14 + 31], dl
e80_LBB2_1423:
        add dword[r14 + 60], -23
        jmp e80_LBB2_1694
e80_LBB2_1429:
        movsx ecx, byte[r13 + rsi]
        add cx, word[r14 + 28]
        jmp e80_LBB2_1430
e80_LBB2_1432:
        movsx ecx, byte[r13 + rsi]
        add cx, word[r14 + 30]
e80_LBB2_1430:
        mov eax, r12d
        cmp cx, 16384
        jb e80_LBB2_1634
        mov rax, qword[rbp - 80]
        jmp e80_LBB2_1633
e80_LBB2_1433:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 28]
        jmp e80_LBB2_1434
e80_LBB2_1435:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 30]
e80_LBB2_1434:
        movzx eax, ax
        mov al, byte[r13 + rax]
        mov byte[r14 + 25], al
        jmp e80_LBB2_1645
e80_LBB2_1436:
        mov al, byte[r14 + 28]
        jmp e80_LBB2_1492
e80_LBB2_1437:
        mov al, byte[r14 + 30]
        jmp e80_LBB2_1492
e80_LBB2_1438:
        mov al, byte[r14 + 21]
        or al, byte[r14 + 29]
        jmp e80_LBB2_1440
e80_LBB2_1439:
        mov al, byte[r14 + 21]
        or al, byte[r14 + 31]
e80_LBB2_1440:
        movzx eax, al
        mov byte[r14 + 21], al
        jmp e80_LBB2_1454
e80_LBB2_1441:
        movzx edx, byte[r14 + 21]
        movzx ecx, byte[r14 + 29]
        jmp e80_LBB2_1608
e80_LBB2_1442:
        movzx edx, byte[r14 + 21]
        movzx ecx, byte[r14 + 31]
        jmp e80_LBB2_1608
e80_LBB2_1443:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 28]
        jmp e80_LBB2_1444
e80_LBB2_1445:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 30]
e80_LBB2_1444:
        movzx eax, ax
        movzx eax, byte[r13 + rax]
        add ebx, 3
        mov word[r14 + 32], bx
        movzx edx, byte[r14 + 21]
        movzx ecx, byte[r14 + 20]
        and ecx, 1
        add ecx, edx
        add ecx, eax
        shr edx, 3
        and edx, -15
        shr eax, 2
        and eax, -30
        or eax, edx
        mov byte[r14 + 21], cl
        mov edx, ecx
        movzx esi, cl
        shr ecx, 1
        and ecx, 68
        or ecx, eax
        shr edx, 8
        mov eax, ecx
        and eax, 7
        shr ecx, 4
        lea rdi, [overflow_add_table]
        mov cl, byte[rcx + rdi]
        lea rdi, [halfcarry_add_table]
        or cl, byte[rax + rdi]
        lea rax, [sz53_table]
        or cl, byte[rsi + rax]
        or cl, dl
        mov byte[r14 + 20], cl
        jmp e80_LBB2_1646
e80_LBB2_1446:
        movzx edx, byte[r14 + 21]
        movzx eax, byte[r14 + 29]
        jmp e80_LBB2_1655
e80_LBB2_1447:
        movzx edx, byte[r14 + 21]
        movzx eax, byte[r14 + 31]
        jmp e80_LBB2_1655
e80_LBB2_1448:
        movzx eax, word[r14 + 28]
        jmp e80_LBB2_1449
e80_LBB2_1450:
        movzx eax, word[r14 + 30]
e80_LBB2_1449:
        mov word[r14 + 32], ax
        jmp e80_LBB2_1692
e80_LBB2_1451:
        mov al, byte[r14 + 21]
        xor al, byte[r14 + 29]
        jmp e80_LBB2_1453
e80_LBB2_1452:
        mov al, byte[r14 + 21]
        xor al, byte[r14 + 31]
e80_LBB2_1453:
        mov byte[r14 + 21], al
        movzx eax, al
e80_LBB2_1454:
        lea rcx, [sz53p_table]
        mov al, byte[rax + rcx]
        jmp e80_LBB2_1691
e80_LBB2_1455:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 28]
        jmp e80_LBB2_1456
e80_LBB2_1457:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 30]
e80_LBB2_1456:
        movzx eax, ax
        mov al, byte[r13 + rax]
        mov byte[r14 + 22], al
        jmp e80_LBB2_1645
e80_LBB2_1458:
        movzx eax, word[r9]
        dec eax
        mov word[r9], ax
        cmp ax, 16384
        jb e80_LBB2_1460
        mov cl, byte[r14 + 29]
        movzx eax, ax
        mov byte[r13 + rax], cl
        movzx eax, word[r14 + 34]
e80_LBB2_1460:
        dec eax
        mov word[r9], ax
        cmp ax, 16384
        jb e80_LBB2_1463
        mov cl, byte[r14 + 28]
        jmp e80_LBB2_1462
e80_LBB2_1464:
        movzx eax, word[r9]
        dec eax
        mov word[r9], ax
        cmp ax, 16384
        jb e80_LBB2_1466
        mov cl, byte[r14 + 31]
        movzx eax, ax
        mov byte[r13 + rax], cl
        movzx eax, word[r14 + 34]
e80_LBB2_1466:
        dec eax
        mov word[r9], ax
        cmp ax, 16384
        jb e80_LBB2_1463
        mov cl, byte[r14 + 30]
e80_LBB2_1462:
        mov rdx, qword[r14 + 8]
        movzx eax, ax
        mov byte[rdx + rax], cl
e80_LBB2_1463:
        add dword[r15], -15
        jmp e80_LBB2_1694
e80_LBB2_1468:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 28]
        jmp e80_LBB2_1469
e80_LBB2_1470:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 30]
e80_LBB2_1469:
        movzx eax, ax
        movzx eax, byte[r13 + rax]
        add ebx, 3
        mov word[r14 + 32], bx
        movzx edx, byte[r14 + 21]
        mov ecx, edx
        sub ecx, eax
        shr edx, 3
        and edx, -15
        mov esi, eax
        shr esi, 2
        and esi, -30
        or esi, edx
        mov edi, ecx
        shr edi, 1
        and edi, 68
        or edi, esi
        xor edx, edx
        test cx, -257
        sete dl
        shl edx, 6
        or edx, 2
        bt ecx, 8
        push 3
        pop rsi
        cmovb edx, esi
        mov esi, edi
        and esi, 7
        lea r8, [halfcarry_sub_table]
        movzx esi, byte[rsi + r8]
        shr edi, 4
        lea r8, [overflow_sub_table]
        movzx edi, byte[rdi + r8]
        and eax, 40
        or eax, esi
        and ecx, 128
        or ecx, edi
        or ecx, eax
        or ecx, edx
        mov byte[r14 + 20], cl
        jmp e80_LBB2_1646
e80_LBB2_1472:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 28]
        jmp e80_LBB2_1473
e80_LBB2_1474:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 30]
e80_LBB2_1473:
        movzx eax, ax
        mov al, byte[r13 + rax]
        mov byte[r14 + 21], al
        jmp e80_LBB2_1645
e80_LBB2_1475:
        movzx eax, byte[r14 + 28]
        jmp e80_LBB2_1601
e80_LBB2_1476:
        movzx eax, byte[r14 + 30]
        jmp e80_LBB2_1601
e80_LBB2_1477:
        mov al, byte[r14 + 21]
        jmp e80_LBB2_1682
e80_LBB2_1478:
        mov al, byte[r14 + 21]
        jmp e80_LBB2_1684
e80_LBB2_1479:
        dec word[r14 + 28]
        jmp e80_LBB2_1628
e80_LBB2_1480:
        dec word[r14 + 30]
        jmp e80_LBB2_1628
e80_LBB2_1481:
        movzx edx, byte[r14 + 21]
        movzx eax, byte[r14 + 28]
        jmp e80_LBB2_1497
e80_LBB2_1482:
        movzx edx, byte[r14 + 21]
        movzx eax, byte[r14 + 30]
        jmp e80_LBB2_1497
e80_LBB2_1483:
        mov al, byte[r14 + 28]
        jmp e80_LBB2_1494
e80_LBB2_1484:
        movzx eax, word[r14 + 34]
        mov cl, byte[r13 + rax]
        mov byte[r14 + 28], cl
        lea ecx, [rax + 1]
        mov word[r14 + 34], cx
        movzx ecx, cx
        mov cl, byte[r13 + rcx]
        mov byte[r14 + 29], cl
        jmp e80_LBB2_1487
e80_LBB2_1485:
        mov al, byte[r14 + 30]
        jmp e80_LBB2_1494
e80_LBB2_1486:
        movzx eax, word[r14 + 34]
        mov cl, byte[r13 + rax]
        mov byte[r14 + 30], cl
        lea ecx, [rax + 1]
        mov word[r14 + 34], cx
        movzx ecx, cx
        mov cl, byte[r13 + rcx]
        mov byte[r14 + 31], cl
e80_LBB2_1487:
        add eax, 2
        mov word[r14 + 34], ax
e80_LBB2_1488:
        lea eax, [r12 - 14]
        jmp e80_LBB2_1693
e80_LBB2_1489:
        mov al, byte[r14 + 29]
        jmp e80_LBB2_1492
e80_LBB2_1490:
        mov al, byte[r14 + 29]
        jmp e80_LBB2_1494
e80_LBB2_1491:
        mov al, byte[r14 + 31]
e80_LBB2_1492:
        mov byte[r14 + 22], al
        jmp e80_LBB2_1692
e80_LBB2_1493:
        mov al, byte[r14 + 31]
e80_LBB2_1494:
        mov byte[r14 + 25], al
        jmp e80_LBB2_1692
e80_LBB2_1495:
        movzx edx, byte[r14 + 21]
        movzx eax, byte[r14 + 29]
        jmp e80_LBB2_1497
e80_LBB2_1496:
        movzx edx, byte[r14 + 21]
        movzx eax, byte[r14 + 31]
e80_LBB2_1497:
        movzx esi, byte[r14 + 20]
        and esi, 1
        add esi, eax
        mov ecx, edx
        sub ecx, esi
        jmp e80_LBB2_1656
e80_LBB2_1498:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 28]
        jmp e80_LBB2_1499
e80_LBB2_1500:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 30]
e80_LBB2_1499:
        movzx eax, ax
        mov cl, byte[r14 + 21]
        xor cl, byte[r13 + rax]
        add ebx, 3
        mov word[r14 + 32], bx
        mov byte[r14 + 21], cl
        movzx eax, cl
        jmp e80_LBB2_1605
e80_LBB2_1501:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 28]
        jmp e80_LBB2_1502
e80_LBB2_1540:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 30]
e80_LBB2_1502:
        lea edx, [rbx + 3]
        mov word[r14 + 32], dx
        movzx ecx, ax
        movzx eax, byte[r13 + rcx]
        movzx edx, dx
        movzx edx, byte[r13 + rdx]
        add ebx, 4
        mov word[r14 + 32], bx
        lea esi, [rdx - 64]
        cmp esi, 8
        jb e80_LBB2_1541
        lea esi, [rdx - 72]
        cmp esi, 8
        jb e80_LBB2_1544
        lea esi, [rdx - 80]
        cmp esi, 8
        jb e80_LBB2_1545
        lea esi, [rdx - 88]
        cmp esi, 8
        jb e80_LBB2_1546
        lea esi, [rdx - 96]
        cmp esi, 8
        jb e80_LBB2_1547
        lea esi, [rdx - 104]
        cmp esi, 8
        jb e80_LBB2_1548
        lea esi, [rdx - 112]
        cmp esi, 8
        jb e80_LBB2_1549
        lea esi, [rdx - 120]
        cmp esi, 8
        jb e80_LBB2_1550
        cmp edx, 254
        je e80_LBB2_1551
        cmp edx, 14
        je e80_LBB2_1553
        cmp edx, 22
        je e80_LBB2_1555
        cmp edx, 30
        je e80_LBB2_1561
        cmp edx, 38
        je e80_LBB2_1563
        cmp edx, 46
        je e80_LBB2_1564
        mov r9, qword[rbp - 48]
        cmp edx, 54
        je e80_LBB2_1565
        cmp edx, 62
        je e80_LBB2_1567
        cmp edx, 134
        je e80_LBB2_1568
        cmp edx, 142
        je e80_LBB2_1570
        cmp edx, 150
        je e80_LBB2_1572
        cmp edx, 158
        je e80_LBB2_1574
        cmp edx, 166
        je e80_LBB2_1576
        cmp edx, 174
        je e80_LBB2_1578
        cmp edx, 182
        je e80_LBB2_1580
        cmp edx, 190
        je e80_LBB2_1582
        cmp edx, 198
        je e80_LBB2_1584
        cmp edx, 206
        je e80_LBB2_1586
        cmp edx, 214
        je e80_LBB2_1588
        cmp edx, 222
        je e80_LBB2_1590
        cmp edx, 230
        je e80_LBB2_1592
        cmp edx, 238
        je e80_LBB2_1594
        cmp edx, 246
        je e80_LBB2_1596
        cmp edx, 6
        jne e80_LBB2_1598
        rol al, 1
        mov edx, eax
        and dl, 1
        jmp e80_LBB2_1535
e80_LBB2_1599:
        movzx eax, byte[r14 + 29]
        jmp e80_LBB2_1601
e80_LBB2_1600:
        movzx eax, byte[r14 + 31]
e80_LBB2_1601:
        movzx ecx, byte[r14 + 21]
        and ecx, eax
        mov byte[r14 + 21], cl
        lea rax, [sz53p_table]
        mov al, byte[rcx + rax]
        or al, 16
        jmp e80_LBB2_1691
e80_LBB2_1602:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 28]
        jmp e80_LBB2_1604
e80_LBB2_1603:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 30]
e80_LBB2_1604:
        movzx eax, ax
        mov cl, byte[r14 + 21]
        or cl, byte[r13 + rax]
        add ebx, 3
        mov word[r14 + 32], bx
        movzx eax, cl
        mov byte[r14 + 21], al
e80_LBB2_1605:
        lea rcx, [sz53p_table]
        mov al, byte[rax + rcx]
        jmp e80_LBB2_1641
e80_LBB2_1606:
        movzx edx, byte[r14 + 21]
        movzx ecx, byte[r14 + 28]
        jmp e80_LBB2_1608
e80_LBB2_1607:
        movzx edx, byte[r14 + 21]
        movzx ecx, byte[r14 + 30]
e80_LBB2_1608:
        mov eax, edx
        sub eax, ecx
        shr edx, 3
        and edx, -15
        mov esi, ecx
        shr esi, 2
        and esi, -30
        or esi, edx
        mov edi, eax
        shr edi, 1
        and edi, 68
        or edi, esi
        xor edx, edx
        test ax, -257
        sete dl
        shl edx, 6
        or edx, 2
        bt eax, 8
        push 3
        pop rsi
        cmovb edx, esi
        mov esi, edi
        and esi, 7
        shr edi, 4
        lea r8, [overflow_sub_table]
        movzx edi, byte[rdi + r8]
        and ecx, 40
        and eax, 128
        or eax, edi
        lea rdi, [halfcarry_sub_table]
        movzx esi, byte[rsi + rdi]
        or esi, ecx
        or esi, eax
        or esi, edx
        mov byte[r14 + 20], sil
        jmp e80_LBB2_1692
e80_LBB2_1609:
        movzx ecx, byte[r14 + 21]
        movzx edx, byte[r14 + 29]
        jmp e80_LBB2_1662
e80_LBB2_1610:
        movzx ecx, byte[r14 + 21]
        movzx edx, byte[r14 + 31]
        jmp e80_LBB2_1662
e80_LBB2_1611:
        mov al, byte[r14 + 28]
        jmp e80_LBB2_1613
e80_LBB2_1612:
        mov al, byte[r14 + 30]
e80_LBB2_1613:
        mov byte[r14 + 21], al
        jmp e80_LBB2_1692
e80_LBB2_1614:
        mov al, byte[r14 + 24]
        jmp e80_LBB2_1682
e80_LBB2_1615:
        mov al, byte[r14 + 24]
        jmp e80_LBB2_1684
e80_LBB2_1616:
        movzx ecx, word[r14 + 28]
        movzx edx, word[r14 + 24]
e80_LBB2_1617:
        lea eax, [rdx + rcx]
        shr ecx, 11
        and ecx, 1
        shr edx, 10
        and edx, 2
        or edx, ecx
        mov ecx, eax
        shr ecx, 9
        and ecx, 4
        or ecx, edx
        mov word[r14 + 28], ax
        jmp e80_LBB2_1620
e80_LBB2_1618:
        movzx ecx, word[r14 + 30]
        movzx edx, word[r14 + 24]
e80_LBB2_1619:
        lea eax, [rdx + rcx]
        shr ecx, 11
        and ecx, 1
        shr edx, 10
        and edx, 2
        or edx, ecx
        mov ecx, eax
        shr ecx, 9
        and ecx, 4
        or ecx, edx
        mov word[r14 + 30], ax
e80_LBB2_1620:
        mov dl, byte[r14 + 20]
        and dl, -60
        cmp eax, 65536
        setae sil
        shr eax, 8
        and al, 40
        or al, sil
        lea rsi, [halfcarry_add_table]
        or dl, byte[rcx + rsi]
        or dl, al
        mov byte[r14 + 20], dl
        jmp e80_LBB2_1621
e80_LBB2_1622:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 28]
        jmp e80_LBB2_1623
e80_LBB2_1624:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 30]
e80_LBB2_1623:
        movzx eax, ax
        movzx eax, byte[r13 + rax]
        add ebx, 3
        mov word[r14 + 32], bx
        movzx edx, byte[r14 + 21]
        mov ecx, edx
        sub ecx, eax
        jmp e80_LBB2_1640
e80_LBB2_1625:
        movzx eax, word[r14 + 28]
        jmp e80_LBB2_1627
e80_LBB2_1626:
        movzx eax, word[r14 + 30]
e80_LBB2_1627:
        mov word[r14 + 34], ax
e80_LBB2_1628:
        lea eax, [r12 - 10]
        jmp e80_LBB2_1693
e80_LBB2_1629:
        movsx ecx, byte[r13 + rsi]
        add cx, word[r14 + 28]
        jmp e80_LBB2_1631
e80_LBB2_1630:
        movsx ecx, byte[r13 + rsi]
        add cx, word[r14 + 30]
e80_LBB2_1631:
        mov eax, r12d
        cmp cx, 16384
        jb e80_LBB2_1634
        mov rax, qword[rbp - 64]
e80_LBB2_1633:
        mov al, byte[rax]
        movzx ecx, cx
        mov byte[r13 + rcx], al
        movzx edi, word[r11]
        mov eax, dword[r15]
e80_LBB2_1634:
        inc edi
        mov word[r11], di
e80_LBB2_1635:
        add eax, -19
e80_LBB2_1636:
        mov dword[r15], eax
        jmp e80_LBB2_1694
e80_LBB2_1637:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 28]
        jmp e80_LBB2_1639
e80_LBB2_1638:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 30]
e80_LBB2_1639:
        movzx eax, ax
        movzx eax, byte[r13 + rax]
        add ebx, 3
        mov word[r14 + 32], bx
        movzx edx, byte[r14 + 21]
        movzx esi, byte[r14 + 20]
        and esi, 1
        add esi, eax
        mov ecx, edx
        sub ecx, esi
e80_LBB2_1640:
        shr edx, 3
        and edx, -15
        shr eax, 2
        and eax, -30
        or eax, edx
        mov byte[r14 + 21], cl
        mov edx, ecx
        movzx esi, cl
        shr ecx, 1
        and ecx, 68
        or ecx, eax
        shr edx, 8
        mov eax, ecx
        and eax, 7
        lea rdi, [halfcarry_sub_table]
        mov al, byte[rax + rdi]
        shr ecx, 4
        lea rdi, [overflow_sub_table]
        or al, byte[rcx + rdi]
        and dl, 1
        lea rcx, [sz53_table]
        or al, byte[rsi + rcx]
        or al, dl
        or al, 2
e80_LBB2_1641:
        mov byte[r14 + 20], al
        jmp e80_LBB2_1646
e80_LBB2_1642:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 28]
        jmp e80_LBB2_1644
e80_LBB2_1643:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 30]
e80_LBB2_1644:
        movzx eax, ax
        mov al, byte[r13 + rax]
        mov byte[r14 + 24], al
e80_LBB2_1645:
        add ebx, 3
        mov word[r14 + 32], bx
e80_LBB2_1646:
        lea eax, [r12 - 19]
        jmp e80_LBB2_1693
e80_LBB2_1647:
        mov al, byte[r14 + 29]
        jmp e80_LBB2_1651
e80_LBB2_1648:
        movsx eax, byte[r13 + rsi]
        add ebx, 3
        mov word[r14 + 32], bx
        add ax, word[r14 + 28]
        jmp e80_LBB2_1649
e80_LBB2_1650:
        mov al, byte[r14 + 31]
e80_LBB2_1651:
        mov byte[r14 + 24], al
        jmp e80_LBB2_1692
e80_LBB2_1652:
        movsx eax, byte[r13 + rsi]
        add ebx, 3
        mov word[r14 + 32], bx
        add ax, word[r14 + 30]
e80_LBB2_1649:
        movzx eax, ax
        mov al, byte[r13 + rax]
        mov byte[r14 + 26], al
        jmp e80_LBB2_1646
e80_LBB2_1653:
        movzx edx, byte[r14 + 21]
        movzx eax, byte[r14 + 28]
        jmp e80_LBB2_1655
e80_LBB2_1654:
        movzx edx, byte[r14 + 21]
        movzx eax, byte[r14 + 30]
e80_LBB2_1655:
        mov ecx, edx
        sub ecx, eax
e80_LBB2_1656:
        shr edx, 3
        and edx, -15
        shr eax, 2
        and eax, -30
        or eax, edx
        mov byte[r14 + 21], cl
        mov edx, ecx
        movzx esi, cl
        shr ecx, 1
        and ecx, 68
        or ecx, eax
        shr edx, 8
        mov eax, ecx
        and eax, 7
        lea rdi, [halfcarry_sub_table]
        mov al, byte[rax + rdi]
        shr ecx, 4
        lea rdi, [overflow_sub_table]
        or al, byte[rcx + rdi]
        and dl, 1
        lea rcx, [sz53_table]
        or al, byte[rsi + rcx]
        or al, dl
        or al, 2
        jmp e80_LBB2_1691
e80_LBB2_1657:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 28]
        jmp e80_LBB2_1658
e80_LBB2_1659:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 30]
e80_LBB2_1658:
        movzx eax, ax
        movzx ecx, byte[r13 + rax]
        add ebx, 3
        mov word[r14 + 32], bx
        movzx edx, byte[r14 + 21]
        lea eax, [rdx + rcx]
        shr edx, 3
        and edx, -15
        shr ecx, 2
        and ecx, -30
        or ecx, edx
        mov edx, eax
        shr dl, 1
        movzx edx, dl
        and edx, 68
        or edx, ecx
        mov byte[r14 + 21], al
        cmp eax, 256
        setae cl
        mov esi, edx
        and esi, 7
        shr edx, 4
        lea rdi, [overflow_add_table]
        mov dl, byte[rdx + rdi]
        lea rdi, [halfcarry_add_table]
        or dl, byte[rsi + rdi]
        movzx eax, al
        or dl, cl
        lea rcx, [sz53_table]
        or dl, byte[rax + rcx]
        mov byte[r14 + 20], dl
        jmp e80_LBB2_1646
e80_LBB2_1660:
        movzx ecx, byte[r14 + 21]
        movzx edx, byte[r14 + 28]
        jmp e80_LBB2_1662
e80_LBB2_1661:
        movzx ecx, byte[r14 + 21]
        movzx edx, byte[r14 + 30]
e80_LBB2_1662:
        lea eax, [rdx + rcx]
        shr ecx, 3
        and ecx, -15
        shr edx, 2
        and edx, -30
        or edx, ecx
        mov ecx, eax
        shr cl, 1
        movzx ecx, cl
        and ecx, 68
        or ecx, edx
        mov byte[r14 + 21], al
        cmp eax, 256
        setae dl
        mov esi, ecx
        and esi, 7
        shr ecx, 4
        lea rdi, [overflow_add_table]
        mov cl, byte[rcx + rdi]
        lea rdi, [halfcarry_add_table]
        or cl, byte[rsi + rdi]
        movzx eax, al
        or cl, dl
        lea rdx, [sz53_table]
        or cl, byte[rax + rdx]
        jmp e80_LBB2_1670
e80_LBB2_1663:
        movsx ecx, byte[r13 + rsi]
        add cx, word[r14 + 28]
        jmp e80_LBB2_1664
e80_LBB2_1666:
        movsx ecx, byte[r13 + rsi]
        add cx, word[r14 + 30]
e80_LBB2_1664:
        mov eax, r12d
        cmp cx, 16384
        jb e80_LBB2_1634
        mov al, byte[r14 + 25]
        movzx ecx, cx
        mov byte[r13 + rcx], al
        movzx edi, word[r14 + 32]
        mov eax, dword[r14 + 60]
        jmp e80_LBB2_1634
e80_LBB2_1667:
        movzx edx, byte[r14 + 21]
        movzx eax, byte[r14 + 28]
        jmp e80_LBB2_1669
e80_LBB2_1668:
        movzx edx, byte[r14 + 21]
        movzx eax, byte[r14 + 30]
e80_LBB2_1669:
        movzx ecx, byte[r14 + 20]
        and ecx, 1
        add ecx, eax
        add ecx, edx
        shr edx, 3
        and edx, -15
        shr eax, 2
        and eax, -30
        or eax, edx
        mov byte[r14 + 21], cl
        mov edx, ecx
        movzx esi, cl
        shr ecx, 1
        and ecx, 68
        or ecx, eax
        shr edx, 8
        mov eax, ecx
        and eax, 7
        shr ecx, 4
        lea rdi, [overflow_add_table]
        mov cl, byte[rcx + rdi]
        lea rdi, [halfcarry_add_table]
        or cl, byte[rax + rdi]
        lea rax, [sz53_table]
        or cl, byte[rsi + rax]
        or cl, dl
e80_LBB2_1670:
        mov byte[r14 + 20], cl
        jmp e80_LBB2_1692
e80_LBB2_1671:
        mov al, byte[r14 + 25]
        jmp e80_LBB2_1696
e80_LBB2_1672:
        mov al, byte[r14 + 25]
        jmp e80_LBB2_1698
e80_LBB2_1673:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 28]
        jmp e80_LBB2_1674
e80_LBB2_1678:
        movsx eax, byte[r13 + rsi]
        add ax, word[r14 + 30]
e80_LBB2_1674:
        add ebx, 3
        mov word[r14 + 32], bx
        movzx eax, ax
        mov cl, byte[r13 + rax]
        inc cl
        sete dl
        mov sil, byte[r14 + 20]
        and sil, 1
        cmp cl, -128
        sete dil
        shl dil, 2
        test cl, 15
        sete r8b
        shl r8b, 4
        shl dl, 6
        or dl, dil
        or dl, r8b
        movzx edi, cl
        lea r8, [sz53_table]
        or sil, byte[rdi + r8]
        or sil, dl
        mov byte[r14 + 20], sil
e80_LBB2_1675:
        mov edx, r12d
        cmp ax, 16384
        jb e80_LBB2_1677
        mov byte[r13 + rax], cl
        mov edx, dword[r15]
e80_LBB2_1677:
        add edx, -23
        mov dword[r15], edx
        jmp e80_LBB2_1694
e80_LBB2_1679:
        mov al, byte[r14 + 22]
        jmp e80_LBB2_1696
e80_LBB2_1680:
        mov al, byte[r14 + 22]
        jmp e80_LBB2_1698
e80_LBB2_1681:
        mov al, byte[r14 + 25]
e80_LBB2_1682:
        mov byte[r14 + 28], al
        jmp e80_LBB2_1692
e80_LBB2_1683:
        mov al, byte[r14 + 25]
e80_LBB2_1684:
        mov byte[r14 + 30], al
        jmp e80_LBB2_1692
e80_LBB2_1685:
        mov al, byte[r13 + rsi]
        mov byte[r14 + 28], al
        jmp e80_LBB2_1687
e80_LBB2_1686:
        mov al, byte[r13 + rsi]
        mov byte[r14 + 30], al
e80_LBB2_1687:
        add ebx, 3
        mov word[r14 + 32], bx
        lea eax, [r12 - 11]
        jmp e80_LBB2_1693
e80_LBB2_1688:
        mov al, byte[r14 + 20]
        mov cl, byte[r14 + 28]
        and al, 1
        test cl, 15
        sete dl
        shl dl, 4
        or dl, al
        or dl, 2
        mov byte[r14 + 20], dl
        dec cl
        mov byte[r14 + 28], cl
        jmp e80_LBB2_1690
e80_LBB2_1689:
        mov al, byte[r14 + 20]
        mov cl, byte[r14 + 30]
        and al, 1
        test cl, 15
        sete dl
        shl dl, 4
        or dl, al
        or dl, 2
        mov byte[r14 + 20], dl
        dec cl
        mov byte[r14 + 30], cl
e80_LBB2_1690:
        cmp cl, 127
        sete al
        shl al, 2
        movzx ecx, cl
        lea rsi, [sz53_table]
        or al, byte[rcx + rsi]
        or al, dl
e80_LBB2_1691:
        mov byte[r14 + 20], al
e80_LBB2_1692:
        lea eax, [r12 - 8]
e80_LBB2_1693:
        mov dword[r14 + 60], eax
e80_LBB2_1694:
        and dword[r14 + 16], 0
        jmp e80_LBB2_4
e80_LBB2_1695:
        mov al, byte[r14 + 28]
e80_LBB2_1696:
        mov byte[r14 + 29], al
        jmp e80_LBB2_1692
e80_LBB2_1697:
        mov al, byte[r14 + 30]
e80_LBB2_1698:
        mov byte[r14 + 31], al
        jmp e80_LBB2_1692
e80_LBB2_1699:
        movzx eax, word[r14 + 28]
        lea ecx, [rax + rax]
        mov edx, eax
        and edx, 2048
        mov esi, edx
        shr esi, 11
        shr edx, 10
        or edx, esi
        mov esi, eax
        shr esi, 8
        and esi, 4
        or esi, edx
        mov word[r14 + 28], cx
        jmp e80_LBB2_1700
e80_LBB2_1701:
        movzx eax, word[r14 + 30]
        lea ecx, [rax + rax]
        mov edx, eax
        and edx, 2048
        mov esi, edx
        shr esi, 11
        shr edx, 10
        or edx, esi
        mov esi, eax
        shr esi, 8
        and esi, 4
        or esi, edx
        mov word[r14 + 30], cx
e80_LBB2_1700:
        mov cl, byte[r14 + 20]
        and cl, -60
        mov edx, eax
        shr edx, 15
        shr eax, 7
        and eax, 40
        or eax, edx
        or al, cl
        lea rcx, [halfcarry_add_table]
        or al, byte[rsi + rcx]
        mov byte[r14 + 20], al
e80_LBB2_1621:
        lea eax, [r12 - 15]
        jmp e80_LBB2_1693
e80_LBB2_1702:
        mov al, byte[r14 + 29]
        jmp e80_LBB2_1704
e80_LBB2_1703:
        mov al, byte[r14 + 31]
e80_LBB2_1704:
        mov byte[r14 + 23], al
        jmp e80_LBB2_1692
e80_LBB2_1705:
        mov esi, r12d
        mov r11, qword[rbp - 96]
        mov rbx, r8
        pcmpeqd xmm1, xmm1
        mov qword[rbp - 104], rdx
        mov rdx, r9
        mov r13d, r10d
e80_LBB2_1706:
        mov r8d, eax
        shr r8b, 6
        and r8b, 2
        mov r9b, -2
        sub r9b, r13b
        cmp r9b, al
        setb r9b
        mov r10d, r9d
        shl r10b, 4
        or r10b, r9b
        or r10b, r8b
        or r10b, dil
        mov byte[rdx], r10b
        and al, 7
        shl r13b, 3
        and r13b, 56
        or r13b, al
        movzx eax, r13b
        lea rdi, [ioblock_inc1_table]
        mov al, byte[rax + rdi]
        lea rdi, [ioblock_2_table]
        mov r8, qword[rbp - 104]
        xor al, byte[r8 + rdi]
        or al, r10b
        mov byte[rdx], al
        inc ecx
        jmp e80_LBB2_1711
e80_LBB2_1707:
        mov r11d, ebx
        mov edx, r12d
        mov rbx, r9
        mov qword[rbp - 104], rdi
        mov rdi, r10
        mov r13d, r11d
e80_LBB2_1708:
        mov r9d, eax
        shr r9b, 6
        and r9b, 2
        mov r10b, -2
        sub r10b, r13b
        cmp r10b, al
        setb r10b
        mov r11d, r10d
        shl r11b, 4
        or r11b, r10b
        or r11b, r9b
        or r11b, r8b
        mov byte[rdi], r11b
        and al, 7
        shl r13b, 3
        and r13b, 56
        or r13b, al
        movzx eax, r13b
        lea r8, [ioblock_inc1_table]
        mov al, byte[rax + r8]
        lea r8, [ioblock_2_table]
        mov r9, qword[rbp - 104]
        xor al, byte[r9 + r8]
        or al, r11b
        mov byte[rdi], al
        inc esi
        jmp e80_LBB2_1716
e80_LBB2_1709:
        mov esi, r12d
        mov r11, qword[rbp - 96]
        mov rbx, r8
        pcmpeqd xmm1, xmm1
        mov qword[rbp - 104], rdx
        mov rdx, r9
        mov r13d, r10d
e80_LBB2_1710:
        mov r8d, eax
        shr r8b, 6
        and r8b, 2
        mov r9d, r13d
        neg r9b
        cmp al, r9b
        seta r9b
        mov r10d, r9d
        shl r10b, 4
        or r10b, r9b
        or r10b, r8b
        or r10b, dil
        mov byte[rdx], r10b
        and al, 7
        shl r13b, 3
        and r13b, 56
        or r13b, al
        movzx eax, r13b
        lea rdi, [ioblock_dec1_table]
        mov al, byte[rax + rdi]
        lea rdi, [ioblock_2_table]
        mov r8, qword[rbp - 104]
        xor al, byte[r8 + rdi]
        or al, r10b
        mov byte[rdx], al
        dec ecx
e80_LBB2_1711:
        mov word[rbx], cx
        add esi, -16
        mov dword[r15], esi
        mov r10, rbx
        jmp e80_LBB2_4
e80_LBB2_1712:
        movq xmm0, rcx
        mov ecx, r12d
e80_LBB2_1713:
        paddw xmm0, xmm1
        movd dword[rdx], xmm0
        mov rdx, qword[rbp - 64]
        dec word[rdx]
        sete dl
        setne sil
        mov rdi, qword[rbp - 56]
        add al, byte[rdi]
        mov r8, qword[rbp - 48]
        mov dil, byte[r8]
        and dil, -63
        shl sil, 2
        or sil, dil
        mov edi, eax
        and dil, 8
        or dil, sil
        shl al, 4
        and al, 32
        or al, dil
        lea esi, [rcx - 17]
e80_LBB2_1298:
        mov byte[r8], al
        mov dword[r15], esi
        test dl, dl
        jne e80_LBB2_4
        add word[r11], -2
        add ecx, -21
        mov dword[r15], ecx
        jmp e80_LBB2_4
e80_LBB2_1714:
        mov r11d, ebx
        mov edx, r12d
        mov rbx, r9
        mov qword[rbp - 104], rdi
        mov rdi, r10
        mov r13d, r11d
e80_LBB2_1715:
        mov r9d, eax
        shr r9b, 6
        and r9b, 2
        mov r10d, r13d
        neg r10b
        cmp al, r10b
        seta r10b
        mov r11d, r10d
        shl r11b, 4
        or r11b, r10b
        or r11b, r9b
        or r11b, r8b
        mov byte[rdi], r11b
        and al, 7
        shl r13b, 3
        and r13b, 56
        or r13b, al
        movzx eax, r13b
        lea r8, [ioblock_dec1_table]
        mov al, byte[rax + r8]
        lea r8, [ioblock_2_table]
        mov r9, qword[rbp - 104]
        xor al, byte[r9 + r8]
        or al, r11b
        mov byte[rdi], al
        dec esi
e80_LBB2_1716:
        mov word[rbx], si
        test cl, cl
        mov r10, rbx
        pcmpeqd xmm1, xmm1
        je e80_LBB2_1718
        mov r11, qword[rbp - 96]
        add word[r11], -2
        add edx, -5
        jmp e80_LBB2_1719
e80_LBB2_1718:
        mov r11, qword[rbp - 96]
e80_LBB2_1719:
        add edx, -16
        jmp e80_LBB2_432
e80_LBB2_1722:
        mov rcx, qword[rbp - 64]
        jmp e80_LBB2_2043
e80_LBB2_1723:
        mov al, byte[r14 + 27]
        rol al, 1
        mov byte[r14 + 27], al
        jmp e80_LBB2_1902
e80_LBB2_1724:
        mov rdx, qword[rbp - 56]
        jmp e80_LBB2_2061
e80_LBB2_1725:
        mov rsi, qword[rbp - 80]
        jmp e80_LBB2_2007
e80_LBB2_1726:
        mov al, byte[r14 + 25]
        lea ecx, [rax + rax]
        movzx edx, byte[r14 + 20]
        and edx, 1
        movzx ecx, cl
        or rcx, rdx
        mov byte[r14 + 25], cl
        jmp e80_LBB2_1828
e80_LBB2_1727:
        mov rdx, qword[rbp - 64]
        jmp e80_LBB2_1859
e80_LBB2_1728:
        movzx eax, word[r10]
        mov dl, byte[r13 + rax]
        lea ecx, [rdx + rdx]
        mov rdi, qword[rbp - 48]
        movzx esi, byte[rdi]
        and esi, 1
        movzx ecx, cl
        or rcx, rsi
        shr dl, 7
        lea rsi, [sz53p_table]
        or dl, byte[rsi + rcx]
        mov byte[rdi], dl
        jmp e80_LBB2_2018
e80_LBB2_1729:
        movzx eax, word[r10]
        mov cl, byte[r13 + rax]
        rol cl, 1
        mov edx, ecx
        and dl, 1
        movzx esi, cl
        lea rdi, [sz53p_table]
        or dl, byte[rsi + rdi]
        mov rsi, qword[rbp - 48]
        mov byte[rsi], dl
        jmp e80_LBB2_2053
e80_LBB2_1730:
        mov rdx, qword[rbp - 80]
        jmp e80_LBB2_1859
e80_LBB2_1731:
        mov rdx, qword[rbp - 72]
        jmp e80_LBB2_1859
e80_LBB2_1732:
        mov al, byte[r14 + 20]
        mov cl, byte[r14 + 25]
        jmp e80_LBB2_2022
e80_LBB2_1733:
        mov rcx, qword[rbp - 72]
        jmp e80_LBB2_2043
e80_LBB2_1734:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 72]
        jmp e80_LBB2_2009
e80_LBB2_1735:
        movzx eax, word[r10]
        mov cl, byte[r13 + rax]
        mov edx, ecx
        and dl, 1
        mov r8, qword[rbp - 48]
        mov byte[r8], dl
        mov esi, ecx
        and sil, -128
        shr cl, 1
        or cl, sil
        jmp e80_LBB2_2052
e80_LBB2_1736:
        mov al, byte[r10]
        mov ecx, eax
        and cl, 1
        mov rsi, qword[rbp - 48]
        mov byte[rsi], cl
        mov edx, eax
        and dl, -128
        shr al, 1
        or al, dl
        jmp e80_LBB2_2058
e80_LBB2_1737:
        mov rsi, qword[rbp - 80]
        jmp e80_LBB2_2000
e80_LBB2_1738:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 64]
        jmp e80_LBB2_2030
e80_LBB2_1739:
        mov al, byte[r14 + 27]
        mov ecx, eax
        shr cl, 7
        mov byte[r14 + 20], cl
        add al, al
        movzx eax, al
        lea rdx, [rax + 1]
        mov byte[r14 + 27], dl
        jmp e80_LBB2_1794
e80_LBB2_1740:
        movzx eax, byte[r10]
        mov ecx, eax
        and cl, 1
        mov rsi, qword[rbp - 48]
        mov byte[rsi], cl
        shr eax, 1
        mov byte[r10], al
        jmp e80_LBB2_2064
e80_LBB2_1741:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 80]
        jmp e80_LBB2_2015
e80_LBB2_1742:
        mov al, byte[r10]
        rol al, 1
        mov byte[r10], al
        jmp e80_LBB2_2044
e80_LBB2_1743:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 80]
        jmp e80_LBB2_1996
e80_LBB2_1744:
        mov al, byte[r14 + 20]
        mov cl, byte[r14 + 27]
        jmp e80_LBB2_2002
e80_LBB2_1745:
        and byte[r14 + 27], -2
        jmp e80_LBB2_2076
e80_LBB2_1746:
        mov al, byte[r14 + 20]
        mov cl, byte[r14 + 25]
        jmp e80_LBB2_1754
e80_LBB2_1747:
        mov al, byte[r14 + 20]
        mov cl, byte[r14 + 25]
        jmp e80_LBB2_1784
e80_LBB2_1748:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 72]
        jmp e80_LBB2_1980
e80_LBB2_1749:
        mov rdx, qword[rbp - 64]
        jmp e80_LBB2_2061
e80_LBB2_1750:
        mov rsi, qword[rbp - 56]
        jmp e80_LBB2_1904
e80_LBB2_1751:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 56]
        jmp e80_LBB2_2015
e80_LBB2_1752:
        mov al, byte[r14 + 25]
        mov ecx, eax
        shr cl, 7
        mov byte[r14 + 20], cl
        add al, al
        jmp e80_LBB2_2024
e80_LBB2_1753:
        mov al, byte[r14 + 20]
        mov cl, byte[r14 + 27]
e80_LBB2_1754:
        and al, 1
        mov edx, ecx
        and dl, 40
        or dl, al
        test cl, 2
        jmp e80_LBB2_2047
e80_LBB2_1755:
        mov al, byte[r14 + 20]
        mov cl, byte[r14 + 25]
        jmp e80_LBB2_1757
e80_LBB2_1756:
        mov al, byte[r14 + 20]
        mov cl, byte[r14 + 27]
e80_LBB2_1757:
        and al, 1
        mov edx, ecx
        and dl, 40
        or dl, al
        test cl, 32
        jmp e80_LBB2_2047
e80_LBB2_1758:
        mov rax, qword[rbp - 64]
        jmp e80_LBB2_1961
e80_LBB2_1759:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov cl, byte[r10]
        jmp e80_LBB2_2027
e80_LBB2_1760:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov cl, byte[r10]
        jmp e80_LBB2_2016
e80_LBB2_1761:
        and byte[r10], -2
        jmp e80_LBB2_2066
e80_LBB2_1762:
        movzx eax, word[r10]
        mov al, byte[r13 + rax]
        mov rsi, qword[rbp - 48]
        mov cl, byte[rsi]
        and cl, 1
        mov edx, eax
        and dl, 40
        or dl, cl
        test al, 4
        jmp e80_LBB2_1940
e80_LBB2_1763:
        mov rax, qword[rbp - 72]
        jmp e80_LBB2_1958
e80_LBB2_1764:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 80]
        jmp e80_LBB2_2009
e80_LBB2_1765:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 56]
        jmp e80_LBB2_2030
e80_LBB2_1766:
        and byte[r14 + 25], -5
        jmp e80_LBB2_2076
e80_LBB2_1767:
        movzx eax, word[r10]
        mov al, byte[r13 + rax]
        mov rsi, qword[rbp - 48]
        mov cl, byte[rsi]
        and cl, 1
        mov edx, eax
        and dl, 40
        or dl, cl
        test al, 64
        jmp e80_LBB2_1940
e80_LBB2_1768:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 80]
        jmp e80_LBB2_2030
e80_LBB2_1769:
        and byte[r14 + 27], -33
        jmp e80_LBB2_2076
e80_LBB2_1770:
        and byte[r14 + 27], -17
        jmp e80_LBB2_2076
e80_LBB2_1771:
        and byte[r10], -5
        jmp e80_LBB2_2066
e80_LBB2_1772:
        mov rdi, qword[rbp - 72]
        mov al, byte[rdi]
        mov rsi, qword[rbp - 48]
        mov cl, byte[rsi]
        mov edx, eax
        shr dl, 1
        shl cl, 7
        or cl, dl
        mov byte[rdi], cl
        jmp e80_LBB2_2050
e80_LBB2_1773:
        mov al, byte[r14 + 27]
        mov ecx, eax
        and cl, 1
        mov byte[r14 + 20], cl
        mov edx, eax
        and dl, -128
        shr al, 1
        or al, dl
        jmp e80_LBB2_2072
e80_LBB2_1774:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 80]
        jmp e80_LBB2_2033
e80_LBB2_1775:
        mov rdi, qword[rbp - 72]
        mov al, byte[rdi]
        mov ecx, eax
        and cl, 1
        mov rsi, qword[rbp - 48]
        mov byte[rsi], cl
        mov edx, eax
        and dl, -128
        shr al, 1
        or al, dl
        mov byte[rdi], al
        jmp e80_LBB2_2063
e80_LBB2_1776:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 72]
        jmp e80_LBB2_2033
e80_LBB2_1777:
        mov rax, qword[rbp - 80]
        jmp e80_LBB2_1965
e80_LBB2_1778:
        mov rax, qword[rbp - 56]
        jmp e80_LBB2_1949
e80_LBB2_1779:
        mov rax, qword[rbp - 56]
        jmp e80_LBB2_1976
e80_LBB2_1780:
        movzx ecx, word[r10]
        mov eax, r12d
        cmp rcx, 16384
        jb e80_LBB2_1993
        and byte[r13 + rcx], -5
        jmp e80_LBB2_1992
e80_LBB2_1782:
        mov rax, qword[rbp - 64]
        jmp e80_LBB2_1969
e80_LBB2_1783:
        mov al, byte[r14 + 20]
        mov cl, byte[r14 + 27]
e80_LBB2_1784:
        and al, 1
        mov edx, ecx
        and dl, 40
        or dl, al
        test cl, 16
        jmp e80_LBB2_2047
e80_LBB2_1785:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 56]
        jmp e80_LBB2_1996
e80_LBB2_1786:
        and byte[r14 + 25], -65
        jmp e80_LBB2_2076
e80_LBB2_1787:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 56]
        jmp e80_LBB2_2033
e80_LBB2_1788:
        and byte[r14 + 25], -17
        jmp e80_LBB2_2076
e80_LBB2_1789:
        or byte[r10], 2
        jmp e80_LBB2_2066
e80_LBB2_1790:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 64]
        jmp e80_LBB2_2015
e80_LBB2_1791:
        movzx eax, word[r10]
        mov al, byte[r13 + rax]
        mov rsi, qword[rbp - 48]
        mov cl, byte[rsi]
        and cl, 1
        mov edx, eax
        and dl, 40
        or dl, cl
        test al, 2
        jmp e80_LBB2_1940
e80_LBB2_1792:
        mov rax, qword[rbp - 56]
        jmp e80_LBB2_1972
e80_LBB2_1793:
        mov al, byte[r14 + 25]
        mov ecx, eax
        shr cl, 7
        mov byte[r14 + 20], cl
        add al, al
        movzx eax, al
        lea rdx, [rax + 1]
        mov byte[r14 + 25], dl
e80_LBB2_1794:
        lea rdx, [sz53p_table]
        or cl, byte[rax + rdx + 1]
        jmp e80_LBB2_2075
e80_LBB2_1795:
        or byte[r14 + 27], 4
        jmp e80_LBB2_2076
e80_LBB2_1796:
        mov rax, qword[rbp - 64]
        jmp e80_LBB2_1976
e80_LBB2_1797:
        mov al, byte[r14 + 20]
        mov cl, byte[r14 + 27]
        mov edx, ecx
        shr dl, 1
        shl al, 7
        or al, dl
        mov byte[r14 + 27], al
        jmp e80_LBB2_2068
e80_LBB2_1798:
        mov rsi, qword[rbp - 80]
        jmp e80_LBB2_2038
e80_LBB2_1799:
        movzx eax, word[r10]
        mov al, byte[r13 + rax]
        mov rsi, qword[rbp - 48]
        mov cl, byte[rsi]
        and cl, 1
        mov edx, eax
        and dl, 40
        or dl, cl
        test al, 8
        jmp e80_LBB2_1940
e80_LBB2_1800:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov cl, byte[r10]
        jmp e80_LBB2_1997
e80_LBB2_1801:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 80]
        jmp e80_LBB2_1911
e80_LBB2_1802:
        and byte[r10], -3
        jmp e80_LBB2_2066
e80_LBB2_1803:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 80]
        jmp e80_LBB2_2026
e80_LBB2_1804:
        mov rax, qword[rbp - 72]
        jmp e80_LBB2_1961
e80_LBB2_1805:
        movzx ecx, word[r10]
        mov eax, r12d
        cmp rcx, 16384
        jb e80_LBB2_1993
        and byte[r13 + rcx], -3
        jmp e80_LBB2_1992
e80_LBB2_1807:
        and byte[r10], 127
        jmp e80_LBB2_2066
e80_LBB2_1808:
        mov rax, qword[rbp - 56]
        jmp e80_LBB2_1958
e80_LBB2_1809:
        mov rax, qword[rbp - 80]
        jmp e80_LBB2_1969
e80_LBB2_1810:
        or byte[r14 + 25], 8
        jmp e80_LBB2_2076
e80_LBB2_1811:
        or byte[r14 + 25], 2
        jmp e80_LBB2_2076
e80_LBB2_1812:
        and byte[r14 + 27], -5
        jmp e80_LBB2_2076
e80_LBB2_1813:
        mov rax, qword[rbp - 80]
        jmp e80_LBB2_1953
e80_LBB2_1814:
        mov rax, qword[rbp - 56]
        jmp e80_LBB2_1889
e80_LBB2_1815:
        and byte[r14 + 27], -65
        jmp e80_LBB2_2076
e80_LBB2_1816:
        or byte[r14 + 27], 8
        jmp e80_LBB2_2076
e80_LBB2_1817:
        mov rax, qword[rbp - 72]
        jmp e80_LBB2_1936
e80_LBB2_1818:
        mov al, byte[r14 + 20]
        mov cl, byte[r14 + 27]
        jmp e80_LBB2_1986
e80_LBB2_1819:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 72]
        jmp e80_LBB2_1911
e80_LBB2_1820:
        and byte[r14 + 25], 127
        jmp e80_LBB2_2076
e80_LBB2_1821:
        or byte[r14 + 27], 16
        jmp e80_LBB2_2076
e80_LBB2_1822:
        or byte[r10], 8
        jmp e80_LBB2_2066
e80_LBB2_1823:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 80]
        jmp e80_LBB2_1980
e80_LBB2_1824:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov cl, byte[r10]
        jmp e80_LBB2_1981
e80_LBB2_1825:
        mov rax, qword[rbp - 56]
        jmp e80_LBB2_1929
e80_LBB2_1826:
        and byte[r14 + 27], 127
        jmp e80_LBB2_2076
e80_LBB2_1827:
        mov al, byte[r14 + 27]
        lea ecx, [rax + rax]
        movzx edx, byte[r14 + 20]
        and edx, 1
        movzx ecx, cl
        or rcx, rdx
        mov byte[r14 + 27], cl
e80_LBB2_1828:
        shr al, 7
        lea rdx, [sz53p_table]
        or al, byte[rdx + rcx]
        mov byte[r14 + 20], al
        jmp e80_LBB2_2076
e80_LBB2_1829:
        mov rax, qword[rbp - 72]
        jmp e80_LBB2_1953
e80_LBB2_1830:
        mov rax, qword[rbp - 64]
        jmp e80_LBB2_1897
e80_LBB2_1831:
        movzx ecx, word[r10]
        mov eax, r12d
        cmp rcx, 16384
        jb e80_LBB2_1993
        or byte[r13 + rcx], 8
        jmp e80_LBB2_1992
e80_LBB2_1833:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 56]
        jmp e80_LBB2_2009
e80_LBB2_1834:
        mov rax, qword[rbp - 56]
        jmp e80_LBB2_1951
e80_LBB2_1835:
        and byte[r14 + 25], -3
        jmp e80_LBB2_2076
e80_LBB2_1836:
        mov rdi, qword[rbp - 72]
        mov al, byte[rdi]
        mov ecx, eax
        shr cl, 7
        mov rsi, qword[rbp - 48]
        mov byte[rsi], cl
        add al, al
        movzx eax, al
        lea rdx, [rax + 1]
        mov byte[rdi], dl
        jmp e80_LBB2_1978
e80_LBB2_1837:
        mov rax, qword[rbp - 56]
        jmp e80_LBB2_1893
e80_LBB2_1838:
        or byte[r10], 1
        jmp e80_LBB2_2066
e80_LBB2_1839:
        movzx eax, word[r10]
        mov al, byte[r13 + rax]
        mov rsi, qword[rbp - 48]
        mov cl, byte[rsi]
        and cl, 1
        mov edx, eax
        and dl, 40
        or dl, cl
        test al, al
        mov eax, 144
        push 84
        pop rcx
        cmovns eax, ecx
        jmp e80_LBB2_1941
e80_LBB2_1840:
        and byte[r10], -33
        jmp e80_LBB2_2066
e80_LBB2_1841:
        or byte[r14 + 27], 64
        jmp e80_LBB2_2076
e80_LBB2_1842:
        movzx ecx, word[r10]
        mov eax, r12d
        cmp rcx, 16384
        jb e80_LBB2_1993
        and byte[r13 + rcx], -2
        jmp e80_LBB2_1992
e80_LBB2_1844:
        movzx ecx, word[r10]
        mov eax, r12d
        cmp rcx, 16384
        jb e80_LBB2_1993
        and byte[r13 + rcx], -33
        jmp e80_LBB2_1992
e80_LBB2_1846:
        movzx ecx, word[r10]
        mov eax, r12d
        cmp rcx, 16384
        jb e80_LBB2_1993
        or byte[r13 + rcx], 2
        jmp e80_LBB2_1992
e80_LBB2_1848:
        mov rax, qword[rbp - 72]
        jmp e80_LBB2_1893
e80_LBB2_1849:
        mov rax, qword[rbp - 56]
        jmp e80_LBB2_1953
e80_LBB2_1850:
        mov rax, qword[rbp - 80]
        jmp e80_LBB2_1949
e80_LBB2_1851:
        mov rax, qword[rbp - 72]
        jmp e80_LBB2_1889
e80_LBB2_1852:
        mov rax, qword[rbp - 56]
        jmp e80_LBB2_1969
e80_LBB2_1853:
        mov rax, qword[rbp - 72]
        jmp e80_LBB2_1897
e80_LBB2_1854:
        movzx eax, word[r10]
        mov al, byte[r13 + rax]
        mov rsi, qword[rbp - 48]
        mov cl, byte[rsi]
        and cl, 1
        mov edx, eax
        and dl, 40
        or dl, cl
        test al, 1
        jmp e80_LBB2_1940
e80_LBB2_1855:
        mov rsi, qword[rbp - 64]
        jmp e80_LBB2_1904
e80_LBB2_1856:
        movzx ecx, word[r10]
        mov eax, r12d
        cmp rcx, 16384
        jb e80_LBB2_1993
        or byte[r13 + rcx], 64
        jmp e80_LBB2_1992
e80_LBB2_1858:
        mov rdx, qword[rbp - 56]
e80_LBB2_1859:
        mov al, byte[rdx]
        mov ecx, eax
        shr cl, 7
        mov rsi, qword[rbp - 48]
        mov byte[rsi], cl
        add al, al
        jmp e80_LBB2_2062
e80_LBB2_1860:
        movzx ecx, word[r10]
        mov eax, r12d
        cmp rcx, 16384
        jb e80_LBB2_1993
        or byte[r13 + rcx], 16
        jmp e80_LBB2_1992
e80_LBB2_1862:
        movzx eax, byte[r14 + 25]
        mov ecx, eax
        and cl, 1
        mov byte[r14 + 20], cl
        shr eax, 1
        mov byte[r14 + 25], al
        jmp e80_LBB2_2074
e80_LBB2_1863:
        mov rax, qword[rbp - 56]
        jmp e80_LBB2_1931
e80_LBB2_1864:
        or byte[r10], -128
        jmp e80_LBB2_2066
e80_LBB2_1865:
        movzx eax, word[r10]
        mov al, byte[r13 + rax]
        mov rsi, qword[rbp - 48]
        mov cl, byte[rsi]
        and cl, 1
        mov edx, eax
        and dl, 40
        or dl, cl
        test al, 16
        jmp e80_LBB2_1940
e80_LBB2_1866:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 64]
        jmp e80_LBB2_1911
e80_LBB2_1867:
        mov rax, qword[rbp - 80]
        jmp e80_LBB2_1897
e80_LBB2_1868:
        and byte[r14 + 25], -2
        jmp e80_LBB2_2076
e80_LBB2_1869:
        mov rax, qword[rbp - 80]
        jmp e80_LBB2_1889
e80_LBB2_1870:
        or byte[r14 + 27], -128
        jmp e80_LBB2_2076
e80_LBB2_1871:
        mov rax, qword[rbp - 80]
        jmp e80_LBB2_1893
e80_LBB2_1872:
        mov rsi, qword[rbp - 56]
        jmp e80_LBB2_2007
e80_LBB2_1873:
        mov rcx, qword[rbp - 80]
        jmp e80_LBB2_2043
e80_LBB2_1874:
        mov rax, qword[rbp - 72]
        jmp e80_LBB2_1972
e80_LBB2_1875:
        and byte[r10], -9
        jmp e80_LBB2_2066
e80_LBB2_1876:
        mov rax, qword[rbp - 80]
        jmp e80_LBB2_1931
e80_LBB2_1877:
        movzx ecx, word[r10]
        mov eax, r12d
        cmp rcx, 16384
        jb e80_LBB2_1993
        or byte[r13 + rcx], 32
        jmp e80_LBB2_1992
e80_LBB2_1879:
        mov rax, qword[rbp - 64]
        jmp e80_LBB2_1972
e80_LBB2_1880:
        movzx ecx, word[r10]
        mov eax, r12d
        cmp rcx, 16384
        jb e80_LBB2_1993
        or byte[r13 + rcx], 4
        jmp e80_LBB2_1992
e80_LBB2_1882:
        mov rax, qword[rbp - 72]
        jmp e80_LBB2_1965
e80_LBB2_1883:
        mov rax, qword[rbp - 72]
        jmp e80_LBB2_1929
e80_LBB2_1884:
        or byte[r14 + 25], 1
        jmp e80_LBB2_2076
e80_LBB2_1885:
        or byte[r14 + 25], -128
        jmp e80_LBB2_2076
e80_LBB2_1886:
        movzx ecx, word[r10]
        mov eax, r12d
        cmp rcx, 16384
        jb e80_LBB2_1993
        and byte[r13 + rcx], 127
        jmp e80_LBB2_1992
e80_LBB2_1888:
        mov rax, qword[rbp - 64]
e80_LBB2_1889:
        or byte[rax], 1
        jmp e80_LBB2_2066
e80_LBB2_1890:
        or byte[r14 + 25], 32
        jmp e80_LBB2_2076
e80_LBB2_1891:
        or byte[r14 + 25], 64
        jmp e80_LBB2_2076
e80_LBB2_1892:
        mov rax, qword[rbp - 64]
e80_LBB2_1893:
        or byte[rax], -128
        jmp e80_LBB2_2066
e80_LBB2_1894:
        or byte[r10], 32
        jmp e80_LBB2_2066
e80_LBB2_1895:
        or byte[r10], 64
        jmp e80_LBB2_2066
e80_LBB2_1896:
        mov rax, qword[rbp - 56]
e80_LBB2_1897:
        or byte[rax], 64
        jmp e80_LBB2_2066
e80_LBB2_1898:
        mov rax, qword[rbp - 64]
        jmp e80_LBB2_1931
e80_LBB2_1899:
        mov rax, qword[rbp - 56]
        jmp e80_LBB2_1936
e80_LBB2_1900:
        movzx eax, word[r10]
        mov dl, byte[r13 + rax]
        mov r8, qword[rbp - 48]
        mov cl, byte[r8]
        mov esi, edx
        shr sil, 1
        shl cl, 7
        or cl, sil
        and dl, 1
        jmp e80_LBB2_2052
e80_LBB2_1901:
        mov al, byte[r14 + 25]
        rol al, 1
        mov byte[r14 + 25], al
e80_LBB2_1902:
        movzx ecx, al
        and al, 1
        lea rdx, [sz53p_table]
        or al, byte[rcx + rdx]
        mov byte[r14 + 20], al
        jmp e80_LBB2_2076
e80_LBB2_1903:
        mov rsi, qword[rbp - 80]
e80_LBB2_1904:
        mov al, byte[rsi]
        mov rdi, qword[rbp - 48]
        mov cl, byte[rdi]
        mov edx, eax
        shr dl, 1
        shl cl, 7
        or cl, dl
        mov byte[rsi], cl
        and al, 1
        movzx ecx, cl
        lea rdx, [sz53p_table]
        or al, byte[rcx + rdx]
        mov byte[rdi], al
        jmp e80_LBB2_2066
e80_LBB2_1905:
        mov rsi, qword[rbp - 64]
        jmp e80_LBB2_2038
e80_LBB2_1906:
        mov al, byte[r14 + 20]
        mov cl, byte[r14 + 27]
        jmp e80_LBB2_1909
e80_LBB2_1907:
        or byte[r14 + 25], 4
        jmp e80_LBB2_2076
e80_LBB2_1908:
        mov al, byte[r14 + 20]
        mov cl, byte[r14 + 25]
e80_LBB2_1909:
        and al, 1
        mov edx, ecx
        and dl, 40
        or dl, al
        test cl, 4
        jmp e80_LBB2_2047
e80_LBB2_1910:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 56]
e80_LBB2_1911:
        mov cl, byte[rcx]
e80_LBB2_1912:
        mov edx, ecx
        and dl, 40
        or dl, al
        test cl, 32
        jmp e80_LBB2_2035
e80_LBB2_1913:
        mov rax, qword[rbp - 64]
        jmp e80_LBB2_1949
e80_LBB2_1914:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 56]
        jmp e80_LBB2_1980
e80_LBB2_1915:
        and byte[r14 + 25], -33
        jmp e80_LBB2_2076
e80_LBB2_1916:
        mov rax, qword[rbp - 64]
        jmp e80_LBB2_1929
e80_LBB2_1917:
        mov rax, qword[rbp - 64]
        jmp e80_LBB2_1958
e80_LBB2_1918:
        and byte[r14 + 27], -3
        jmp e80_LBB2_2076
e80_LBB2_1919:
        mov rax, qword[rbp - 80]
        jmp e80_LBB2_1934
e80_LBB2_1920:
        mov rax, qword[rbp - 56]
        jmp e80_LBB2_1934
e80_LBB2_1921:
        mov rax, qword[rbp - 64]
        jmp e80_LBB2_1934
e80_LBB2_1922:
        mov rax, qword[rbp - 80]
        jmp e80_LBB2_1936
e80_LBB2_1923:
        or byte[r14 + 27], 32
        jmp e80_LBB2_2076
e80_LBB2_1924:
        movzx ecx, word[r10]
        mov eax, r12d
        cmp rcx, 16384
        jb e80_LBB2_1993
        or byte[r13 + rcx], 1
        jmp e80_LBB2_1992
e80_LBB2_1926:
        or byte[r14 + 27], 1
        jmp e80_LBB2_2076
e80_LBB2_1927:
        or byte[r10], 4
        jmp e80_LBB2_2066
e80_LBB2_1928:
        mov rax, qword[rbp - 80]
e80_LBB2_1929:
        or byte[rax], 32
        jmp e80_LBB2_2066
e80_LBB2_1930:
        mov rax, qword[rbp - 72]
e80_LBB2_1931:
        or byte[rax], 16
        jmp e80_LBB2_2066
e80_LBB2_1932:
        or byte[r14 + 25], 16
        jmp e80_LBB2_2076
e80_LBB2_1933:
        mov rax, qword[rbp - 72]
e80_LBB2_1934:
        and byte[rax], -3
        jmp e80_LBB2_2066
e80_LBB2_1935:
        mov rax, qword[rbp - 64]
e80_LBB2_1936:
        or byte[rax], 8
        jmp e80_LBB2_2066
e80_LBB2_1937:
        or byte[r10], 16
        jmp e80_LBB2_2066
e80_LBB2_1938:
        mov rax, qword[rbp - 64]
        jmp e80_LBB2_1951
e80_LBB2_1939:
        movzx eax, word[r10]
        mov al, byte[r13 + rax]
        mov rsi, qword[rbp - 48]
        mov cl, byte[rsi]
        and cl, 1
        mov edx, eax
        and dl, 40
        or dl, cl
        test al, 32
e80_LBB2_1940:
        push 16
        pop rax
        push 84
        pop rcx
        cmove eax, ecx
e80_LBB2_1941:
        or al, dl
        mov byte[rsi], al
        jmp e80_LBB2_1325
e80_LBB2_1942:
        mov rax, qword[rbp - 80]
        jmp e80_LBB2_1961
e80_LBB2_1943:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 56]
        jmp e80_LBB2_2026
e80_LBB2_1944:
        mov rax, qword[rbp - 56]
        jmp e80_LBB2_1965
e80_LBB2_1945:
        mov rax, qword[rbp - 80]
        jmp e80_LBB2_1951
e80_LBB2_1946:
        mov rdx, qword[rbp - 64]
        jmp e80_LBB2_2005
e80_LBB2_1947:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 64]
        jmp e80_LBB2_1996
e80_LBB2_1948:
        mov rax, qword[rbp - 72]
e80_LBB2_1949:
        and byte[rax], -2
        jmp e80_LBB2_2066
e80_LBB2_1950:
        mov rax, qword[rbp - 72]
e80_LBB2_1951:
        or byte[rax], 2
        jmp e80_LBB2_2066
e80_LBB2_1952:
        mov rax, qword[rbp - 64]
e80_LBB2_1953:
        or byte[rax], 4
        jmp e80_LBB2_2066
e80_LBB2_1954:
        movzx ecx, word[r10]
        mov eax, r12d
        cmp rcx, 16384
        jb e80_LBB2_1993
        and byte[r13 + rcx], -65
        jmp e80_LBB2_1992
e80_LBB2_1956:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 64]
        jmp e80_LBB2_2026
e80_LBB2_1957:
        mov rax, qword[rbp - 80]
e80_LBB2_1958:
        and byte[rax], -33
        jmp e80_LBB2_2066
e80_LBB2_1959:
        and byte[r10], -65
        jmp e80_LBB2_2066
e80_LBB2_1960:
        mov rax, qword[rbp - 56]
e80_LBB2_1961:
        and byte[rax], -5
        jmp e80_LBB2_2066
e80_LBB2_1962:
        or byte[r14 + 27], 2
        jmp e80_LBB2_2076
e80_LBB2_1963:
        mov rax, qword[rbp - 80]
        jmp e80_LBB2_1976
e80_LBB2_1964:
        mov rax, qword[rbp - 64]
e80_LBB2_1965:
        and byte[rax], -65
        jmp e80_LBB2_2066
e80_LBB2_1966:
        and byte[r14 + 25], -9
        jmp e80_LBB2_2076
e80_LBB2_1967:
        mov rsi, qword[rbp - 64]
        jmp e80_LBB2_2000
e80_LBB2_1968:
        mov rax, qword[rbp - 72]
e80_LBB2_1969:
        and byte[rax], 127
        jmp e80_LBB2_2066
e80_LBB2_1970:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov cl, byte[r10]
        jmp e80_LBB2_2034
e80_LBB2_1971:
        mov rax, qword[rbp - 80]
e80_LBB2_1972:
        and byte[rax], -17
        jmp e80_LBB2_2066
e80_LBB2_1973:
        movzx eax, word[r10]
        mov cl, byte[r13 + rax]
        mov edx, ecx
        shr dl, 7
        mov rdi, qword[rbp - 48]
        mov byte[rdi], dl
        add cl, cl
        movzx ecx, cl
        lea rsi, [sz53p_table]
        or dl, byte[rcx + rsi + 1]
        mov byte[rdi], dl
        mov edx, r12d
        cmp rax, 16384
        jb e80_LBB2_2056
        inc rcx
        jmp e80_LBB2_2019
e80_LBB2_1975:
        mov rax, qword[rbp - 72]
e80_LBB2_1976:
        and byte[rax], -9
        jmp e80_LBB2_2066
e80_LBB2_1977:
        mov al, byte[r10]
        mov ecx, eax
        shr cl, 7
        mov rsi, qword[rbp - 48]
        mov byte[rsi], cl
        add al, al
        movzx eax, al
        lea rdx, [rax + 1]
        mov byte[r10], dl
e80_LBB2_1978:
        lea rdx, [sz53p_table]
        or cl, byte[rax + rdx + 1]
        jmp e80_LBB2_2065
e80_LBB2_1979:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 64]
e80_LBB2_1980:
        mov cl, byte[rcx]
e80_LBB2_1981:
        mov edx, ecx
        and dl, 40
        or dl, al
        test cl, cl
        mov eax, 144
        push 84
        pop rcx
        cmovns eax, ecx
        jmp e80_LBB2_2036
e80_LBB2_1982:
        and byte[r10], -17
        jmp e80_LBB2_2066
e80_LBB2_1983:
        movzx ecx, word[r10]
        mov eax, r12d
        cmp rcx, 16384
        jb e80_LBB2_1993
        and byte[r13 + rcx], -17
        jmp e80_LBB2_1992
e80_LBB2_1985:
        mov al, byte[r14 + 20]
        mov cl, byte[r14 + 25]
e80_LBB2_1986:
        and al, 1
        mov edx, ecx
        and dl, 40
        or dl, al
        test cl, 64
        jmp e80_LBB2_2047
e80_LBB2_1987:
        movzx eax, byte[r14 + 27]
        mov ecx, eax
        and cl, 1
        mov byte[r14 + 20], cl
        shr eax, 1
        mov byte[r14 + 27], al
        jmp e80_LBB2_2074
e80_LBB2_1988:
        mov rdx, qword[rbp - 72]
        jmp e80_LBB2_2005
e80_LBB2_1989:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov cl, byte[r10]
        jmp e80_LBB2_1912
e80_LBB2_1990:
        movzx ecx, word[r10]
        mov eax, r12d
        cmp rcx, 16384
        jb e80_LBB2_1993
        and byte[r13 + rcx], -9
e80_LBB2_1992:
        mov eax, dword[r15]
e80_LBB2_1993:
        add eax, -15
        jmp e80_LBB2_1160
e80_LBB2_1994:
        mov rdx, qword[rbp - 80]
        jmp e80_LBB2_2005
e80_LBB2_1995:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 72]
e80_LBB2_1996:
        mov cl, byte[rcx]
e80_LBB2_1997:
        mov edx, ecx
        and dl, 40
        or dl, al
        test cl, 4
        jmp e80_LBB2_2035
e80_LBB2_1998:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov cl, byte[r10]
        jmp e80_LBB2_2031
e80_LBB2_1999:
        mov rsi, qword[rbp - 56]
e80_LBB2_2000:
        mov al, byte[rsi]
        mov ecx, eax
        shr cl, 7
        mov rdi, qword[rbp - 48]
        mov byte[rdi], cl
        add al, al
        movzx eax, al
        lea rdx, [rax + 1]
        mov byte[rsi], dl
        lea rdx, [sz53p_table]
        or cl, byte[rax + rdx + 1]
        jmp e80_LBB2_2039
e80_LBB2_2001:
        mov al, byte[r14 + 20]
        mov cl, byte[r14 + 25]
e80_LBB2_2002:
        and al, 1
        mov edx, ecx
        and dl, 40
        or dl, al
        test cl, cl
        mov eax, 144
        push 84
        pop rcx
        cmovns eax, ecx
        jmp e80_LBB2_2048
e80_LBB2_2003:
        and byte[r14 + 27], -9
        jmp e80_LBB2_2076
e80_LBB2_2004:
        mov rdx, qword[rbp - 56]
e80_LBB2_2005:
        movzx eax, byte[rdx]
        mov ecx, eax
        and cl, 1
        mov rsi, qword[rbp - 48]
        mov byte[rsi], cl
        shr eax, 1
        mov byte[rdx], al
        jmp e80_LBB2_2064
e80_LBB2_2006:
        mov rsi, qword[rbp - 64]
e80_LBB2_2007:
        mov al, byte[rsi]
        lea ecx, [rax + rax]
        mov rdi, qword[rbp - 48]
        movzx edx, byte[rdi]
        and edx, 1
        movzx ecx, cl
        or rcx, rdx
        mov byte[rsi], cl
        shr al, 7
        lea rdx, [sz53p_table]
        or al, byte[rdx + rcx]
        mov byte[rdi], al
        jmp e80_LBB2_2066
e80_LBB2_2008:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 64]
e80_LBB2_2009:
        mov cl, byte[rcx]
e80_LBB2_2010:
        mov edx, ecx
        and dl, 40
        or dl, al
        test cl, 2
        jmp e80_LBB2_2035
e80_LBB2_2011:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov cl, byte[r10]
        jmp e80_LBB2_2010
e80_LBB2_2012:
        mov al, byte[r10]
        mov ecx, eax
        and cl, 1
        mov rsi, qword[rbp - 48]
        mov byte[rsi], cl
        ror al, 1
        jmp e80_LBB2_2058
e80_LBB2_2013:
        mov rdx, qword[rbp - 80]
        jmp e80_LBB2_2061
e80_LBB2_2014:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 72]
e80_LBB2_2015:
        mov cl, byte[rcx]
e80_LBB2_2016:
        mov edx, ecx
        and dl, 40
        or dl, al
        test cl, 1
        jmp e80_LBB2_2035
e80_LBB2_2017:
        movzx eax, word[r10]
        movzx ecx, byte[r13 + rax]
        mov edx, ecx
        and dl, 1
        mov rdi, qword[rbp - 48]
        mov byte[rdi], dl
        shr ecx, 1
        lea rsi, [sz53p_table]
        or dl, byte[rcx + rsi]
        mov byte[rdi], dl
e80_LBB2_2018:
        mov edx, r12d
        cmp rax, 16384
        jb e80_LBB2_2056
e80_LBB2_2019:
        mov byte[r13 + rax], cl
        jmp e80_LBB2_2055
e80_LBB2_2020:
        mov al, byte[r10]
        lea ecx, [rax + rax]
        mov rsi, qword[rbp - 48]
        movzx edx, byte[rsi]
        and edx, 1
        movzx ecx, cl
        or rcx, rdx
        mov byte[r10], cl
        jmp e80_LBB2_2070
e80_LBB2_2021:
        mov al, byte[r14 + 20]
        mov cl, byte[r14 + 27]
e80_LBB2_2022:
        and al, 1
        mov edx, ecx
        and dl, 40
        or dl, al
        test cl, 1
        jmp e80_LBB2_2047
e80_LBB2_2023:
        mov al, byte[r14 + 25]
        mov ecx, eax
        and cl, 1
        mov byte[r14 + 20], cl
        mov edx, eax
        and dl, -128
        shr al, 1
        or al, dl
        jmp e80_LBB2_2024
e80_LBB2_2025:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 72]
e80_LBB2_2026:
        mov cl, byte[rcx]
e80_LBB2_2027:
        mov edx, ecx
        and dl, 40
        or dl, al
        test cl, 64
        jmp e80_LBB2_2035
e80_LBB2_2028:
        mov al, byte[r14 + 27]
        mov ecx, eax
        shr cl, 7
        mov byte[r14 + 20], cl
        add al, al
        jmp e80_LBB2_2072
e80_LBB2_2029:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 72]
e80_LBB2_2030:
        mov cl, byte[rcx]
e80_LBB2_2031:
        mov edx, ecx
        and dl, 40
        or dl, al
        test cl, 8
        jmp e80_LBB2_2035
e80_LBB2_2032:
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi]
        and al, 1
        mov rcx, qword[rbp - 64]
e80_LBB2_2033:
        mov cl, byte[rcx]
e80_LBB2_2034:
        mov edx, ecx
        and dl, 40
        or dl, al
        test cl, 16
e80_LBB2_2035:
        push 16
        pop rax
        push 84
        pop rcx
        cmove eax, ecx
e80_LBB2_2036:
        or al, dl
        mov byte[rsi], al
        jmp e80_LBB2_2066
e80_LBB2_2037:
        mov rsi, qword[rbp - 56]
e80_LBB2_2038:
        mov al, byte[rsi]
        mov ecx, eax
        and cl, 1
        mov rdi, qword[rbp - 48]
        mov byte[rdi], cl
        mov edx, eax
        and dl, -128
        shr al, 1
        or al, dl
        mov byte[rsi], al
        movzx eax, al
        lea rdx, [sz53p_table]
        or cl, byte[rax + rdx]
e80_LBB2_2039:
        mov byte[rdi], cl
        jmp e80_LBB2_2066
e80_LBB2_2040:
        mov al, byte[r14 + 25]
        mov ecx, eax
        and cl, 1
        mov byte[r14 + 20], cl
        ror al, 1
e80_LBB2_2024:
        mov byte[r14 + 25], al
        jmp e80_LBB2_2073
e80_LBB2_2041:
        mov al, byte[r14 + 20]
        mov cl, byte[r14 + 27]
        jmp e80_LBB2_2046
e80_LBB2_2042:
        mov rcx, qword[rbp - 56]
e80_LBB2_2043:
        mov al, byte[rcx]
        rol al, 1
        mov byte[rcx], al
e80_LBB2_2044:
        movzx ecx, al
        and al, 1
        lea rdx, [sz53p_table]
        or al, byte[rcx + rdx]
        mov rcx, qword[rbp - 48]
        mov byte[rcx], al
        jmp e80_LBB2_2066
e80_LBB2_2045:
        mov al, byte[r14 + 20]
        mov cl, byte[r14 + 25]
e80_LBB2_2046:
        and al, 1
        mov edx, ecx
        and dl, 40
        or dl, al
        test cl, 8
e80_LBB2_2047:
        push 16
        pop rax
        push 84
        pop rcx
        cmove eax, ecx
e80_LBB2_2048:
        or al, dl
        mov byte[r14 + 20], al
        jmp e80_LBB2_2076
e80_LBB2_2049:
        mov al, byte[r10]
        mov rsi, qword[rbp - 48]
        mov cl, byte[rsi]
        mov edx, eax
        shr dl, 1
        shl cl, 7
        or cl, dl
        mov byte[r10], cl
e80_LBB2_2050:
        and al, 1
        movzx ecx, cl
        lea rdx, [sz53p_table]
        or al, byte[rcx + rdx]
        mov byte[rsi], al
        jmp e80_LBB2_2066
e80_LBB2_2051:
        movzx eax, word[r10]
        mov cl, byte[r13 + rax]
        mov edx, ecx
        and dl, 1
        ror cl, 1
        mov r8, qword[rbp - 48]
        mov byte[r8], dl
        jmp e80_LBB2_2052
e80_LBB2_2057:
        mov al, byte[r10]
        mov ecx, eax
        shr cl, 7
        mov rsi, qword[rbp - 48]
        mov byte[rsi], cl
        add al, al
e80_LBB2_2058:
        mov byte[r10], al
        jmp e80_LBB2_2063
e80_LBB2_2059:
        movzx eax, word[r10]
        mov cl, byte[r13 + rax]
        mov edx, ecx
        shr dl, 7
        mov r8, qword[rbp - 48]
        mov byte[r8], dl
        add cl, cl
e80_LBB2_2052:
        movzx esi, cl
        lea rdi, [sz53p_table]
        or dl, byte[rsi + rdi]
        mov byte[r8], dl
e80_LBB2_2053:
        mov edx, r12d
        cmp rax, 16384
        jb e80_LBB2_2056
        mov byte[r13 + rax], cl
e80_LBB2_2055:
        mov edx, dword[r15]
e80_LBB2_2056:
        add edx, -15
        jmp e80_LBB2_432
e80_LBB2_2060:
        mov rdx, qword[rbp - 72]
e80_LBB2_2061:
        mov al, byte[rdx]
        mov ecx, eax
        and cl, 1
        mov rsi, qword[rbp - 48]
        mov byte[rsi], cl
        ror al, 1
e80_LBB2_2062:
        mov byte[rdx], al
e80_LBB2_2063:
        movzx eax, al
e80_LBB2_2064:
        lea rdx, [sz53p_table]
        or cl, byte[rax + rdx]
e80_LBB2_2065:
        mov byte[rsi], cl
e80_LBB2_2066:
        lea eax, [r12 - 8]
        jmp e80_LBB2_1160
e80_LBB2_2067:
        mov al, byte[r14 + 20]
        mov cl, byte[r14 + 25]
        mov edx, ecx
        shr dl, 1
        shl al, 7
        or al, dl
        mov byte[r14 + 25], al
e80_LBB2_2068:
        and cl, 1
        jmp e80_LBB2_2073
e80_LBB2_2069:
        mov rdi, qword[rbp - 72]
        mov al, byte[rdi]
        lea ecx, [rax + rax]
        mov rsi, qword[rbp - 48]
        movzx edx, byte[rsi]
        and edx, 1
        movzx ecx, cl
        or rcx, rdx
        mov byte[rdi], cl
e80_LBB2_2070:
        shr al, 7
        lea rdx, [sz53p_table]
        or al, byte[rdx + rcx]
        mov byte[rsi], al
        jmp e80_LBB2_2066
e80_LBB2_2071:
        mov al, byte[r14 + 27]
        mov ecx, eax
        and cl, 1
        mov byte[r14 + 20], cl
        ror al, 1
e80_LBB2_2072:
        mov byte[r14 + 27], al
e80_LBB2_2073:
        movzx eax, al
e80_LBB2_2074:
        lea rdx, [sz53p_table]
        or cl, byte[rax + rdx]
e80_LBB2_2075:
        mov byte[r14 + 20], cl
e80_LBB2_2076:
        lea eax, [r12 - 8]
        jmp e80_LBB2_1191
e80_LBB2_1547:
        mov rdi, qword[rbp - 48]
        mov cl, byte[rdi]
        and cl, 1
        mov edx, eax
        and dl, 40
        test al, 16
        jmp e80_LBB2_1542
e80_LBB2_1545:
        mov rdi, qword[rbp - 48]
        mov cl, byte[rdi]
        and cl, 1
        mov edx, eax
        and dl, 40
        test al, 4
        jmp e80_LBB2_1542
e80_LBB2_1544:
        mov rdi, qword[rbp - 48]
        mov cl, byte[rdi]
        and cl, 1
        mov edx, eax
        and dl, 40
        test al, 2
        jmp e80_LBB2_1542
e80_LBB2_1548:
        mov rdi, qword[rbp - 48]
        mov cl, byte[rdi]
        and cl, 1
        mov edx, eax
        and dl, 40
        test al, 32
        jmp e80_LBB2_1542
e80_LBB2_1541:
        mov rdi, qword[rbp - 48]
        mov cl, byte[rdi]
        and cl, 1
        mov edx, eax
        and dl, 40
        test al, 1
        jmp e80_LBB2_1542
e80_LBB2_1550:
        mov rdi, qword[rbp - 48]
        mov cl, byte[rdi]
        and cl, 1
        mov edx, eax
        and dl, 40
        test al, al
        mov eax, 144
        push 84
        pop rsi
        cmovns eax, esi
        jmp e80_LBB2_1543
e80_LBB2_1549:
        mov rdi, qword[rbp - 48]
        mov cl, byte[rdi]
        and cl, 1
        mov edx, eax
        and dl, 40
        test al, 64
        jmp e80_LBB2_1542
e80_LBB2_1546:
        mov rdi, qword[rbp - 48]
        mov cl, byte[rdi]
        and cl, 1
        mov edx, eax
        and dl, 40
        test al, 8
e80_LBB2_1542:
        push 16
        pop rax
        push 84
        pop rsi
        cmove eax, esi
e80_LBB2_1543:
        or al, dl
        or al, cl
        mov byte[rdi], al
        lea eax, [r12 - 20]
        jmp e80_LBB2_1636
e80_LBB2_1563:
        mov edx, eax
        shr dl, 7
        mov r8, qword[rbp - 48]
        mov byte[r8], dl
        add al, al
        jmp e80_LBB2_1554
e80_LBB2_1565:
        mov edx, eax
        shr dl, 7
        mov byte[r9], dl
        add al, al
        movzx eax, al
        lea r8, [sz53p_table]
        or dl, byte[rax + r8 + 1]
        mov byte[r9], dl
        mov edx, r12d
        cmp cx, 16384
        jb e80_LBB2_1539
        inc rax
        jmp e80_LBB2_1538
e80_LBB2_1553:
        mov edx, eax
        and dl, 1
        ror al, 1
        mov r8, qword[rbp - 48]
        mov byte[r8], dl
e80_LBB2_1554:
        movzx esi, al
        lea rdi, [sz53p_table]
        or dl, byte[rsi + rdi]
        mov byte[r8], dl
        jmp e80_LBB2_1537
e80_LBB2_1570:
        mov edx, r12d
        cmp cx, 16384
        jb e80_LBB2_1539
        and al, -3
        jmp e80_LBB2_1538
e80_LBB2_1586:
        mov edx, r12d
        cmp cx, 16384
        jb e80_LBB2_1539
        or al, 2
        jmp e80_LBB2_1538
e80_LBB2_1590:
        mov edx, r12d
        cmp cx, 16384
        jb e80_LBB2_1539
        or al, 8
        jmp e80_LBB2_1538
e80_LBB2_1592:
        mov edx, r12d
        cmp cx, 16384
        jb e80_LBB2_1539
        or al, 16
        jmp e80_LBB2_1538
e80_LBB2_1596:
        mov edx, r12d
        cmp cx, 16384
        jb e80_LBB2_1539
        or al, 64
        jmp e80_LBB2_1538
e80_LBB2_1555:
        lea edx, [rax + rax]
        mov rdi, qword[rbp - 48]
        movzx esi, byte[rdi]
        and esi, 1
        movzx edx, dl
        or rdx, rsi
        shr al, 7
        lea rsi, [sz53p_table]
        or al, byte[rsi + rdx]
        mov byte[rdi], al
        mov eax, r12d
        cmp cx, 16384
        jb e80_LBB2_1558
        mov byte[r13 + rcx], dl
        jmp e80_LBB2_1557
e80_LBB2_1594:
        mov edx, r12d
        cmp cx, 16384
        jb e80_LBB2_1539
        or al, 32
        jmp e80_LBB2_1538
e80_LBB2_1588:
        mov edx, r12d
        cmp cx, 16384
        jb e80_LBB2_1539
        or al, 4
        jmp e80_LBB2_1538
e80_LBB2_1551:
        mov edx, r12d
        cmp cx, 16384
        jb e80_LBB2_1539
        or al, -128
        jmp e80_LBB2_1538
e80_LBB2_1574:
        mov edx, r12d
        cmp cx, 16384
        jb e80_LBB2_1539
        and al, -9
        jmp e80_LBB2_1538
e80_LBB2_1584:
        mov edx, r12d
        cmp cx, 16384
        jb e80_LBB2_1539
        or al, 1
        jmp e80_LBB2_1538
e80_LBB2_1582:
        mov edx, r12d
        cmp cx, 16384
        jb e80_LBB2_1539
        and al, 127
        jmp e80_LBB2_1538
e80_LBB2_1578:
        mov edx, r12d
        cmp cx, 16384
        jb e80_LBB2_1539
        and al, -33
        jmp e80_LBB2_1538
e80_LBB2_1561:
        mov r8, qword[rbp - 48]
        mov dl, byte[r8]
        mov esi, eax
        shr sil, 1
        shl dl, 7
        or dl, sil
        and al, 1
        movzx esi, dl
        lea rdi, [sz53p_table]
        or al, byte[rsi + rdi]
        mov byte[r8], al
        mov eax, r12d
        cmp cx, 16384
        jb e80_LBB2_1558
        mov byte[r13 + rcx], dl
e80_LBB2_1557:
        mov eax, dword[r15]
e80_LBB2_1558:
        add eax, -23
        jmp e80_LBB2_1559
e80_LBB2_1567:
        mov edx, eax
        and dl, 1
        mov byte[r9], dl
        shr eax, 1
        lea r8, [sz53p_table]
        or dl, byte[rax + r8]
        jmp e80_LBB2_1536
e80_LBB2_1580:
        mov edx, r12d
        cmp cx, 16384
        jb e80_LBB2_1539
        and al, -65
        jmp e80_LBB2_1538
e80_LBB2_1572:
        mov edx, r12d
        cmp cx, 16384
        jb e80_LBB2_1539
        and al, -5
        jmp e80_LBB2_1538
e80_LBB2_1568:
        mov edx, r12d
        cmp cx, 16384
        jb e80_LBB2_1539
        and al, -2
        jmp e80_LBB2_1538
e80_LBB2_1576:
        mov edx, r12d
        cmp cx, 16384
        jb e80_LBB2_1539
        and al, -17
        jmp e80_LBB2_1538
e80_LBB2_1564:
        mov edx, eax
        and dl, 1
        mov r9, qword[rbp - 48]
        mov byte[r9], dl
        mov esi, eax
        and sil, -128
        shr al, 1
        or al, sil
e80_LBB2_1535:
        movzx esi, al
        lea r8, [sz53p_table]
        or dl, byte[rsi + r8]
e80_LBB2_1536:
        mov byte[r9], dl
e80_LBB2_1537:
        mov edx, r12d
        cmp cx, 16384
        jb e80_LBB2_1539
e80_LBB2_1538:
        mov byte[r13 + rcx], al
        mov edx, dword[r15]
e80_LBB2_1539:
        add edx, -23
        mov dword[r15], edx
e80_LBB2_1560:
        pcmpeqd xmm1, xmm1
        jmp e80_LBB2_1694
e80_LBB2_1598:
        lea eax, [r12 - 15]
e80_LBB2_1559:
        mov dword[r15], eax
        jmp e80_LBB2_1560
e80_LBB2_2077:
        add r12d, dword[r14 + 56]
        mov dword[r14 + 60], r12d
        cmp byte[r14 + 46], 0
        je e80_LBB2_2079
        cmp byte[r14 + 50], 0
        je e80_LBB2_2080
e80_LBB2_2079:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
e80_LBB2_2080:
        mov rdi, r14
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp Z80Interrupt
Z80OutPort:
        push rbp
        mov rbp, rsp
        test sil, 1
        jne e80_LBB3_2
        and dl, 7
        mov byte[rdi + 70], dl
e80_LBB3_2:
        pop rbp
        ret
Z80InPort:
        push rbp
        mov rbp, rsp
        mov al, -1
        test dil, 1
        jne e80_LBB4_6
        shr edi, 8
        mov al, -65
        xor ecx, ecx
        lea rdx, [keyboard_rows]
e80_LBB4_2:
        cmp rcx, 8
        je e80_LBB4_6
        bt edi, ecx
        jb e80_LBB4_5
        and al, byte[rcx + rdx]
e80_LBB4_5:
        inc rcx
        jmp e80_LBB4_2
e80_LBB4_6:
        pop rbp
        ret
Z80Interrupt:
        push rbp
        mov rbp, rsp
        mov byte[rdi + 49], 0
        movzx eax, word[rdi + 34]
        dec eax
        mov word[rdi + 34], ax
        cmp ax, 16384
        jb e80_LBB5_2
        mov cl, byte[rdi + 33]
        mov rdx, qword[rdi + 8]
        movzx eax, ax
        mov byte[rdx + rax], cl
        movzx eax, word[rdi + 34]
e80_LBB5_2:
        dec eax
        mov word[rdi + 34], ax
        cmp ax, 16384
        jb e80_LBB5_4
        mov cl, byte[rdi + 32]
        mov rdx, qword[rdi + 8]
        movzx eax, ax
        mov byte[rdx + rax], cl
e80_LBB5_4:
        and word[rdi + 46], 0
        movzx eax, word[rdi + 36]
        mov ecx, eax
        and ecx, 128
        inc eax
        and eax, 127
        or eax, ecx
        mov word[rdi + 36], ax
        movzx eax, byte[rdi + 51]
        cmp eax, 2
        je e80_LBB5_9
        cmp eax, 1
        je e80_LBB5_8
        test eax, eax
        jne e80_LBB5_12
        mov word[rdi + 32], 56
        push -12
        jmp e80_LBB5_10
e80_LBB5_8:
        mov word[rdi + 32], 56
        push -13
        jmp e80_LBB5_10
e80_LBB5_9:
        movzx eax, byte[rdi + 48]
        shl eax, 8
        mov rcx, qword[rdi + 8]
        mov dl, byte[rcx + rax + 255]
        mov byte[rdi + 32], dl
        add eax, 256
        movzx eax, ax
        mov al, byte[rcx + rax]
        mov byte[rdi + 33], al
        push -19
e80_LBB5_10:
        pop rax
        add dword[rdi + 60], eax
e80_LBB5_12:
        pop rbp
        ret
Z80MemRead:
        push rbp
        mov rbp, rsp
        mov rax, qword[rsi + 8]
        mov ecx, edi
        mov al, byte[rax + rcx]
        pop rbp
        ret
Z80MemWrite:
        cmp di, 16384
        jb e80_LBB7_2
        push rbp
        mov rbp, rsp
        mov rax, qword[rdx + 8]
        movzx ecx, di
        mov byte[rax + rcx], sil
        pop rbp
e80_LBB7_2:
        ret
Z80FlagTables:
        push rbp
        mov rbp, rsp
        push rbx
        xor eax, eax
        lea rcx, [sz53_table]
        push 8
        pop rdx
        lea rsi, [parity_table]
        lea rdi, [sz53p_table]
e80_LBB8_1:
        cmp rax, 256
        je e80_LBB8_6
        mov r8d, eax
        and r8b, -88
        mov byte[rax + rcx], r8b
        xor r9d, r9d
        mov r10d, edx
        mov r11d, eax
e80_LBB8_3:
        sub r10d, 1
        jb e80_LBB8_5
        mov ebx, r11d
        and bl, 1
        xor r9b, bl
        shr r11d, 1
        jmp e80_LBB8_3
e80_LBB8_5:
        test r9b, r9b
        sete r9b
        shl r9b, 2
        mov byte[rax + rsi], r9b
        or r9b, r8b
        mov byte[rax + rdi], r9b
        inc rax
        jmp e80_LBB8_1
e80_LBB8_6:
        or byte[sz53_table], 64
        or byte[sz53p_table], 64
        pop rbx
        pop rbp
        ret
e80_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov rbx, rdi
        call reset_machine
        call Z80FlagTables
        lea r15, [help]
        mov qword[status], r15
        test rbx, rbx
        je e80_LBB9_3
        cmp byte[rbx], 0
        je e80_LBB9_3
        mov rdi, rbx
        call snapshot_load
        test eax, eax
        lea rax, [e80_L_str_1]
        lea rcx, [e80_L_str]
        cmove rcx, rax
        mov qword[status], rcx
e80_LBB9_3:
        call clock_ticks
        mov qword[rbp - 48], rax
        lea rbx, [palette]
        lea r14, [last_screen]
e80_LBB9_4:
        call e80_picker
        test rax, rax
        je e80_LBB9_46
        mov rdi, rax
        call snapshot_load
        test eax, eax
        lea rax, [e80_L_str]
        lea rcx, [e80_L_str_1]
        cmove rax, rcx
        mov qword[status], rax
        jmp e80_LBB9_46
e80_LBB9_6:
        mov ecx, eax
        shr ecx, 8
        and ecx, 383
        test ax, ax
        js e80_LBB9_8
        lea r8, [pressed]
        cmp byte[rcx + r8], 0
        sete sil
        jmp e80_LBB9_9
e80_LBB9_8:
        xor esi, esi
        lea r8, [pressed]
e80_LBB9_9:
        mov edx, eax
        and edx, 32768
        mov edi, edx
        shr edi, 15
        test edx, edx
        sete byte[rcx + r8]
        mov edx, dword[prompt]
        test edx, edx
        sete r8b
        or r8b, dil
        jne e80_LBB9_12
        cmp ecx, 1
        jne e80_LBB9_19
        and dword[prompt], 0
        mov qword[status], r15
        jmp e80_LBB9_46
e80_LBB9_12:
        test sil, sil
        je e80_LBB9_28
        cmp ecx, 59
        je e80_LBB9_32
        lea rax, [e80_L_str_10]
        cmp ecx, 60
        je e80_LBB9_34
        cmp ecx, 61
        je e80_LBB9_30
        cmp ecx, 62
        je e80_LBB9_33
        cmp ecx, 88
        je e80_LBB9_31
        cmp ecx, 1
        jne e80_LBB9_29
        jmp e80_LBB9_78
e80_LBB9_19:
        and eax, 32512
        cmp eax, 7168
        jne e80_LBB9_46
        cmp edx, 88
        je e80_LBB9_38
        cmp edx, 61
        je e80_LBB9_35
        cmp edx, 62
        je e80_LBB9_37
        cmp edx, 60
        jne e80_LBB9_45
        movzx eax, word[cpu+34]
        lea ecx, [rax - 1]
        cmp cx, 16385
        jb e80_LBB9_43
        add eax, -2
        mov cl, byte[cpu+48]
        mov byte[snapshot], cl
        lea rcx, [cpu+44]
        mov qword[rbp - 128], rcx
        lea rcx, [cpu+42]
        mov qword[rbp - 120], rcx
        lea rcx, [cpu+40]
        mov qword[rbp - 112], rcx
        lea rcx, [cpu+38]
        mov qword[rbp - 104], rcx
        lea rcx, [cpu+26]
        mov qword[rbp - 96], rcx
        lea rcx, [cpu+24]
        mov qword[rbp - 88], rcx
        lea rcx, [cpu+22]
        mov qword[rbp - 80], rcx
        lea rcx, [cpu+30]
        mov qword[rbp - 72], rcx
        lea rcx, [cpu+28]
        mov qword[rbp - 64], rcx
        xor edi, edi
        lea rsi, [memory]
        lea rcx, [snapshot]
e80_LBB9_26:
        cmp rdi, 9
        je e80_LBB9_39
        mov rdx, qword[rbp + 8*rdi - 128]
        movzx edx, word[rdx]
        mov word[rcx + 2*rdi + 1], dx
        inc rdi
        jmp e80_LBB9_26
e80_LBB9_28:
        test edx, edx
        jne e80_LBB9_46
e80_LBB9_29:
        call refresh_keys
        jmp e80_LBB9_46
e80_LBB9_30:
        lea rax, [e80_L_str_11]
        jmp e80_LBB9_34
e80_LBB9_31:
        lea rax, [e80_L_str_13]
        jmp e80_LBB9_34
e80_LBB9_32:
        call open_file_dialog
        test eax, eax
        lea rax, [e80_L_str_9]
        lea rcx, [e80_L_str_8]
        cmove rax, rcx
        mov qword[status], rax
        call reset_keys
        jmp e80_LBB9_46
e80_LBB9_33:
        lea rax, [e80_L_str_12]
e80_LBB9_34:
        mov qword[status], rax
        mov dword[prompt], ecx
        call reset_keys
        jmp e80_LBB9_46
e80_LBB9_35:
        lea rdi, [backup]
        call snapshot_load
        test eax, eax
        lea rcx, [e80_L_str_4]
        lea rax, [e80_L_str_5]
        jmp e80_LBB9_36
e80_LBB9_37:
        mov r8d, 6912
        push 11
        pop rdi
        xor esi, esi
        lea rdx, [screen_file]
        lea rcx, [memory+16384]
        call native_call
        test rax, rax
        lea rcx, [e80_L_str_7]
        lea rax, [e80_L_str_6]
e80_LBB9_36:
        cmove rcx, rax
        jmp e80_LBB9_44
e80_LBB9_38:
        call reset_machine
        mov rcx, r15
        jmp e80_LBB9_44
e80_LBB9_39:
        mov dl, byte[cpu+47]
        shl dl, 2
        mov byte[snapshot+19], dl
        mov dl, byte[cpu+36]
        mov byte[snapshot+20], dl
        movzx edx, word[cpu+20]
        mov byte[snapshot+21], dl
        mov byte[snapshot+22], dh
        mov byte[snapshot+23], al
        mov byte[snapshot+24], ah
        mov dl, byte[cpu+51]
        mov byte[snapshot+25], dl
        mov dl, byte[cpu+70]
        mov byte[snapshot+26], dl
        xor edi, edi
e80_LBB9_40:
        cmp rdi, 49152
        je e80_LBB9_42
        mov dl, byte[rdi + rsi + 16384]
        mov byte[rdi + rcx + 27], dl
        inc rdi
        jmp e80_LBB9_40
e80_LBB9_42:
        movzx eax, ax
        movzx edx, word[cpu+32]
        mov word[rax + rcx - 16357], dx
        mov r8d, 49179
        push 11
        pop rdi
        xor esi, esi
        lea rdx, [backup]
        call native_call
        lea rcx, [e80_L_str_2]
        test rax, rax
        je e80_LBB9_44
e80_LBB9_43:
        lea rcx, [e80_L_str_3]
e80_LBB9_44:
        mov qword[status], rcx
e80_LBB9_45:
        and dword[prompt], 0
        call reset_keys
e80_LBB9_46:
        call key_event
        test eax, eax
        jne e80_LBB9_6
        call clock_ticks
        mov r15d, dword[frame_phase]
        xor r13d, r13d
        mov ecx, dword[prompt]
        mov r12, qword[rbp - 48]
        mov qword[rbp - 56], rax
e80_LBB9_48:
        lea r9, [memory]
e80_LBB9_49:
        cmp rax, r12
        jb e80_LBB9_53
        cmp r13d, 3
        ja e80_LBB9_53
        add r12, 2
        inc r13d
        test ecx, ecx
        jne e80_LBB9_49
        lea rdi, [cpu]
        mov dword[rbp - 48], ecx
        call Z80Frame
        mov ecx, dword[rbp - 48]
        mov rax, qword[rbp - 56]
        inc r15d
        mov dword[frame_phase], r15d
        jmp e80_LBB9_48
e80_LBB9_53:
        shr r15d, 4
        and r15d, 1
        movzx eax, byte[cpu+70]
        and eax, 7
        mov ecx, dword[rendered_phase]
        xor ecx, r15d
        mov edx, dword[last_border]
        xor edx, eax
        or edx, ecx
        setne dl
        mov rcx, qword[status]
        cmp qword[rendered_status], rcx
        setne sil
        or sil, dl
        movzx edx, sil
        xor esi, esi
e80_LBB9_54:
        cmp rsi, 6912
        je e80_LBB9_56
        mov dil, byte[rsi + r9 + 16384]
        xor r8d, r8d
        cmp dil, byte[rsi + r14]
        setne r8b
        or edx, r8d
        mov byte[rsi + r14], dil
        inc rsi
        jmp e80_LBB9_54
e80_LBB9_56:
        mov rdi, qword[rbp - 56]
        lea rsi, [rdi + 2]
        cmp rdi, r12
        cmovb rsi, r12
        mov qword[rbp - 48], rsi
        test edx, edx
        je e80_LBB9_76
        mov dword[rendered_phase], r15d
        mov dword[last_border], eax
        mov qword[rendered_status], rcx
        xor edx, edx
e80_LBB9_58:
        cmp rdx, 917632
        je e80_LBB9_60
        lea rsi, [frame]
        mov dword[rdx + rsi], 11579568
        add rdx, 4
        jmp e80_LBB9_58
e80_LBB9_60:
        mov eax, dword[rbx + 4*rax]
        lea rdx, [frame+12888]
        push 6
        pop rsi
e80_LBB9_61:
        cmp rsi, 402
        je e80_LBB9_66
        xor edi, edi
e80_LBB9_63:
        cmp rdi, 524
        je e80_LBB9_65
        mov dword[rdx + 4*rdi], eax
        inc rdi
        jmp e80_LBB9_63
e80_LBB9_65:
        inc rsi
        add rdx, 2144
        jmp e80_LBB9_61
e80_LBB9_66:
        xor eax, eax
e80_LBB9_67:
        cmp rax, 192
        je e80_LBB9_75
        mov edx, eax
        shl edx, 5
        mov r8d, 6144
        and edx, r8d
        mov edi, eax
        and edi, 7
        shl edi, 8
        or edi, edx
        lea edx, [4*rax]
        mov esi, edx
        and esi, 224
        or esi, edi
        and edx, 992
        imul rdi, rax, 4288
        lea r9, [frame]
        add rdi, r9
        add rdi, 25776
        or edx, r8d
        xor r8d, r8d
e80_LBB9_69:
        cmp r8, 32
        je e80_LBB9_74
        mov r9, r8
        or r9, rsi
        movzx r9d, byte[r14 + r9]
        mov r10, r8
        or r10, rdx
        movzx r10d, byte[r14 + r10]
        mov r11d, r10d
        shr r11d, 3
        and r11d, 8
        mov r12d, r10d
        shr r12d, 7
        and r12d, r15d
        mov r13d, r10d
        shr r13d, 1
        and r13d, 60
        mov r13d, dword[r13 + rbx]
        mov dword[rbp + 4*r12 - 128], r13d
        and r10d, 7
        or r10d, r11d
        mov r10d, dword[rbx + 4*r10]
        xor r12d, 1
        mov dword[rbp + 4*r12 - 128], r10d
        push 7
        pop r10
e80_LBB9_71:
        cmp r10d, -1
        je e80_LBB9_73
        xor r11d, r11d
        bt r9d, r10d
        setb r11b
        mov r11d, dword[rbp + 4*r11 - 128]
        mov dword[rdi + 2148], r11d
        mov dword[rdi + 2144], r11d
        mov dword[rdi + 4], r11d
        mov dword[rdi], r11d
        add rdi, 8
        dec r10d
        jmp e80_LBB9_71
e80_LBB9_73:
        inc r8
        jmp e80_LBB9_69
e80_LBB9_74:
        inc rax
        jmp e80_LBB9_67
e80_LBB9_75:
        push 12
        pop rdi
        mov esi, 410
        mov edx, 2105376
        call e80_text
        mov edi, 536
        mov esi, 428
        call present
e80_LBB9_76:
        mov rdx, qword[rbp - 48]
        sub rdx, qword[rbp - 56]
        push 15
        pop rdi
        push 1
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        lea r15, [help]
        jns e80_LBB9_4
        push 1
        pop rax
        jmp e80_LBB9_79
e80_LBB9_78:
        xor eax, eax
e80_LBB9_79:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
reset_machine:
        xor ecx, ecx
        lea rdx, [e80_rom]
        lea rax, [memory]
e80_LBB10_1:
        cmp rcx, 16384
        je e80_LBB10_2
        mov sil, byte[rcx + rdx]
        mov byte[rcx + rax], sil
        inc rcx
        jmp e80_LBB10_1
e80_LBB10_2:
        mov ecx, 16384
e80_LBB10_3:
        cmp rcx, 65536
        je e80_LBB10_6
        mov byte[rcx + rax], 0
        inc rcx
        jmp e80_LBB10_3
e80_LBB10_6:
        push rbp
        mov rbp, rsp
        mov qword[cpu+8], rax
        lea rdi, [cpu]
        mov esi, 69888
        call Z80Reset
        and dword[frame_phase], 0
        pop rbp
        jmp reset_keys
snapshot_load:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 80
        mov rsi, rdi
        xor ebx, ebx
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js e80_LBB11_12
        mov r14, rax
        xor ecx, ecx
        lea r15, [snapshot]
        push 5
        pop rbx
e80_LBB11_2:
        mov r12d, ecx
        cmp ecx, 49179
        ja e80_LBB11_4
        mov eax, r12d
        lea rdx, [r15 + rax]
        mov ecx, 49180
        sub rcx, rax
        mov rdi, rbx
        mov rsi, r14
        xor r8d, r8d
        call native_call
        lea ecx, [rax + r12]
        test rax, rax
        jg e80_LBB11_2
e80_LBB11_4:
        xor ebx, ebx
        push 6
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp r12d, 49179
        jne e80_LBB11_12
        movzx r14d, word[snapshot+23]
        lea eax, [r14 + 1]
        cmp ax, 16385
        jb e80_LBB11_12
        cmp byte[snapshot+25], 2
        ja e80_LBB11_12
        call reset_machine
        xor ecx, ecx
        lea rax, [memory]
e80_LBB11_8:
        cmp rcx, 49152
        je e80_LBB11_9
        mov dl, byte[rcx + r15 + 27]
        mov byte[rcx + rax + 16384], dl
        inc rcx
        jmp e80_LBB11_8
e80_LBB11_9:
        lea rcx, [cpu+44]
        mov qword[rbp - 112], rcx
        lea rcx, [cpu+42]
        mov qword[rbp - 104], rcx
        lea rcx, [cpu+40]
        mov qword[rbp - 96], rcx
        lea rcx, [cpu+38]
        mov qword[rbp - 88], rcx
        lea rcx, [cpu+26]
        mov qword[rbp - 80], rcx
        lea rcx, [cpu+24]
        mov qword[rbp - 72], rcx
        lea rcx, [cpu+22]
        mov qword[rbp - 64], rcx
        lea rcx, [cpu+30]
        mov qword[rbp - 56], rcx
        lea rcx, [cpu+28]
        mov qword[rbp - 48], rcx
        xor ecx, ecx
e80_LBB11_10:
        cmp rcx, 9
        je e80_LBB11_11
        movzx edx, word[r15 + 2*rcx + 1]
        mov rsi, qword[rbp + 8*rcx - 112]
        mov word[rsi], dx
        inc rcx
        jmp e80_LBB11_10
e80_LBB11_11:
        mov cl, byte[snapshot]
        mov byte[cpu+48], cl
        mov cl, byte[snapshot+19]
        shr cl, 2
        and cl, 1
        mov byte[cpu+47], cl
        mov byte[cpu+46], cl
        movzx ecx, byte[snapshot+20]
        mov word[cpu+36], cx
        movzx ecx, word[snapshot+21]
        mov word[cpu+20], cx
        movzx eax, word[r14 + rax]
        mov word[cpu+32], ax
        lea eax, [r14 + 2]
        mov word[cpu+34], ax
        mov al, byte[snapshot+25]
        mov byte[cpu+51], al
        mov al, byte[snapshot+26]
        and al, 7
        mov byte[cpu+70], al
        push 1
        pop rbx
e80_LBB11_12:
        mov eax, ebx
        add rsp, 80
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
reset_keys:
        push rbp
        mov rbp, rsp
        xor eax, eax
        lea rcx, [pressed]
e80_LBB12_1:
        cmp rax, 384
        je e80_LBB12_2
        mov byte[rax + rcx], 0
        inc rax
        jmp e80_LBB12_1
e80_LBB12_2:
        xor eax, eax
        lea rcx, [keyboard_rows]
e80_LBB12_3:
        cmp rax, 8
        je e80_LBB12_6
        mov byte[rax + rcx], -1
        inc rax
        jmp e80_LBB12_3
e80_LBB12_6:
        pop rbp
        ret
refresh_keys:
        push rbp
        mov rbp, rsp
        lea rax, [refresh_keys.scans]
        xor edx, edx
        lea rsi, [keyboard_rows]
        lea rdi, [pressed]
        push 1
        pop r8
e80_LBB13_1:
        cmp rdx, 8
        je e80_LBB13_2
        mov byte[rdx + rsi], -1
        mov r9b, -1
        xor ecx, ecx
e80_LBB13_20:
        cmp rcx, 5
        je e80_LBB13_21
        movzx r10d, word[rax + 2*rcx]
        cmp byte[r10 + rdi], 0
        je e80_LBB13_24
        mov r10d, r8d
        shl r10d, cl
        not r10b
        and r9b, r10b
        mov byte[rdx + rsi], r9b
e80_LBB13_24:
        inc rcx
        jmp e80_LBB13_20
e80_LBB13_21:
        inc rdx
        add rax, 10
        jmp e80_LBB13_1
e80_LBB13_2:
        mov r8b, byte[pressed+56]
        mov al, byte[pressed+54]
        or al, r8b
        mov r9b, byte[pressed+312]
        mov dil, byte[pressed+14]
        mov r10d, r9d
        or r10b, dil
        mov sil, byte[pressed+331]
        or r10b, sil
        mov dl, byte[pressed+336]
        or r10b, dl
        mov cl, byte[pressed+328]
        or r10b, cl
        or r10b, al
        mov al, byte[pressed+333]
        or r10b, al
        je e80_LBB13_4
        and byte[keyboard_rows], -2
e80_LBB13_4:
        or r8b, byte[pressed+285]
        or r8b, r9b
        je e80_LBB13_6
        and byte[keyboard_rows+7], -3
e80_LBB13_6:
        cmp byte[pressed+284], 0
        je e80_LBB13_8
        and byte[keyboard_rows+6], -2
e80_LBB13_8:
        test dil, dil
        je e80_LBB13_10
        and byte[keyboard_rows+4], -2
e80_LBB13_10:
        test sil, sil
        je e80_LBB13_12
        and byte[keyboard_rows+3], -17
e80_LBB13_12:
        test dl, dl
        je e80_LBB13_14
        and byte[keyboard_rows+4], -17
e80_LBB13_14:
        test cl, cl
        je e80_LBB13_16
        and byte[keyboard_rows+4], -9
e80_LBB13_16:
        test al, al
        je e80_LBB13_18
        and byte[keyboard_rows+4], -5
e80_LBB13_18:
        pop rbp
        ret
halfcarry_add_table:
        db 0,16,16,16,0,0,0,16
halfcarry_sub_table:
        db 0,0,16,0,16,0,16,16
overflow_add_table:
        db 0,0,0,4,4,0,0,0
overflow_sub_table:
        db 0,4,0,0,0,0,4,0
        align 16
help:
        db 70,49,32,79,112,101,110,32,83,78,65,32,32,32,32,70,50,32,83,97,118,101,32,32,32,32,70,51,32,82,101,115,116,111,114,101,32,32,32,32,70,52,32,83,67,82,32,32,32,32,70,49,50,32,82,101,115,101,116,0
e80_L_str:
        db 52,56,75,32,83,78,65,32,115,110,97,112,115,104,111,116,32,108,111,97,100,101,100,0
e80_L_str_1:
        db 85,110,97,98,108,101,32,116,111,32,108,111,97,100,32,52,56,75,32,83,78,65,32,115,110,97,112,115,104,111,116,0
e80_L_str_2:
        db 83,97,118,101,100,32,47,66,65,67,75,85,80,46,83,78,65,0
e80_L_str_3:
        db 85,110,97,98,108,101,32,116,111,32,115,97,118,101,32,115,110,97,112,115,104,111,116,0
backup:
        db 47,66,65,67,75,85,80,46,83,78,65,0
e80_L_str_4:
        db 76,111,97,100,101,100,32,47,66,65,67,75,85,80,46,83,78,65,0
e80_L_str_5:
        db 85,110,97,98,108,101,32,116,111,32,108,111,97,100,32,47,66,65,67,75,85,80,46,83,78,65,0
screen_file:
        db 47,83,67,82,69,69,78,46,83,67,82,0
e80_L_str_6:
        db 83,97,118,101,100,32,47,83,67,82,69,69,78,46,83,67,82,0
e80_L_str_7:
        db 85,110,97,98,108,101,32,116,111,32,115,97,118,101,32,115,99,114,101,101,110,0
e80_L_str_8:
        db 67,104,111,111,115,101,32,97,32,52,56,75,32,83,78,65,32,115,110,97,112,115,104,111,116,0
e80_L_str_9:
        db 85,110,97,98,108,101,32,116,111,32,111,112,101,110,32,102,105,108,101,32,100,105,97,108,111,103,0
e80_L_str_10:
        db 83,97,118,101,32,47,66,65,67,75,85,80,46,83,78,65,63,32,69,110,116,101,114,32,47,32,69,115,99,0
e80_L_str_11:
        db 76,111,97,100,32,47,66,65,67,75,85,80,46,83,78,65,63,32,69,110,116,101,114,32,47,32,69,115,99,0
e80_L_str_12:
        db 83,97,118,101,32,47,83,67,82,69,69,78,46,83,67,82,63,32,69,110,116,101,114,32,47,32,69,115,99,0
e80_L_str_13:
        db 82,101,115,101,116,32,116,104,101,32,83,112,101,99,116,114,117,109,63,32,69,110,116,101,114,32,47,32,69,115,99,0
        align 16
refresh_keys.scans:
        dw 42
        dw 44
        dw 45
        dw 46
        dw 47
        dw 30
        dw 31
        dw 32
        dw 33
        dw 34
        dw 16
        dw 17
        dw 18
        dw 19
        dw 20
        dw 2
        dw 3
        dw 4
        dw 5
        dw 6
        dw 11
        dw 10
        dw 9
        dw 8
        dw 7
        dw 25
        dw 24
        dw 23
        dw 22
        dw 21
        dw 28
        dw 38
        dw 37
        dw 36
        dw 35
        dw 57
        dw 29
        dw 50
        dw 49
        dw 48
        align 16
palette:
        dd 0
        dd 176
        dd 11534336
        dd 11534512
        dd 45056
        dd 45232
        dd 11579392
        dd 11579568
        dd 0
        dd 255
        dd 16711680
        dd 16711935
        dd 65280
        dd 65535
        dd 16776960
        dd 16777215
virtual at e80_bss
        align 16
sz53_table:
        rb 256
        align 16
sz53p_table:
        rb 256
        align 16
parity_table:
        rb 256
        align 16
ioblock_2_table:
        rb 256
        align 16
ioblock_dec1_table:
        rb 64
        align 16
ioblock_inc1_table:
        rb 64
        align 1
keyboard_rows:
        rb 8
        align 8
status:
        rb 8
        align 4
prompt:
        rb 4
        align 8
cpu:
        rb 72
        align 4
frame_phase:
        rb 4
        align 16
memory:
        rb 65536
        align 16
pressed:
        rb 384
        align 16
snapshot:
        rb 49180
        align 4
rendered_phase:
        rb 4
        align 4
last_border:
        rb 4
        align 8
rendered_status:
        rb 8
        align 16
last_screen:
        rb 6912
end virtual
