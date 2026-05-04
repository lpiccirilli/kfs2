global isr_keyboard
extern keyboard_handler

isr_keyboard:
    pushad
    cld
    call keyboard_handler
    popad
    iret
