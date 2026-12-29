// S23 9.0 lib64/libgui.so, android::BLASTBufferQueue::initialize() icinde 0xd5d08..0xd5d57 (20 komut).
// Oradaki "BLASTBufferQueue created" gunluk satirinin yerine gecer; baska is yapmayan bolumdur.
// Kaynak: stok A36 9.0 ve stok A52 6.1 libgui ayni isi yapar (ad "[FP Maskview]" iceriyorsa kullanim biti 0x400000900).
// x19 = this, x20 = &mName (this+0x30, sonraki cagri icin korunur), mConsumer = this+0xc48,
// IGraphicBufferConsumer::setConsumerUsageBits = vtable+0xb0 (stok vtable'dan okundu).
        ldrb    w8, [x19, #0x30]
        ldr     x10, [x19, #0x40]
        add     x9, x20, #1
        tst     w8, #1
        csel    x0, x9, x10, eq
        adrp    x1, METIN
        add     x1, x1, :lo12:METIN
        bl      STRSTR_PLT
        cbz     x0, SON
        ldr     x0, [x19, #0xc48]
        mov     x1, #0x900
        movk    x1, #4, lsl #32
        ldr     x8, [x0]
        ldr     x8, [x8, #0xb0]
        blr     x8
        b       SON
        nop
        nop
        nop
        nop
