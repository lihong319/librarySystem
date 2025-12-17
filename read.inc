.DATA

    A_Read_Input_Buffer DW 1024 DUP(?)
    A_Read_filehandle DW ?
    A_INVALID_READ_FILE_MSG DB "Invalid file !$"

.CODE

;===================================;
;---------- Open Read File ---------;
;===================================;
A_OPEN_READ_STAFF_FILE PROC

    MOV AH,3DH                      ; open file
    MOV AL,0                        ; open for reading
    LEA DX,A_staffFileName
    INT 21H
    JC  A_FILE_ERROR                  ; jump when carry flag occured[when open file]
    MOV A_Read_filehandle,AX          ; store AX --> filehandle 

    MOV BX,A_Read_filehandle          ; use the filehandle 
    LEA DX,A_Read_Input_Buffer        ; Load
    MOV CX,1024
    MOV AH,3FH
    INT 21H
    JC A_FILE_ERROR

    LEA SI, A_Read_Input_Buffer

RET
A_OPEN_READ_STAFF_FILE ENDP



;===================================;
;--------- Close Read File ---------;
;===================================;
A_CLOSE_READ_STAFF_FILE PROC
    CALL A_CLEAR_READ_FILE_BUFFER

    MOV BX,A_Read_filehandle
    MOV AH,3EH
    INT 21H
    JC A_FILE_ERROR
    
RET
A_CLOSE_READ_STAFF_FILE ENDP

A_FILE_ERROR:
    JMP A_FIND_FILE_ERROR


;===================================;
;-------- Clear Read Buffer --------;
;===================================;
A_CLEAR_READ_BUFFER PROC
    MOV CX,A_buffer_Length
    MOV AL,0

A_clear_loop:
    MOV [DI],AL                  ; store each value become 0 
    INC DI                       ; increase 1 
    LOOP A_clear_loop
    RET
A_CLEAR_READ_BUFFER ENDP

;===================================;
;--------- Find File Error ---------;
;____ error message & close file ___;
;===================================;
A_FIND_FILE_ERROR PROC

    MOV AH,09H
    LEA DX,A_INVALID_READ_FILE_MSG
    INT 21H
    JMP A_exitREADfile

A_exitREADfile:
    call A_CLOSE_READ_STAFF_FILE   
    RET
A_FIND_FILE_ERROR ENDP

;=======================================;
;-------- Read String From File --------;
;=======================================;
A_READ_STRING_FROM_FILE PROC

    A_readStringLoop:
        MOV AL,[SI]
        CMP AL,'|'
        JE A_endReadString

        MOV [DI],AL
        INC SI
        INC DI
        JMP A_readStringLoop

    A_endReadString:
        MOV AL,'$'
        MOV [DI],AL
        INC SI

    RET
A_READ_STRING_FROM_FILE ENDP

;=====================================;
;-------- Read String details --------;
;=====================================;
A_READ_STAFF_DETAILS PROC

    LEA DI,A_INPUT_STAFF_NAME
    CALL A_READ_STRING_FROM_FILE

    LEA DI,A_INPUT_PASSWORD
    CALL A_READ_STRING_FROM_FILE

    LEA DI,A_INPUT_STAFF_TEL
    CALL A_READ_STRING_FROM_FILE

    LEA DI,A_INPUT_STAFF_EMAIL
    CALL A_READ_STRING_FROM_FILE

    LEA DI,A_INPUT_STAFF_GENDER
    CALL A_READ_STRING_FROM_FILE

    CALL A_STRING_NEXT_LINE

    RET
A_READ_STAFF_DETAILS ENDP

;===================================;
;-------- String Next Line ---------;
;===================================;
A_STRING_NEXT_LINE PROC

    A_nextLineCheck:
        MOV AL,[SI]
        CMP AL,0DH
        JE A_endSkipLine
        INC SI
        JMP A_nextLineCheck


    A_endSkipLine:
        ADD SI, 2

    RET
A_STRING_NEXT_LINE ENDP

;===================================;
;---- Calculating String Length ----;
;===================================;
A_CALCULATE_STRING_LENGTH PROC

    MOV BX,0

    A_count_read_length:
        MOV AL,[DI]
        
        CMP AL,'$'
        JE A_end_read_count

        INC DI
        INC BL
        JMP A_count_read_length
    
    A_end_read_count:
    RET
A_CALCULATE_STRING_LENGTH ENDP

;======================================;
;---- Clear String Variable Buffer ----;
;======================================;
A_CLEAR_STRING_VARIABLE_BUFFER PROC

    LEA DI,A_INPUT_STAFF_NAME
    CALL A_CLEAR_READ_BUFFER

    LEA DI,A_INPUT_PASSWORD
    CALL A_CLEAR_READ_BUFFER

    LEA DI,A_INPUT_STAFF_TEL
    CALL A_CLEAR_READ_BUFFER

    LEA DI,A_INPUT_STAFF_EMAIL
    CALL A_CLEAR_READ_BUFFER

    LEA DI,A_INPUT_STAFF_GENDER
    CALL A_CLEAR_READ_BUFFER

    RET
A_CLEAR_STRING_VARIABLE_BUFFER ENDP

;================================;
;---- Clear Read File Buffer ----;
;================================;
A_CLEAR_READ_FILE_BUFFER PROC

    ; clear the buffer
         MOV CX,1024
         LEA DI,A_Read_Input_Buffer
         MOV AL,0
    A_clearReadBufferLoop:
        MOV [DI],AL
        INC DI
        LOOP A_clearReadBufferLoop

    RET
A_CLEAR_READ_FILE_BUFFER ENDP
