.global unstruct_s

unstruct_s:
    # unpacked[0] = (int64_t) packed_p->u_byte;
 
    lbu t0, 0(a0)
    sd t0, 0(a1)

    # unpacked[1] = (int64_t) packed_p->s_byte;
    lb t0, 1(a0)
    sd t0, 8(a1)

    # unpacked[2] = (int64_t) packed_p->u_int;
    lwu t0, 4(a0)
    sd t0, 16(a1)

    # unpacked[3] = (int64_t) packed_p->s_int;
    lw t0, 8(a0)
    sd t0, 24(a1)

    # unpacked[4] = (int64_t) packed_p->s_double;
    ld t0, 16(a0)
    sd t0, 32(a1)

    ret
