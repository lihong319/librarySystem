.DATA
	separator_s DB '-------------------------------------------------', 0Dh, 0Ah, '$'
	separator1_s DB '================================================', 0Dh, 0Ah, '$'
	msg_welcome_s DB '      	Welcome to Add Student Page', 0Dh, 0Ah, '$'
	
    buffer_s DB 600 DUP('$')         ; buffer_s to store file content
	filename2_s DB 'Student.txt',0              
	FHANDLE_s DW ?               
	BYTEcount_s DW ?

    newline_s DB 0Dh, 0Ah, '$'       ; newline_s for display
	invalidInput_s DB 'Invalid Input!!!',0DH,0AH,'$'
	validInput_s DB 'Valid Input.',0DH,0AH,'$'
	successful_write_file_s DB 'Successful Write File!!!',0Dh, 0Ah,'$'
	errorMsg_s DB 'Error reading file!', 0Dh, 0Ah, '$'       ; Error message for file read failure
	isAgain_s DB ?
	show_StudentID_s DB 'This is the Student ID:$'
	str_tel_s DB 'Please enter the Phone Number:$'
	inputTel_s DB 13 DUP('$'),'$'
	tel_success_s DB 'Phone Number Created Successful',0DH,0AH,'$'
	invalidTel_s DB 'Invalid Phone Number.',11 DUP(' '),0DH,0AH,'$'
	
	str_name_s DB 'Please enter the Student Name:$'
	inputName_s DB 100 DUP('$')
	name_success_s DB 'Name Created Successful.                                      ',0DH,0AH,'$'
	invalid_Name_s DB 'Invalid Character in name',20 DUP(' '),'.Please enter again!!!',0DH,0AH,'$'
	msg_thankyou_s DB 'Successfully create a new Student Data.Thank you.',0DH,0AH,'$'
	msg_thankyou_cancel_s DB 'Successfully cancel the Student Data.Thank you.',0DH,0AH,'$'
	prompt_s DB 'Confirm add Student:$'
	

	new_buffer_s DB 500 DUP('$')
	stud_ID_s DB 5 DUP('$')
	storeStudID_s DB 5 DUP('$')
	storeName_s DB 100 DUP('$')
	storeTel_s DB 14 DUP('$')
	bytesWritten1_s DW ?
	writebuffer_s DB 100 DUP('$')
	count_s_name_s DB 0
	count_s_tel_s DB 0
	num_s DB ?
	temp_s DB ?
	count_s DB ?
.CODE
validateConfirmation PROC
	
loop_Again:
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 10       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	MOV AH,09H
	LEA DX,prompt_s
	INT 21H
	
	MOV AH,01H
	INT 21H
	
isAgain_s_loop:

	CMP AL,'Y'
	JE match_Y
	
	CMP AL,'N'
	JE match_N	
	
	CMP AL,'y'
	JE match_Y
	
	CMP AL,'n'
	JE match_N
	
	MOV AH,09H
	LEA DX,newline_s
	INT 21H	
	
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 11       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	MOV AH,09H
	LEA DX,invalidInput_s
	INT 21H
	
	JMP loop_Again
	
match_Y:
	MOV AH,09H
	LEA DX,newline_s
	INT 21H	
	
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 11       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	MOV AH,09H
	LEA DX,validInput_s
	INT 21H	
	
	MOV isAgain_s,AL
	
	RET
	
match_N:
	MOV AH,09H
	LEA DX,newline_s
	INT 21H	
	
	MOV isAgain_s,AL
	
	RET
validateConfirmation ENDP

countLine_stud PROC 

	CALL readFile_stud
	MOV BX,0
	MOV SI,OFFSET buffer_s

LOOP1:	
	MOV AL,'$'
	CMP [SI],AL
	JE end_program
	
	MOV AL,0AH
	CMP [SI],AL
	JE plus

	INC SI
	JMP LOOP1
	
plus:
	INC BX
	INC SI
	JMP LOOP1
	
