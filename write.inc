.DATA
    A_STAFF_ID_PREFIX  DB "STF"
    A_CURRENT_STAFF_COUNTER DW 1
    A_NEW_STAFF_ID DB 10 DUP(0)         ; Buffer to hold the complete staff ID

    A_STAFF_ID_LENGTH DW ?

    A_TEN db 10

    A_delimiter db "|", 0

    A_Write_Input_Buffer DB 1024 DUP(?)         ; Buffer to store file content
    A_buffer_Length DW ?                        ; Actual Length
    A_buffer_Index DW 0                         ; 
    A_staffFileName DB 'staff.txt', 0           ; Temp File name
    A_Write_fileHandle DW ?                     ; To store the file handle
    
    A_INVALID_WRITE_FILE_MSG DB "Error to open file!$"

.CODE

;===================================;
;---------- Create New ID ----------;
;===================================;
A_CREATE_NEW_ID PROC
    CALL A_OPEN_READ_STAFF_FILE
    MOV A_CURRENT_STAFF_COUNTER, 1

    A_COMPARE_LAST_LINE:
    MOV AX, 0
    MOV AL, [SI]
    CMP AX, 0
    JE A_CREATE_ID
    CALL A_STRING_NEXT_LINE
    INC A_CURRENT_STAFF_COUNTER

    JMP A_COMPARE_LAST_LINE

    A_CREATE_ID:
        CALL A_CLOSE_READ_STAFF_FILE
        MOV SI, 0
        MOV CX, 3
        A_LOAD_STF_INTO_ID:
            MOV AL, A_STAFF_ID_PREFIX[SI]
            MOV A_NEW_STAFF_ID[SI], AL
            INC SI
            LOOP A_LOAD_STF_INTO_ID

            MOV AX, 0
            MOV AX, A_CURRENT_STAFF_COUNTER

        A_LOAD_NUMBER_INTO_ID:
            DIV A_TEN
            MOV BX, AX
            ADD BL, 30H
            MOV A_NEW_STAFF_ID[SI], BL
            INC SI
            ADD BH, 30H
            MOV A_NEW_STAFF_ID[SI], BH
            INC SI
            
            MOV A_STAFF_ID_LENGTH, SI

        RET
A_CREATE_NEW_ID ENDP

