
.data
	dir: .word 1
	pos: .word 1


.text

.global blinker


blinker:

	push {r0, r4, r5, r7}				//Push used register to stack

    ldr r7, =dir
    ldr r3, [r7]
    cmp r3, #0
    bne .go_left
    b .go_right

.done:
    ldr r4, =pos
    ldr r2, [r4]
    ldr r5, =0x41200000
    str r2, [r5]
    
	pop {r0, r4, r5, r7}
	bx lr


.go_left:
    ldr r4, =pos
    ldr r2, [r4]
    lsl r3, r2, #1
    str r3, [r4]

    cmp r3, #8
    bne .done

    mov r3, #0
    str r3, [r7]

    b .done


.go_right:
    ldr r4, =pos
    ldr r2, [r4]
    lsr r3, r2, #1
    str r3, [r4]

    cmp r3, #1
    bne .done

    str r3, [r7]

    b .done

