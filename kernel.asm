.code

dot_product_asm PROC
    xorps xmm0, xmm0
    
    test r8d, r8d
    jle done

loop_start:
    movss xmm1, DWORD PTR [rcx]
    mulss xmm1, DWORD PTR [rdx]
    addss xmm0, xmm1
    add rcx, 4
    add rdx, 4
    dec r8d
    jnz loop_start

done:
    movss DWORD PTR [r9], xmm0
    ret
dot_product_asm ENDP

END