;===================================;
;------ Open Write Staff File ------;
;===================================;
A_OPEN_ADD_NEW_STAFF PROC

    ; Open the staff file for writing (read/write access)
    MOV AH, 3DH                   ; Function: Open file
    MOV AL, 2                     ; Mode: Read/Write access
    LEA DX, A_staffFileName         ; DS:DX points to the file name
    INT 21H                       ; DOS interrupt to open the file
    MOV A_Write_fileHandle, AX      ; Store the file handle returned in AX

    ; Move the file pointer to the end of the file
    MOV AH, 42H                   ; Function: Move file pointer
    MOV AL, 2                     ; Mode: Move to end of file
    XOR CX, CX                    ; High word of offset (0)
    XOR DX, DX                    ; Low word of offset (0)
    MOV BX,A_Write_fileHandle      ; File handle in BX
    INT 21H                       ; DOS interrupt to move the file pointer

    ; Create a new staff ID
    CALL A_CREATE_NEW_ID            ; Call auto generate a new ID

    ; Write the new staff ID to the file
    MOV AH, 40H                   ; Function: Write to file
    MOV BX, A_Write_fileHandle      ; File handle in BX
    LEA DX, A_NEW_STAFF_ID          ; DS:DX points to the staff ID
    MOV CX, A_STAFF_ID_LENGTH       ; Number of bytes to write (staff ID length)
    INT 21H                       ; DOS interrupt to write data

    ; Write the delimiter '|'
    MOV AH, 40H                   ; Function: Write to file
    MOV BX, A_Write_fileHandle      ; File handle in BX
    MOV DX, OFFSET A_delimiter      ; DS:DX points to the delimiter '|'
    MOV CX, 1                     ; Number of bytes to write (1)
    INT 21H                       ; DOS interrupt to write data

    ; Write the staff password to the file
    MOV AH, 40H                   ; Function: Write to file
    MOV BX, A_Write_fileHandle      ; File handle in BX
    MOV DX, OFFSET A_STAFF_PASSWORD  ; DS:DX points to the password
    MOV CL, A_ACT_STAFF_PASSWORD    ; Number of bytes to write (password length)
    INT 21H                       ; DOS interrupt to write data

    ; Write the delimiter '|'
    MOV AH, 40H                   ; Function: Write to file
    MOV BX, A_Write_fileHandle      ; File handle in BX
    MOV DX, OFFSET A_delimiter      ; DS:DX points to the delimiter '|'
    MOV CX, 1                     ; Number of bytes to write (1)
    INT 21H                       ; DOS interrupt to write data

    ; Write the staff name to the file
    MOV AH, 40H                   ; Function: Write to file
    MOV BX, A_Write_fileHandle      ; File handle in BX
    MOV DX, OFFSET A_STAFF_NAME   ; DS:DX points to the staff name
    MOV CL, A_ACT_STAFF_NAME        ; Number of bytes to write (name length)
    INT 21H                       ; DOS interrupt to write data

    ; Write the delimiter '|'
    MOV AH, 40H                   ; Function: Write to file
    MOV BX, A_Write_fileHandle      ; File handle in BX
    MOV DX, OFFSET A_delimiter      ; DS:DX points to the delimiter '|'
    MOV CX, 1                     ; Number of bytes to write (1)
    INT 21H                       ; DOS interrupt to write data

    ; Write the staff telephone number to the file
    MOV AH, 40H                   ; Function: Write to file
    MOV BX, A_Write_fileHandle      ; File handle in BX
    MOV DX, OFFSET A_STAFF_TEL    ; DS:DX points to the telephone number
    MOV CL, A_ACT_STAFF_TEL         ; Number of bytes to write (telephone length)
    INT 21H                       ; DOS interrupt to write data

    ; Write the delimiter '|'
    MOV AH, 40H                   ; Function: Write to file
    MOV BX, A_Write_fileHandle      ; File handle in BX
    MOV DX, OFFSET A_delimiter      ; DS:DX points to the delimiter '|'
    MOV CX, 1                     ; Number of bytes to write (1)
    INT 21H                       ; DOS interrupt to write data

    ; Write the staff email to the file
    MOV AH, 40H                   ; Function: Write to file
    MOV BX, A_Write_fileHandle      ; File handle in BX
    MOV DX, OFFSET A_STAFF_EMAIL  ; DS:DX points to the email
    MOV CL, A_ACT_STAFF_EMAIL       ; Number of bytes to write (email length)
    INT 21H                       ; DOS interrupt to write data

    ; Write the delimiter '|'
    MOV AH, 40H                   ; Function: Write to file
    MOV BX, A_Write_fileHandle      ; File handle in BX
    MOV DX, OFFSET A_delimiter      ; DS:DX points to the delimiter '|'
    MOV CX, 1                     ; Number of bytes to write (1)
    INT 21H                       ; DOS interrupt to write data

    ; Write the staff gender to the file
    MOV AH, 40H                   ; Function: Write to file
    MOV BX, A_Write_fileHandle      ; File handle in BX
    MOV DX, OFFSET A_STAFF_GENDER ; DS:DX points to the gender
    MOV CL, A_ACT_STAFF_GENDER      ; Number of bytes to write (gender length)
    INT 21H                       ; DOS interrupt to write data

    ; Write the final delimiter '|'
    MOV AH, 40H                   ; Function: Write to file
    MOV BX, A_Write_fileHandle      ; File handle in BX
    MOV DX, OFFSET A_delimiter      ; DS:DX points to the delimiter '|'
    MOV CX, 1                     ; Number of bytes to write (1)
    INT 21H                       ; DOS interrupt to write data

    ; Write a new line character to the file
    MOV AH, 40H                   ; Function: Write to file
    MOV BX, A_Write_fileHandle      ; File handle in BX
    MOV DX, OFFSET NL             ; DS:DX points to the new line character
    MOV CX, 1                     ; Number of bytes to write (1)
    INT 21H                       ; DOS interrupt to write data

    ; Close the staff file
    MOV AH, 3EH                   ; Function: Close file
    MOV BX, A_Write_fileHandle      ; File handle in BX
    INT 21H                       ; DOS interrupt to close the file

    RET                           ; Return from the procedure

A_OPEN_ADD_NEW_STAFF ENDP


; ;===================================;
; ;--------- Open Write File ---------;
; ;===================================;
; OPEN_WRITE_STAFF_FILE PROC
;     MOV AH,3DH
;     MOV AL,1
;     LEA DX,filename
;     INT 21H
;     MOV Write_fileHandle,AX

;     RET
; OPEN_WRITE_STAFF_FILE ENDP

; ;===================================;
; ;-------- Close Write File ---------;
; ;===================================;
; CLOSE_WRITE_STAFF_FILE PROC

;     MOV BX,Write_fileHandle
;     MOV AH,3EH
;     INT 21H
    
;     RET
; CLOSE_WRITE_STAFF_FILE ENDP

; ;=================================;
; ;------------ HEADER -------------;
; ;=================================;
; WRTIE_HEADER PROC
; 	MOV SI, buffer_Index            ; Set SI to 0
; 	LEA SI, Write_Input_Buffer      ; Set SI how much can store

; 	LEA DI, header_staffdetails     ; Load header to DI
; 	CALL WRITE_STRING               ; Load header into file
	
