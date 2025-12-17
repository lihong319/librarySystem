.DATA

    art1 db '     __..._   _...__', 13, 10, '$'
    art2 db '_..-"      `Y`      "-._', 13, 10, '$'
    art3 db '\           |           /', 13, 10, '$'
    art4 db '\\          |          //', 13, 10, '$'
    art5 db '\\\         |         ///', 13, 10, '$'
    art6 db ' \\\ _..---.|.---.._ ///', 13, 10, '$'
    art7 db '  \\`_..---.Y.---.._`//', 13, 10, '$'
    art8 db '    `               `', 13, 10, '$'
    
    ; Text beside the book
    text1 db ' __        __   _                            _', 13, 10, '$'
    text2 db '\ \      / /__| | ___ ___  _ __ ___   ___  | |_ ___', 13, 10, '$'
    text3 db ' \ \ /\ / / _ \ |/ __/ _ \| ''_ ` _ \ / _ \ | __/ _ \', 13, 10, '$'
    text4 db '  \ V  V /  __/ | (_| (_) | | | | | |  __/ | || (_) |', 13, 10, '$'
    text5 db '   \_/\_/_\___|_|\___\___/|_| |_| |_|\___|  \__\___/  _', 13, 10, '$'
    text6 db '| |   (_) |__  _ __ __ _ _ __ _   _  / ___| _   _ ___| |_ ___ _ __ ___', 13, 10, '$'
    text7 db '| |   | | ''_ \| ''__/ _` | ''__| | | | \___ \| | | / __| __/ _ \ ''_ ` _ \', 13, 10, '$'
    text8 db '| |___| | |_) | | | (_| | |  | |_| |  ___) | |_| \__ \ ||  __/ | | | | |', 13, 10, '$'
    text9 db '|_____|_|_.__/|_|  \__,_|_|   \__, | |____/ \__, |___/\__\___|_| |_| |_|', 13, 10, '$'
    text10 db '                              |___/         |___/', 13, 10, '$'

    A_DISP_TITLE_BAR DB "================================================================================ $",0DH,0AH,"$"
    A_DISP_SIGNUP_BAR DB "                                   Sign Up                                     $",0DH,0AH,"$"
    A_DISP_LOGIN_BAR DB "                                    Log in                                     $",0DH,0AH,"$"
    A_DISP_MENU_BAR DB "                                     Menu                                      $",0DH,0AH,"$"

    A_DISP_PRESS_ANY_KEY DB " Press any key to continue... $"

.CODE


A_TITLE_BAR PROC
    MOV AH,09H
    LEA DX,A_DISP_TITLE_BAR
    INT 21H
    RET
A_TITLE_BAR ENDP 


PRINT_LOGO PROC
    lea dx, art1        
    mov ah, 09h         
    int 21h
    lea dx, art2
    mov ah, 09h         
    int 21h
    lea dx, art3
    mov ah, 09h         
    int 21h
    lea dx, art4
    mov ah, 09h         
    int 21h
    lea dx, art5
    mov ah, 09h         
    int 21h
    lea dx, art6
    mov ah, 09h         
    int 21h
    lea dx, art7
    mov ah, 09h         
    int 21h
    lea dx, art8
    mov ah, 09h         
    int 21h

    ; Print Text beside the book
    lea dx, text1
    mov ah, 09h         
    int 21h
    lea dx, text2
    mov ah, 09h         
    int 21h
    lea dx, text3
    mov ah, 09h         
    int 21h
    lea dx, text4
    mov ah, 09h         
    int 21h
    lea dx, text5
    mov ah, 09h         
    int 21h
    lea dx, text6
    mov ah, 09h         
    int 21h
    lea dx, text7
    mov ah, 09h         
    int 21h
    lea dx, text8
    mov ah, 09h         
    int 21h
    lea dx, text9
    mov ah, 09h         
    int 21h
    lea dx, text10
    mov ah, 09h         
    int 21h
    RET
PRINT_LOGO ENDP

CLEAR_SCREEN PROC

    MOV AH, 06H    ; Scroll up window
    MOV AL, 00H    ; Scroll entire window
    MOV BH, 07H    ; Set attribute (light gray on black)
    MOV CH, 00H    ; Upper-left row coordinate
    MOV CL, 00H    ; Upper-left column coordinate
    MOV DH, 24H    ; Lower-right row coordinate
    MOV DL, 79H    ; Lower-right column coordinate
    INT 10H        ; BIOS video interrupt

    ; Set cursor at the top-left corner
    MOV AH, 02H    ; Set cursor position
    MOV BH, 00H    ; Page number (usually 0)
    MOV DH, 00H    ; Row coordinate
    MOV DL, 00H    ; Column coordinate
    INT 10H        ; BIOS video interrupt
CLEAR_SCREEN ENDP

CLEAR_SCREEN_TO_NORMAL PROC
    MOV AX,0
    MOV AX,0
    MOV AX,0
    MOV AX,0
    RET
CLEAR_SCREEN_TO_NORMAL ENDP

A_PRESS_ANY_KEY PROC

    CALL NEW_LINE
    MOV AH,09H
    LEA DX,A_DISP_PRESS_ANY_KEY
    INT 21H

    MOV AH,07H
    INT 21H
    RET
A_PRESS_ANY_KEY ENDP