end_program:
	mov count_s,BL
	XOR SI,SI
	RET
	
countLine_stud ENDP
generateid_stud PROC

    CALL countLine_stud
	MOV SI,OFFSET stud_ID_s
    MOV AL, count_s          ; AL = count_s value
	
	MOV BL,'S'
	MOV [SI],BL
	INC SI
	
	CMP AL,9
	JA twoDigit_s
	JMP threeDigit_s
	
twoDigit_s:
    MOV AH, 0              
    DIV ten              
	
	MOV BL,'0'
	MOV [SI],BL
	INC SI
	
	MOV DL,AL
	ADD DL,30H
	MOV [SI],DL
	INC SI

	INC AH
	MOV DL,AH
	ADD DL,30H
	MOV [SI],DL
	INC SI
	                 
	XOR SI,SI
	MOV SI,OFFSET stud_ID_s
	MOV DI,OFFSET storeStudID_s
	
	MOV CX,4
loop4_s:
	MOV AL,[SI]
	MOV [DI],AL
	INC SI
	INC DI
	LOOP loop4_s
	
	MOV byte ptr [DI],'|'
	INC DI
	
	XOR DI,DI
	XOR SI,SI
	RET
	
threeDigit_s:
	MOV AH, 0              
    DIV ten              
	
	MOV BL,'0'
	MOV [SI],BL
	INC SI

	MOV BL,'0'
	MOV [SI],BL
	INC SI
	
	INC AH
	MOV DL,AH
	ADD DL,30H
	MOV [SI],DL
	INC SI
	
	XOR SI,SI
	MOV SI,OFFSET stud_ID_s
	MOV DI,OFFSET storeStudID_s
	
	MOV CX,4
loop1_s:
	MOV AL,[SI]
	MOV [DI],AL
	INC SI
	INC DI
	LOOP loop1_s
	
	MOV byte ptr [DI],'|'
	INC DI
	XOR DI,DI
	XOR SI,SI
	RET
	
generateid_stud ENDP
validateTel PROC
	
AGAIN_s:	
	
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 8       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	XOR SI,SI
	XOR DI,DI
	MOV AH,09H
	LEA DX,str_tel_s
	INT 21H
	
	MOV AH,0AH
	LEA DX,inputTel_s
	INT 21H
	
	LEA SI,inputTel_s
	
compare_length_s:
	MOV AL,10
	CMP [SI+1],AL
	JE validate_s
	
	MOV AL,11
	CMP [SI+1],AL
	JE validate_s
	
	JMP INVALID_INPUT_s
	
validate_s:
	MOV AL,'0'
	CMP [SI+2],AL
	JNE INVALID_INPUT_s
	
	MOV AL,'1'
	CMP [SI+3],AL
	JNE INVALID_INPUT_s
	
	MOV AL,'1'
	CMP[SI+4],AL
	JE check_digit_1_s
	
	MOV AL,'5'
	CMP[SI+4],AL
	JE check_digit_5_s
	
	MOV AL,'1'
	CMP[SI+4],AL
	JL INVALID_INPUT_s
	
	MOV AL,'9'
	CMP[SI+4],AL
	JA INVALID_INPUT_s

	JMP valid_phone_s

check_digit_1_s:
	MOV AL,10
	CMP [SI+1],AL
	JE phone_10_s
	
	JMP INVALID_INPUT_s

check_digit_5_s:
	MOV AL,11
	CMP [SI+1],AL
	JE phone_11_s
	
	JMP INVALID_INPUT_s
	
INVALID_INPUT_s:
	MOV AH,09H
	LEA DX,newline_s
	INT 21H	

	mov ah, 02h      ; Function: Set cursor position
    mov dh, 9       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	XOR SI,SI
	XOR DI,DI
	LEA DI,inputTel_s+2
	LEA SI,invalidTel_s+22
	
	MOV CX,11