; 	LEA DI, NL                      ; New Line
; 	CALL WRITE_STRING               ; Load New Line into file
	
; 	MOV AL, '$'                     
; 	MOV [SI], AL                    ; Move back '$' into SI
; 	INC SI
	
; 	CALL WRITE_BUFFER_TO_FILE
	
; 	RET
; WRTIE_HEADER ENDP

; ;=================================;
; ;------- Append the String -------;
; ;=================================;
; WRITE_STRING PROC
;     MOV AL, [DI]
; 	CMP AL, '$'
; 	JE doneAppending
	
; 	MOV [SI], AL
; 	INC DI
; 	INC SI
; 	JMP WRITE_STRING

; doneAppending:
; 	RET
; WRITE_STRING ENDP

; ;======================================;
; ;------- Write String to Buffer -------;
; ;======================================;
; WRITE_STRING_TO_BUFFER PROC

;     PUSH SI

;     MOV SI,buffer_Index                 ; MOV SI,0
;     LEA SI,Write_Input_Buffer

;     LEA DI,A_INPUT_STAFF_NAME
;     CALL WRITE_STRING

;     MOV AL,'|'
;     MOV [SI],AL
;     INC SI

;     LEA DI,A_INPUT_PASSWORD
;     CALL  WRITE_STRING

;     MOV AL,'|'
;     MOV [SI],AL
;     INC SI

;     LEA DI,A_INPUT_STAFF_TEL
;     CALL  WRITE_STRING

;     MOV AL,'|'
;     MOV [SI],AL
;     INC SI

;     LEA DI,A_INPUT_STAFF_EMAIL
;     CALL  WRITE_STRING

;     MOV AL,'|'
;     MOV [SI],AL
;     INC SI

;     LEA DI,A_INPUT_STAFF_GENDER
;     CALL  WRITE_STRING

;     MOV AL,'|'
;     MOV [SI],AL
;     INC SI

;     LEA DI,NL
;     CALL WRITE_STRING

;     MOV AL,'$'
;     MOV [SI],AL
;     INC SI

;     MOV buffer_Index,SI

;     CALL WRITE_BUFFER_TO_FILE

;     POP SI
;     RET
; WRITE_STRING_TO_BUFFER ENDP

; ;====================================;
; ;------- Write buffer to file -------;
; ;====================================;
; WRITE_BUFFER_TO_FILE PROC

;     LEA DI,Write_Input_Buffer
;     CALL COUNT_BUFFER_LENGTH

;     MOV AH,40H
;     MOV BX,Write_fileHandle
;     LEA DX,Write_Input_Buffer
;     MOV CX,buffer_Length
;     INT 21H

;     LEA DI,Write_Input_Buffer

;     ;Clear the buffer
;         MOV CX,buffer_Length
;         LEA DI,Write_Input_Buffer
;         MOV AL,0
;     clearLoop:
;         MOV [DI],AL
;         INC DI
;         LOOP clearLoop

;     MOV buffer_Index,0


;     RET
; WRITE_BUFFER_TO_FILE ENDP

; ;====================================;
; ;-------- Count Buffer Length -------;
; ;====================================;
; COUNT_BUFFER_LENGTH PROC

;     MOV AX,0
;     MOV BX,0

;     count_write_length:
;         MOV AL,[DI]

;         CMP AL,'$'
;         CALL end_write_count
;         INC DI
;         INC BL
;         JMP count_write_length


;     end_write_count:
;     MOV buffer_Length,BX

;     RET
; COUNT_BUFFER_LENGTH ENDP

; ;====================================;
; ;--------- Update File Name ---------;
; ;====================================;
; UPDATE_STAFF_FILE_NAME PROC

;     CALL OPEN_WRITE_STAFF_FILE
;     CALL WRTIE_HEADER

;     CALL OPEN_READ_TEMP_FILE
;     CALL STRING_NEXT_LINE

;     writeBackToOriginFile:
;         MOV AL,[SI]
;         CMP AX,0
;         JE endWriteBackToOrigin

;         CALL CLEAR_STRING_VARIABLE_BUFFER
;         CALL READ_STAFF_DETAILS
;         CALL WRITE_STRING_TO_BUFFER
;         JMP writeBackToOriginFile

;     endWriteBackToOrigin:
;         CALL CLOSE_WRITE_STAFF_FILE
;         CALL CLOSE_READ_STAFF_FILE
;         MOV AH,41H
;         LEA DX,TEMP_fileName
;         INT 21H

;         MOV AH,3CH
;         LEA DX,TEMP_fileName
;         MOV CX,0
;         INT 21H

;     done:
;         RET
    
;     handleError:
;         MOV AH,09H
;         LEA DX,INVALID_WRITE_FILE_MSG
;         INT 21H

;     RET
; UPDATE_STAFF_FILE_NAME ENDP
