; SiS 7012 shares the ICH AC-link setup but needs its own analog output gate.
AC97_SIS_7012 = 0x70121039
SIS_AC97_ANALOG = 0x4c

; RDI = audio bus base. Intel/nForce BAR1 need not extend to this offset.
ac97_sis_enable_analog:
        lea     rdx,[rdi+SIS_AC97_ANALOG]
        ac97_in  ax
        or      ax,1
        ac97_out ax
        ret