loop8_s:
	MOV AL,[DI]
	MOV [SI],AL
	INC SI
	INC DI
	LOOP loop8_s
	
	MOV AH,09H
	LEA DX,invalidTel_s
	INT 21H	
	
	XOR SI,SI
	XOR DI,DI
	JMP AGAIN_s
	
phone_10_s:
	LEA SI,inputTel_s+2
	
	MOV CX,10
loop_phone1_s:
	MOV AL,'0'
	CMP [SI],AL
	JL INVALID_INPUT_s
	
	MOV AL,'9'
	CMP [SI],AL
	JA INVALID_INPUT_s
	
	INC SI
	LOOP loop_phone1_s

	JMP valid_phone_s
	
phone_11_s:
	LEA SI,inputTel_s+2
	MOV CX,11
loop_phone_s:
	MOV AL,'0'
	CMP [SI],AL
	JL INVALID_INPUT_s
	
	MOV AL,'9'
	CMP [SI],AL
	JA INVALID_INPUT_s
	
	INC SI
	LOOP loop_phone_s

	JMP valid_phone_s
	
valid_phone_s:	
	MOV AH,09H
	LEA DX,newline_s
	INT 21H	
	
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 9       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	MOV AH,09H
	LEA DX,tel_success_s
	INT 21H	
	
	XOR SI,SI
	MOV SI,OFFSET storeTel_s
	XOR DI,DI
	LEA DI,inputTel_s+2
	
	MOV CL,[inputTel_s+1]
	MOV count_s_tel_s,CL	
	
write_loop3_s:
	MOV AL,[DI]
	MOV [SI],AL

	INC SI
	INC DI
	LOOP write_loop3_s
	
	XOR SI,SI
	XOR DI,DI
	RET
validateTel ENDP
validateName PROC

again_name_s:
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 6       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	MOV AH,09H
	LEA DX,str_name_s
	INT 21H
	
	LEA DX,inputName_s
	MOV AH,0AH
	INT 21H

	MOV CL,[inputName_s+1]  ; Length of the name
	MOV temp_s,CL
	LEA SI,inputName_s+2    ; Start checking characters from inputName+2
loop2_s:
    MOV AL, [SI]

    CMP AL, 'A'
    JB invalid_character_s  ; If less than 'A', invalid
    CMP AL, 'Z'
    JBE next_character_s    ; If between 'A' and 'Z', valid

    CMP AL, 'a'
    JB invalid_character_s  ; If less than 'a', invalid
    CMP AL, 'z'
    JBE next_character_s    ; If between 'a' and 'z', valid

    JMP invalid_character_s ; If none of the above, invalid

next_character_s:
    INC SI
    LOOP loop2_s
	
	
valid_name:
	MOV AH,09H
	LEA DX,newline_s
	INT 21H
	
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 7       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	MOV AH,09H
	LEA DX,name_success_s
	INT 21H	
	
	XOR SI,SI
	MOV SI,OFFSET storeName_s
	LEA DI,inputName_s+2
	
	MOV CL,[inputName_s+1]
	MOV count_s_name_s,CL
	
write_loop_s:
	MOV AL,[DI]
	MOV [SI],AL
	
	INC DI
	INC SI
	LOOP write_loop_s
	
	XOR SI,SI
	XOR DI,DI
	RET	

invalid_character_s:
	MOV AH,09H
	LEA DX,newline_s
	INT 21H
	
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 7       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	XOR SI,SI
	LEA SI,invalid_Name_s+26
	XOR DI,DI
	LEA DI,inputName_s+2
	
	MOV CL,temp_s
loop3_s:
	MOV AL,[DI]
	MOV [SI],AL
	
	INC DI
	INC SI
	LOOP loop3_s
	
	MOV AH,09H
	LEA DX,invalid_Name_s
	INT 21H
	
	JMP again_name_s
	
validateName ENDP
;emove_dollar PROC
;	CALL readFile_stud
;   ; Process buffer to remove '$' characters
;   mov si, offset buffer_s
;   mov di, offset new_buffer_s
;   mov cx, BYTEcount_s
;
;rocess_loop_s:
;   mov al, [si]               ; Load byte from buffer
;   cmp al, '$'                ; Compare with '$'
;   je skip_char_s             ; If '$', skip writing to buffer1
;   mov [di], al               ; Otherwise, write byte to buffer1
;    inc di
;	
;skip_char_s:
;    inc si
;    loop process_loop_s
;
;	
;    ; Determine the length of the modified buffer
;    mov ax, di
;    sub ax, offset new_buffer_s
;    mov bytesWritten1_s, ax
;
;    ; Open the file for writing
;    mov ah, 3Ch                ; Function 3Ch: Create file
;    mov al, 1                  ; AL = 0 (normal file)
;    lea dx, filename2_s         ; DS:DX points to the filename
;    int 21h
;    mov FHANDLE_s, ax       ; Store file handle in filehandle2
;
;    ; Write the modified data to the file
;    mov ah, 40h                ; Function 40h: Write to file
;    mov bx, FHANDLE_s       ; BX = file handle
;    lea dx, new_buffer_s       ; DS:DX points to the modified buffer
;    mov cx, bytesWritten1_s     ; CX = number of bytes to write
;    int 21h
;    
;    ; Close the file
;    mov ah, 3Eh                ; Function 3Eh: Close file
;    mov bx, FHANDLE_s       ; BX = file handle
;    int 21h
;	
;	RET
;remove_dollar ENDP


Print_header_s PROC
    ; Clear the screen using BIOS INT 10h
    mov ah, 06h      ; Function: Scroll up window (effectively clears screen if CX to DX is the entire window)
    mov al, 0        ; Scroll entire screen (0 means clear all lines)
    mov bh, 07h      ; Attribute for blank spaces (white on black background)
    mov cx, 0000h    ; Starting position: Top-left corner (row 0, column 0)
    mov dx, 184Fh    ; Ending position: Bottom-right corner (row 24, column 79)
    int 10h          ; Call BIOS to clear the screen
    
    ; Move the cursor to row 15, column 5 for separator
    mov ah, 02h      ; Function: Set cursor position
    mov dh, 1       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
    
    ; Print the separator
    mov dx, offset separator_s     ; Load the separator string into DX
    call PrintString_s               ; Print the string


    ; Move the cursor to row 0, column 5
    mov ah, 02h      ; Function: Set cursor position
    mov dh, 2        ; Row 0 (first row)
    mov dl, 15        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
    
	mov dx, offset msg_welcome_s  ; Point to the welcome message
	call PrintString_s
    ; Move the cursor to row 15, column 5 for separator
    mov ah, 02h      ; Function: Set cursor position
    mov dh, 3       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
    
    ; Print the separator
    mov dx, offset separator_s     ; Load the separator string into DX
    call PrintString_s   
	RET
Print_header_s ENDP
PrintString_s PROC
    ; Prints the string pointed to by DX using DOS interrupt
    mov ah, 09h
    int 21h
    ret
PrintString_s ENDP
writeFile_stud PROC
	mov ah, 3Dh                      ; DOS service - Open file
    mov al, 1                     ; Mode: Write access only
    lea dx, filename2_s                  ; Point to file name
    int 21h                           ; DOS interrupt
    mov FHANDLE_s, ax                ; Store the file handle
	
	; Step 2: Move the file pointer to the end of the file
    mov ah, 42h                      ; DOS service - Move file pointer
    mov al, 02h                      ; Move pointer relative to the end of file
    xor cx, cx                       ; Set CX:DX to 0 to move 0 bytes (just go to end)
    xor dx, dx
    mov bx, FHANDLE_s                ; File handle
    int 21h   
	
	MOV DI,OFFSET writebuffer_s
	MOV SI,OFFSET storeStudID_s
	MOV CX,4

loop6_s:
	MOV AL,[SI]
	MOV [DI],AL
	
	INC DI
	INC SI
	LOOP loop6_s
	
	MOV AL,'|'
	MOV [DI],AL
	INC DI
	
	XOR SI,SI
	MOV SI,OFFSET storeName_s
	MOV CL,count_s_name_s

loopp_s:
    LODSB           ; Load byte from [SI] into AL and increment SI
    STOSB           ; Store byte from AL into [DI] and increment DI
	LOOP loopp_s
	
	MOV AL,'|'
	MOV [DI],AL
	INC DI

	XOR SI,SI
	MOV SI,OFFSET storeTel_s
	MOV BL,count_s_tel_s
	MOV DL,0
	
loop5_s:
	CMP DL,3
	JE add_line_s
	
	MOV AL,[SI]
	MOV [DI],AL

	INC DL
	INC SI
	INC DI
	DEC BL
	JNZ loop5_s
	
	JMP continue_s
add_line_s:
	MOV AL,'-'
	MOV [DI],AL
	INC DI
	XOR DL, DL                 ; Reset the digit counter

loop7_s:
    ; Copy the remaining digits
    CMP BL, 0                  ; Check if there are remaining digits
    JE continue_s              ; If no remaining digits, end

    MOV AL, [SI]               ; Load the current digit
    MOV [DI], AL               ; Store the digit in the output buffer

    INC SI                     ; Move to the next input digit
    INC DI                     ; Move to the next position in the output buffer
    DEC BL                     ; Decrement the count of remaining digits
    JMP loop7_s                ; Repeat until all digits are processed
	
continue_s:	
	MOV AL,0Dh
	MOV [DI],AL
	INC DI
	
	MOV AL,0Ah
	MOV [DI],AL
	INC DI
	
	MOV AL,'$'
	MOV [DI],AL
	
	MOV BL,0
	ADD BL,count_s_tel_s
	ADD BL,count_s_name_s
	ADD BL,10
	MOV num_s,BL
	
	mov ah, 40h                       ; DOS service - Write to file
    mov bx, FHANDLE_s                ; File handle
    lea dx,writebuffer_s                  ; Address of data to write
    mov CL,num_s                         
    int 21h                           
	
    ; Step 4: Close the file
    mov ah, 3Eh                       ; DOS service - Close file
    mov bx, FHANDLE_s                ; File handle
    int 21h                           ; DOS interrupt
	
	XOR SI,SI
	XOR DI,DI
	RET
writeFile_stud ENDP
student_function PROC

	CALL Print_header_s
	
	MOV AH,09H
	LEA DX,newline_s
	INT 21H
	
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 5       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	MOV AH,09H
	LEA DX,show_StudentID_s
	INT 21H
	
	CALL generateid_stud
	
	MOV AH,09H
	LEA DX,stud_ID_s
	INT 21H
	
	MOV AH,09H
	LEA DX,newline_s
	INT 21H

	MOV SI,OFFSET storeStudID_s
	MOV DI,OFFSET stud_ID_s
	MOV CX,4

write_loop2_s:
	MOV AL,[DI]
	MOV [SI],AL

	INC DI
	INC SI
	LOOP write_loop2_s
	
	CALL validateName
	CALL validateTel
	
	CALL validateConfirmation
	MOV AL,isAgain_s
	
	CMP AL,'Y'
	JE write_stud_s
	
	CMP AL,'y'
	JE write_stud_s
	
	JMP end_s
	
write_stud_s:
	CALL remove_dollar
	CALL writeFile_stud	
	
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 12       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	MOV AH,09H
	LEA DX,writebuffer_s
	INT 21H	
	
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 13       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	MOV AH,09H
	LEA DX,msg_thankyou_s
	INT 21H		
	
	
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 14       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	MOV AH,09H
	LEA DX,separator1_s
	INT 21H	
	
	RET	

end_s:	
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 12       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	MOV AH,09H
	LEA DX,msg_thankyou_cancel_s
	INT 21H	

	mov ah, 02h      ; Function: Set cursor position
    mov dh, 13       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	MOV AH,09H
	LEA DX,separator1_s
	INT 21H	
	
	RET	
student_function ENDP