; Joel Tan Hou Jun
.DATA
	
	; Display messages and separators
	separator_b DB '---------------------------------------------', 0Dh, 0Ah, '$'  ; Separator line for output
	separator1_b DB '=====================================', 0Dh, 0Ah, '$' ; Another separator for output
	msg_welcome_b DB '      	Welcome to Borrow Page', 0Dh, 0Ah, '$' ; Welcome message for borrow page

	; Buffers for file content and data manipulation
	buffer_b DB 300 DUP('$')         ; Buffer to store file content (300 bytes)
	buffer1_b DB 1500 DUP('$')       ; Larger buffer for storing more data (1500 bytes)
	buffer2_b DB 400 DUP('$')        ; Another buffer for data manipulation (400 bytes)
	new_buffer_b DB 400 DUP('$')     ; Buffer to store modified data (400 bytes)

	; File handling variables
	filename_b DB 'Borrow.txt',0                          ; File name for borrowing details
	fileresult_input_book_b DB 'Book.txt',0               ; File name for book details
	fileresult_input_book1_b DB 'Student.txt',0           ; File name for student details
	filehandle_b DW ?                                     ; File handle for borrow file
	FHANDLE_b DW ?                                        ; File handle variable
	filehandle1_b DW ?                                    ; File handle for book file
	filehandle2_b DW ?                                    ; File handle for student file

	; File operation variables
	bytesRead_b DW ?                                      ; Store the number of bytes read from file
	BYTECOUNT_b DW ?                                      ; Store the byte count for file operations
	bytesWritten_b DW ?                                   ; Store the number of bytes written to file

	; Success and error messages
	successMsg_b DB 'File read successfully!', 0Dh, 0Ah, '$' ; Success message for file read
	errorMsg_b DB 'Error reading file!', 0Dh, 0Ah, '$'       ; Error message for file read failure
	newline_b DB 0Dh, 0Ah, '$'                               ; Newline character for output

	; Data writing buffer
	writeData_b DB 1000 DUP('$')                            ; Buffer for writing data to file (1000 bytes)

	; Line counting variable
	count_line_borrow_b DB 0                                ; Variable to store line count for borrow data

	; Input prompts
	prompt_stud_b DB '3. Please enter the Student ID:$'         ; Prompt for entering student ID
	promptbookID_b DB '5. Please enter the first Book ID:$'           ; Prompt for entering book ID
	promptbookID_b1 DB '6. Please enter the second Book ID:$'           ; Prompt for entering book ID
	msg_repeat_b DB 'Input Book ID repeated.Please enter again!!!                   ',0DH,0AH,'$'  ; Message for repeated book ID input

	; Input storage variables
	inputQty_b DB ?                                         ; Store the quantity of books to borrow
	input_stud_b DB 6 DUP('$')                              ; Buffer for storing student ID input (up to 6 characters)
	firstInputbookid_b DB 6 DUP('$')                        ; Buffer for storing the first book ID input (up to 6 characters)
	secondInputbookid_b DB 6 DUP('$')                       ; Buffer for storing the second book ID input (up to 6 characters)

	; Validation messages
	invalidInput_b DB 'Invalid Input!!!',0DH,0AH,'$'        ; Message for invalid input
	validInput_b DB 'Valid Input.',0DH,0AH,'$'              ; Message for valid input

	; Student and book error/found messages
	stud_notFound_b DB 'Error:','Student ID',5 DUP(' '),' not found! Please try again.',0DH,0AH,'$' ; Error for student ID not found
	stud_Found_b DB 'Founded Student ID                                               ',0DH,0AH,'$'        ; Message for found student ID
	book_notFound_b DB 'Error:','Book ID',5 DUP(' '),' not found! Please try again.',0DH,0AH,'$'    ; Error for book ID not found
	book_Found_b DB 'Founded Book ID                                               ',0DH,0AH,'$'           ; Message for found book ID
	available_book DB 300 DUP('$')
	; Quantity input prompt
	qtyofbook_b DB '4. How many book you want to borrow (1-2):$' ; Prompt to ask the quantity of books to borrow

	; Borrow ID related messages and variables
	showborrowID_b DB '1. This is new Borrow ID:$'             ; Message to display new borrow ID
	borrow_ID_b DB 4 DUP('$')                               ; Buffer to store the generated borrow ID
	arraystudentID_b DB 200 DUP('$')                        ; Buffer to store multiple student IDs
	arrbookID_b DB 200 DUP('$')                             ; Buffer to store multiple book IDs
	arrBook_borrow_b DB 200 DUP('$')                        ; Buffer to store borrowed book IDs

	; Borrow date-related variables
	borrowDate_b DB '2. This is current Borrow Date:$'         ; Message to display the current borrow date
	index_b DB 0                                            ; Index variable for array manipulations

	; Input validation for length
	invalid_length_stud_b DB 'The length of Student ID should not more than 4!!!',0DH,0AH,'$' ; Error message for invalid student ID length
	invalid_length_book_b DB 'The length of Book ID should not more than 4!!!',0DH,0AH,'$'   ; Error message for invalid book ID length

	; Book borrow status message
	is_bookBorrow_b DB 'Error: This Book ',5 DUP(' '),' is currently unavailable.',0DH,0AH,'$' ; Error for unavailable book
	succesful_borrow_b DB 'Borrow Successful!!!                                 ',0DH,0AH,'$' ; Success message for borrowing a book

	; File write confirmation message
	successful_write_file_b DB 'Successful Write File!!!                         ',0Dh, 0Ah,'$' ; Message for successful file write

	; Borrow confirmation and status messages
	confirm_make_b DB 'Confirm make the Borrow:$'           ; Message to confirm the borrow creation
	isAgain_b DB ?                                          ; Flag to check if the user wants to repeat an action

	; Thank you messages
	thank_you_b DB 'The Borrow has been created Successful.$' ; Thank you message for successful borrow creation
	thank_you_cancel_b DB 'The Borrow has been Cancel.$'     ; Message for canceling the borrow process

	; Input result and storage buffers
	result_input_book DB 4 DUP('$'),'$'                     ; Buffer for storing the result of the first input book ID
	result_input_book1 DB 4 DUP('$'),'$'                    ; Buffer for storing the result of the second input book ID
	storeDate_b DB 9 DUP('$')                               ; Buffer to store the date of borrow (9 characters)
	storeborrowID_b DB 5 DUP('$')                           ; Buffer to store borrow ID (5 characters)
	storestudentID_b DB 5 DUP('$')                          ; Buffer to store student ID (5 characters)
	input_borrow_b DB 6 DUP('$')                            ; Buffer to store borrow input data (up to 6 characters)
	storeStud_b DB 6 DUP('$')                               ; Buffer to store student ID for processing
.CODE

;Date 
DISP PROC

	MOV DL,BH      ; Since the values are in BX, BH Part
	ADD DL,30H     ; ASCII Adjustment
	MOV [DI],DL
	INC DI
	
	MOV AH,02H     ; To Print in DOS
	INT 21H
	
	MOV DL,BL      ; BL Part 
	ADD DL,30H     ; ASCII Adjustment
	MOV [DI],DL
	INC DI

	MOV AH,02H     ; To Print in DOS
	INT 21H
	
	RET
DISP ENDP  
getDate PROC
	MOV DI,OFFSET storeDate_b
	
	MOV AH,2AH    ; To get System Date
	INT 21H
	MOV AL,DL     ; Day is in DL
	AAM
	MOV BX,AX
	CALL DISP

	MOV DL,'|'
	MOV AH,02H    ; To Print / in DOS
	INT 21H
	
	MOV AL,'|'
	MOV [DI],AL
	INC DI
	
	MOV AH,2AH    ; To get System Date
	INT 21H
	MOV AL,DH     ; Month is in DH
	AAM
	MOV BX,AX
	CALL DISP	

	MOV DL,'|'    ; To Print / in DOS
	MOV AH,02H
	INT 21H

	MOV AL,'|'
	MOV [DI],AL
	INC DI

	MOV AH,2AH    ; To get System Date
	INT 21H
	ADD CX,0F830H ; To negate the effects of 16bit value,
	MOV AX,CX     ; since AAM is applicable only for AL (YYYY -> YY)	
	AAM
	MOV BX,AX
	CALL DISP	
	
	MOV AL,'|'
	MOV [DI],AL
	INC DI
	
	RET
getDate ENDP

;Student
readFile_stud PROC
	
	MOV AH, 03DH
    MOV AL, 0
    LEA DX, fileresult_input_book1_b
    INT 21H
    JC file_open_error_b       ; Jump to error handling if CF is set
    MOV FHANDLE_b, AX
    
    ; Read the file contents into the buffer
    MOV AH, 03FH
    MOV BX, FHANDLE_b
    LEA DX, buffer_b
    MOV CX, 500
    INT 21H
    JC file_read_error_b       ; Jump to error handling if CF is set
    MOV BYTECOUNT_b, AX
	
	RET
file_open_error_b:
    ; Handle file open error (e.g., display an error message)
    MOV AH, 09H
    LEA DX, errorMsg_b
    INT 21H
    JMP FIN_b

file_read_error_b:
    ; Handle file read error
    MOV AH, 09H
    LEA DX, errorMsg_b
    INT 21H
    JMP FIN_b
	
FIN_b:
    MOV AX, 4C00H
    INT 21H
	RET
readFile_stud ENDP
match_studID PROC
	CALL studArray              ; Initializes the array of student IDs.
reloop1_b:
   
    CALL input_function_stud     ; Prompts the user to input a student ID.
    CALL validateStudent         ; Validates the input student ID.
    
    MOV DI, OFFSET arraystudentID_b  ; DI points to the start of the stored student IDs array.
    MOV SI, 0                      ; SI starts at the beginning of the input student ID.
    MOV BX, 0                      ; BX is used to count matched characters.

    
loop4_b:

	CMP BX,4
	JE match1_stud

	MOV DL,'$'
	CMP [DI],DL
	JE mismatch 	

    MOV AL, storeStud_b[SI]       ; Get current character from the input
    CMP AL, [DI]                  ; Compare it with the current stored ID character
    JE add1_b                   ; If not equal, check if we need to skip or continue
	
	CMP SI,4
	JL set_b
	
	INC SI
	INC DI
	JMP loop4_b
 
set_b:
    MOV SI, 0                      ; Reset SI to start of the input ID.
    MOV BX, 0                      ; Reset BX to zero (no matched characters).
    INC DI                         ; Move to the next stored ID.
    JMP loop4_b                    ; Continue the loop.

	
add1_b:
    INC BX                         ; Increment the match counter (BX).
    INC SI                         ; Move to the next character of the input ID.
    INC DI                         ; Move to the next character of the stored ID.
    JMP loop4_b                    ; Continue the loop.

	
	
mismatch:
    XOR DI, DI                     ; Reset DI (clear the destination index).
    XOR SI, SI                     ; Reset SI (clear the source index).
 
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 8       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
    LEA DI, stud_notFound_b+17      ; Set DI to point to the correct position in the error message.
    MOV SI, OFFSET storeStud_b      ; Point SI to the input student ID.
    
    MOV CX, 4                      ; Loop to insert the unmatched student ID into the error message.
loop6_b:
    MOV AL, [SI]                   ; Copy character from input ID.
    MOV [DI], AL                   ; Insert into the error message.
    
    INC SI
    INC DI
    LOOP loop6_b
    
    MOV AH, 09H                    ; Print "Student Not Found" message.
    LEA DX, stud_notFound_b
    INT 21H
    
	XOR SI,SI
	XOR DI,DI
    JMP reloop1_b                  ; Restart the process (ask for input again).

    
match1_stud:
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 8       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
    MOV AH, 09H                    ; Print "Student Found" message.
    LEA DX, stud_Found_b
    INT 21H
    XOR SI, SI                     ; Clear SI.
    XOR DI, DI                     ; Clear DI.
    
    MOV DI, OFFSET storestudentID_b ; DI points to the variable where matched student ID will be stored.
    MOV SI, OFFSET storeStud_b      ; SI points to the input student ID.
    
    MOV CX, 4                      ; Copy the 4 characters of the student ID.
LOOP8_b:
    MOV AL, [SI]
    MOV [DI], AL
    
    INC SI
    INC DI
    LOOP LOOP8_b                   ; Loop to copy all 4 characters.
    
    MOV DL, '|'                    ; Add a delimiter '|' after the student ID.
    MOV [DI], DL
    INC DI
    
    XOR SI, SI                     ; Reset SI.
    XOR DI, DI                     ; Reset DI.
    RET                            ; Return to the calling procedure.


match_studID ENDP
studArray PROC
	;add into array
	CALL readFile_stud
	MOV SI,OFFSET buffer_b
	MOV DI,OFFSET arraystudentID_b
	
loop1_b:
	MOV AL,'S'
	CMP [SI],AL
	JE store_stud_b
	
	MOV AL,'$'
	CMP [SI],AL
	JE end1_b
	
	INC SI
	JMP loop1_b
	
store_stud_b:

	MOV CX,4
add_stud_b:
	MOV AL,[SI]
	MOV [DI],AL
	
	INC SI
	INC DI
	LOOP add_stud_b
	
	INC SI
	JMP loop2_b
	
loop2_b:
	MOV AL,0Ah
	CMP [SI],AL
	JNE add3_b
	
	JMP loop1_b
	
add3_b:
	INC SI
	JMP loop2_b
	
end1_b:
	XOR SI,SI
	XOR DI,DI
	RET
studArray ENDP
input_function_stud PROC 

input_1_b:
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 6       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	MOV AH,09H             ; Function 09h - Display String
	LEA DX,prompt_stud_b   ; Load the prompt message 'Please enter the Student ID:'
	INT 21H                ; DOS interrupt to display the message
	
	MOV AH,0Ah             ; Function 0Ah - Buffered Input (get input into buffer)
	LEA DX,input_stud_b    ; Load the buffer for student input
	INT 21H                ; DOS interrupt to read the student ID
	
	LEA SI,input_stud_b+2   ; Load the start of actual input (skip the first 2 bytes)
	MOV AL,[SI]             ; Move the first character of input into AL
	CMP AL,'s'              ; Compare the first character with 's'
	JE end_input_b          ; If it's 's', jump to the end
	
	MOV AL,[input_stud_b+1]  ; Move the length of the input into AL
	CMP AL,4                 ; Compare it with 4 (valid length for student ID)
	JA invalidlength_b       ; If length > 4, jump to handle invalid length
	JMP FIN_bish1_b          ; If valid, jump to the next section


invalidlength_b:
	MOV AH,09H
	LEA DX,newline_b        ; Print a newline for formatting
	INT 21H
	
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 7       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	MOV AH,09H
	LEA DX,invalid_length_stud_b  ; Print error message for invalid length
	INT 21H
	
	JMP input_1_b           ; Restart the input process
	
FIN_bish1_b:
	MOV AH,09H
	LEA DX,newline_b        ; Print a newline for formatting
	INT 21H
	XOR SI,SI               ; Clear SI register
	RET                     ; Return from the procedure

end_input_b:
	LEA SI,input_stud_b+2    ; Load the actual input again
	MOV AL,[SI]              ; Move the first character of input into AL
	SUB AL,20H               ; Subtract 20h (this could be a case-sensitive check)
	MOV [SI],AL              ; Store the modified value back to the buffer
	
	MOV AH,09H
	LEA DX,newline_b         ; Print a newline
	INT 21H
	XOR SI,SI                ; Clear SI
	RET                      ; Return from the procedure
input_function_stud ENDP
validateStudent PROC 
	;check the input must start with S and after S is digit
first_character_b:
	
	MOV SI,OFFSET input_stud_b+2
	
	CMP BYTE PTR[SI],'S'
	JNE invalid_input_b
	
	INC SI
	
	MOV CX,3
next_character_b:
	CMP BYTE PTR[SI],'0'
	JB invalid_input_b
	
	CMP BYTE PTR[SI],'9' 
	JA invalid_input_b
	
	INC SI
	LOOP next_character_b
	
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 9       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	MOV AH,09H
	LEA DX,validInput_b
	INT 21H

	XOR SI,SI
	MOV SI,OFFSET storeStud_b
	LEA DI,input_stud_b+2
	
	MOV CX,4
loop5_b:

	MOV AL,[DI]
	MOV [SI],AL
	
	INC SI
	INC DI
	
	LOOP loop5_b
	XOR SI,SI
	RET
invalid_input_b:

	mov ah, 02h      ; Function: Set cursor position
    mov dh, 9       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	MOV AH,09H
	LEA DX,invalidInput_b
	INT 21H
	
	CALL input_function_stud
	JMP first_character_b
validateStudent ENDP


readtoArray PROC
	CALL countLine_book
	
	MOV SI,OFFSET buffer1_b
	MOV DI,OFFSET arrbookID_b
	MOV AL,index_b
	MOV BX,AX


loop_nextLine1_b:
	
	MOV CX,4
loop_bookid_b:

	MOV AL,[SI]
	MOV [DI],AL
	
	INC SI
	INC DI
	LOOP loop_bookid_b

nextLine5_b:
	MOV DL,0Ah
	CMP [SI],DL
	JE end_array_b
	
	INC SI
	JMP nextLine5_b
	
end_array_b:

	INC SI
	DEC BL
	JNZ loop_nextLine1_b
	
	XOR SI,SI
	XOR DI,DI
	RET
	
readtoArray ENDP
countLine_book PROC
	
	CALL readFile_book	
    LEA SI,buffer1_b
	MOV BX,1
L3_b:
	MOV AL, [SI]                   ; Load the next character into AL
    CMP AL, 0Ah                    ; Check for newline character (LF)
    JE nextLine3_b                    ; If newline, count the line
	
    CMP AL, '$'                      ; Check for end of string (buffer)
    JE done_b1_b                       ; If end, jump to done_b

    INC SI                         ; Move to the next character
    JMP L3_b                         ; Repeat the loop

nextLine3_b:
    INC BX                         ; Increment line count
    INC SI                         ; Move to the next character
    JMP L3_b                         ; Continue the loop

done_b1_b:	
	MOV index_b,BL
	XOR SI,SI
	RET
	
countLine_book ENDP  
generateID PROC
	CALL countLine_borrow
	MOV AL,count_line_borrow_b
	INC AL
	
	MOV SI,OFFSET borrow_ID_b
	
	MOV DL,'W'
	MOV [SI],DL
	
	INC SI
	
	
	L2:
	CMP AL,9
	JBE add_zero_b
	
	CMP AL,99
	JBE add_secondzero_b
	
	JMP L2

add_zero_b:
	MOV DL,'0'
	MOV [SI],DL
	INC SI
	
	
	MOV DL,'0'
	MOV [SI],DL	
	INC SI
	
	ADD AL,30H
	MOV DL,AL
	MOV [SI],DL
	
	
	MOV AH,09H
	LEA DX,borrow_ID_b
	INT 21H
	
	XOR SI,SI
	
	MOV SI,OFFSET borrow_ID_b
	MOV DI,OFFSET storeborrowID_b
	
	MOV CX,4
loop7_b:
	MOV AL,[SI]
	MOV [DI],AL
	INC SI
	INC DI
	LOOP loop7_b
	
	MOV BYTE PTR[DI],'|'
	
	XOR SI,SI
	XOR DI,DI
	RET
	
add_secondzero_b:
	MOV DL,'0'
	MOV [SI],DL
	
	
	INC SI
	
	ADD AH,30H
	MOV DL,AH
	MOV [SI],DL
	
	INC SI
	
	ADD AL,30H
	MOV DL,AL
	MOV [SI],DL
		
	MOV AH,09H
	LEA DX,borrow_ID_b
	INT 21H
	XOR SI,SI
	
	MOV SI,OFFSET borrow_ID_b
	MOV DI,OFFSET storeborrowID_b
	
	MOV CX,4
loop19_b:
	MOV AL,[SI]
	MOV [DI],AL
	INC SI
	INC DI
	LOOP loop19_b
	
	MOV BYTE PTR[DI],'|'
	
	XOR SI,SI
	XOR DI,DI
	RET
generateID ENDP
validatebookID PROC

check_character_b:
	LEA SI,firstInputbookid_b+2
	
	MOV AL,'B'
	CMP [SI],AL
	JNE invalid_input_b1
	
	INC SI
	
	MOV CX,3
check_digit_b:
	MOV AL,[SI]
	
	CMP AL,'0'
	JB invalid_input_b1
	
	CMP AL,'9' 
	JA invalid_input_b1
	
	INC SI
	LOOP check_digit_b
	
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 12       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	MOV AH,09H
	LEA DX,validInput_b
	INT 21H
	
	MOV AH,09H
	LEA DX,newline_b
	INT 21H
	
	XOR SI,SI
	RET
invalid_input_b1:
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 12       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	MOV AH,09H
	LEA DX,invalidInput_b
	INT 21H

	MOV AH,09H
	LEA DX,newline_b
	INT 21H
	
	XOR SI,SI
	CALL input_function_book
	JMP check_character_b
validatebookID ENDP 
input_function_book2 PROC
input2_b:
    mov ah, 02h      ; Function: Set cursor position
    mov dh, 14       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	MOV AH,09H
	LEA DX,promptbookID_b1
	INT 21H
	
	LEA DX,secondInputbookid_b
	MOV AH,0Ah
	INT 21H
	
	LEA SI,secondInputbookid_b+2

	MOV AL,'b'
	CMP [SI],AL
	JE end_input_b_function_book1_b

	MOV AL, [secondInputbookid_b+1]            ; Load the length byte into AL
	CMP AL, 4
	JA invalidlength_b2_b
	
	JMP FIN_bish3_b
	
invalidlength_b2_b:
	MOV AH,09H
	LEA DX,newline_b
	INT 21H
	
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 15       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	MOV AH,09H
	LEA DX,invalid_length_book_b
	INT 21H
	
	JMP input2_b
	
FIN_bish3_b:	
	XOR SI,SI
	RET
	
end_input_b_function_book1_b:

	LEA SI,secondInputbookid_b+2
	MOV AL,[SI]
	SUB AL,20H
	MOV [SI],AL

	MOV AH,09H
	LEA DX,newline_b
	INT 21H
	XOR SI,SI
	RET
input_function_book2 ENDP
validatebookID2 PROC

check_character_b1_b:
	LEA SI,secondInputbookid_b+2
	
	MOV AL,'B'
	CMP [SI],AL
	JNE invalid_input_b2_b
	
	INC SI
	
	MOV CX,3
check_digit_b1_b:
	MOV AL,[SI]
	
	CMP AL,'0'
	JB invalid_input_b2_b
	
	CMP AL,'9' 
	JA invalid_input_b2_b
	
	INC SI
	LOOP check_digit_b1_b

	
	MOV AH,09H
	LEA DX,newline_b
	INT 21H
	
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 15       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	MOV AH,09H
	LEA DX,validInput_b
	INT 21H

	RET
invalid_input_b2_b:	

	mov ah, 02h      ; Function: Set cursor position
    mov dh, 16       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	MOV AH,09H
	LEA DX,invalidInput_b
	INT 21H
	
	CALL input_function_book2
	JMP check_character_b1_b
validatebookID2 ENDP 
readFile_book PROC
	MOV AH, 3Dh            ; Function 3Dh: Open file
    MOV AL, 0              ; AL = 0 (read-only mode)
    LEA DX, fileresult_input_book_b       ; DS:DX points to the filename
    INT 21h
    JC FILEERROR_b          ; If CF is set, jump to error handler
    MOV filehandle1_b, AX     ; Store file handle

    ; Read the file
    MOV AH, 3Fh            ; Function 3Fh: Read from file
    MOV BX, filehandle1_b     ; BX = file handle
    LEA DX, buffer1_b         ; DS:DX points to the buffer
    MOV CX, 1500            ; CX = number of bytes to read
    INT 21h
    JC FILEERROR_b          ; If CF is set, jump to error handler
    MOV BYTECOUNT_b, AX      ; AX contains the number of bytes read

	MOV AH, 3Eh            ; Function 3Eh: Close file
    MOV BX, filehandle1_b     ; BX = file handle
    INT 21h
	RET
	
FILEERROR_b:
    ; Display error message
    MOV AH, 09h
    LEA DX, errorMsg_b
    INT 21h

    ; Exit the program with an error code
    MOV AX, 4C01h          ; Return code 01 indicates an error
    INT 21h
	RET
readFile_book ENDP
input_function_book PROC
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 11       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position	
input1_b:
	XOR SI,SI
	MOV AH,09H
	LEA DX,promptbookID_b
	INT 21H
	
	LEA DX,firstInputbookid_b
	MOV AH,0Ah
	INT 21H
	
	LEA SI,firstInputbookid_b+2

	MOV AL,'b'
	CMP [SI],AL
	JE end_input_b_function_book

	MOV AL, [firstInputbookid_b+1]            ; Load the length byte into AL
	CMP AL, 4
	JA invalidlength_b1_b
	
	JMP FIN_bish2_b
	
invalidlength_b1_b:
	MOV AH,09H
	LEA DX,newline_b
	INT 21H
	
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 13       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	MOV AH,09H
	LEA DX,invalid_length_book_b
	INT 21H
	
	XOR SI,SI
	JMP input1_b
	
FIN_bish2_b:	
	MOV AH,09H
	LEA DX,newline_b
	INT 21H
	
	XOR SI,SI
	RET
	
end_input_b_function_book:

	LEA SI,firstInputbookid_b+2
	MOV AL,[SI]
	SUB AL,20H
	MOV [SI],AL

	MOV AH,09H
	LEA DX,newline_b
	INT 21H
	
	XOR SI,SI
	RET
input_function_book ENDP

;Store into array for helpful when matching book ID
bookID PROC
	MOV SI,OFFSET result_input_book
	LEA DI,firstInputbookid_b+2
	
	MOV CX,4
LOOP3_b:
	MOV AL,[DI]
	MOV [SI],AL
	
	INC DI
	INC SI
	LOOP LOOP3_b
	
	XOR SI,SI
	XOR DI,DI
	RET
bookID ENDP
bookID1 PROC 

	MOV SI,OFFSET result_input_book1
	LEA DI,secondInputbookid_b+2
	
	MOV CX,4
LOOP18_b:
	MOV AL,[DI]
	MOV [SI],AL
	
	INC DI
	INC SI
	LOOP LOOP18_b
	
	XOR SI,SI
	XOR DI,DI
	RET
bookID1 ENDP

bookAvailable PROC
	CALL readtoArray
	
	MOV SI,OFFSET arrbookID_b
	MOV DI,OFFSET available_book
	MOV BX,0
	
loop22_b:
	CMP BX,9
	JE add_nextLine_b
	
	MOV AL,'$'
	CMP [SI],AL
	JE end_3_b
	
	MOV CX,4
loop23_b:
	MOV AL,[SI]
	MOV [DI],AL
	INC DI
	INC SI
	LOOP loop23_b
	
	MOV AL,','
	MOV [DI],AL
	INC DI
	INC BX
	JMP loop22_b
	
add_nextLine_b:
	MOV AL,0Dh
	MOV [DI],AL
	INC DI
	
	MOV AL,0Ah
	MOV [DI],AL
	INC DI
	
	MOV CX,14
loop24_b:
	MOV AL,' '
	MOV [DI],AL
	INC DI
	LOOP loop24_b
	
	XOR BX,BX
	JMP loop22_b
end_3_b:	
	XOR SI,SI
	XOR DI,DI
	
	MOV AH,09H
	LEA DX,available_book
	INT 21H
	
	MOV AH,09H
	LEA DX,newline_b
	INT 21H
	RET
bookAvailable ENDP
match_bookID PROC

	CALL readtoArray

start_count2_b:

    CALL input_function_book
	CALL validatebookID
    CALL bookID

    MOV SI, OFFSET arrbookID_b  ; Load the array address
    MOV CX, 0                 ; Initialize the comparison counter
	MOV DI,0	
	
loop_8:  

    CMP CX, 4                 ; Check if 4 characters have been compared
    JE match5_b                 ; If yes, print 'book found' message 	
	
    MOV DL, '$'               ; Check for end of arrbookID with '$'
    CMP DL, [SI]
    JE end_LOOP8_b             ; If end, exit the loop		
	
	MOV AL,result_input_book[DI]
    CMP AL, [SI]                ; Compare the characters
    JE match_8_b                ; Jump to match_2 if they are equal
	
	CMP DI,4
	JL set_6_b
	
    INC SI                    ; Move to the next character in arrbookID
	INC DI
    JMP loop_8                ; Continue the loop

set_6_b:
	MOV CX,0
	MOV DI,0
	INC SI
	JMP loop_8

match_8_b:
    INC DI                    ; Move to the next character in inputbookID
    INC SI                    ; Move to the next character in arrbookID
    INC CX                    ; Increment the comparison counter
    JMP loop_8                ; Continue comparing

match5_b:
	
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 13       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
    MOV AH, 09H
    LEA DX, book_Found_b         ; Print 'book found' message
    INT 21H
	
	XOR SI,SI
	XOR DI,DI
	RET

	
end_LOOP8_b:  
	MOV AH,09H
	LEA DX,newline_b
	INT 21H

	mov ah, 02h      ; Function: Set cursor position
    mov dh, 13       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	XOR DI,DI
	XOR SI,SI
	MOV DI,OFFSET result_input_book
	LEA SI,book_notFound_b+14
	
	MOV CX,4
loop_16_b:
	MOV AL,[DI]
	MOV [SI],AL
	
	INC SI
	INC DI
	LOOP loop_16_b
	
    MOV AH, 09H
    LEA DX, book_notFound_b         ; Print 'book found' message
    INT 21H  
	
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 14       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	CALL bookAvailable
	MOV AH,09H
	LEA DX,newline_b
	INT 21H	
	JMP start_count2_b
	
match_bookID ENDP
match_bookID1 PROC

	CALL readtoArray
start_count3:

    CALL input_function_book2
	CALL validatebookID2
    CALL bookID1

    MOV SI, OFFSET arrbookID_b  
    MOV CX, 0                 
	MOV DI,0	
	
loop_11:  
	
    CMP CX, 4                 
    JE match1                	
	
    MOV DL, '$'              
    CMP DL, [SI]
    JE end_loop1_b1            		
	
	MOV AL,result_input_book1[DI]
    CMP AL, [SI]               
    JE match_3               
	
	CMP DI,4
	JL set_zero
	
    INC SI                   
	INC DI
    JMP loop_11                

set_zero:
	MOV CX,0
	MOV DI,0
	INC SI
	JMP loop_11

match_3:

    INC DI                    
    INC SI                    
    INC CX                    
    JMP loop_11               

match1:
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 17       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
    MOV AH, 09H
    LEA DX, book_Found_b       
    INT 21H

	XOR SI,SI
	XOR DI,DI
	RET

end_loop1_b1:  
	MOV AH,09H
	LEA DX,newline_b
	INT 21H
	
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 17       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	XOR DI,DI
	XOR SI,SI
	MOV DI,OFFSET result_input_book1
	LEA SI,book_notFound_b+13
	
	MOV AL,' '
	MOV [SI],AL
	INC SI
	
	MOV CX,4
loop_9:
	MOV AL,[DI]
	MOV [SI],AL
	
	INC SI
	INC DI
	LOOP loop_9
	
    MOV AH, 09H
    LEA DX, book_notFound_b         ; Print 'book found' message
    INT 21H  
	
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 18       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position	
	CALL bookAvailable
	MOV AH,09H
	LEA DX,newline_b
	INT 21H
	JMP start_count3
match_bookID1 ENDP
validateQty PROC

isValidDigit:
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 9       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
    MOV AH, 09H
    LEA DX, qtyofbook_b        ; Load the prompt message asking for the quantity of books.
    INT 21H                    ; Display the prompt.
    
    MOV AH, 01H                ; Function 01H: Get a single character input from the user.
    INT 21H


    CMP AL, '1'                ; Check if the input is '1'.
    JB digit                   ; If the input is less than '1', it's invalid, so jump to `digit`.
    
    CMP AL, '2'                ; Check if the input is '2'.
    JA digit                   ; If the input is greater than '2', it's invalid, so jump to `digit`.
    
    MOV AH, 09H
    LEA DX, newline_b          ; Print a newline for better output formatting.
    INT 21H
    
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 10       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
    MOV AH, 09H
    LEA DX, validInput_b       ; Print a message acknowledging the valid input.
    INT 21H
    
    MOV inputQty_b, AL         ; Store the valid input in `inputQty_b` for further use.
    XOR SI, SI                 ; Clear SI for future use.
    RET                        ; Return to the calling procedure.


	JMP isValidDigit
	
digit:
    MOV AH, 09H
    LEA DX, newline_b          ; Print a newline for better formatting.
    INT 21H
    
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 10       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
    MOV AH, 09H
    LEA DX, invalidInput_b     ; Display an error message indicating invalid input.
    INT 21H
    
    JMP isValidDigit           ; Go back to prompt the user again.
validateQty ENDP
input_validateConfirmation PROC
	
again1_b:
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 18       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
    MOV AH, 09H
    LEA DX, confirm_make_b      ; Load the prompt message asking for confirmation.
    INT 21H                     ; Display the prompt.
    
    MOV AH, 01H                 ; Function 01H: Get a single character input from the user.
    INT 21H

	
isAgain_b_loop:
    CMP AL, 'Y'                 ; Check if the input is 'Y'.
    JE match_Y_b                  ; If yes, jump to `match_Y`.
    
    CMP AL, 'N'                 ; Check if the input is 'N'.
    JE match_N_b                  ; If yes, jump to `match_N`.
    
    CMP AL, 'y'                 ; Check if the input is lowercase 'y'.
    JE match_Y_b                  ; If yes, jump to `match_Y`.
    
    CMP AL, 'n'                 ; Check if the input is lowercase 'n'.
    JE match_N_b                  ; If yes, jump to `match_N`.

    MOV AH, 09H
    LEA DX, newline_b            ; Print a newline for better output formatting.
    INT 21H
    
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 19       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
    MOV AH, 09H
    LEA DX, invalidInput_b       ; Display an error message indicating invalid input.
    INT 21H
    
    JMP again1_b                 ; Loop back to prompt the user for input again.

;match_Y: (multidefinition)
match_Y_b:
    MOV AH, 09H
    LEA DX, newline_b            ; Print a newline for formatting.
    INT 21H
    
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 21       ; Row 15 (move to the 15th row)
    mov dl, 16        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
    MOV AH, 09H
    LEA DX, validInput_b         ; Print a message acknowledging valid input.
    INT 21H
    
    MOV isAgain_b, AL            ; Store the input in `isAgain_b` for further use.
    
    RET                          ; Return to the calling procedure.

	
;match_N: (multidefinition)
match_N_b:
    MOV AH, 09H
    LEA DX, newline_b            ; Print a newline for formatting.
    INT 21H
  
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 17       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
    MOV AH, 09H
    LEA DX, validInput_b         ; Print a message acknowledging valid input.
    INT 21H
    
    MOV isAgain_b, AL            ; Store the input in `isAgain_b` for further use.
    
    RET                          ; Return to the calling procedure.
input_validateConfirmation ENDP

writeArrayBorrow PROC
    CALL readFile_borrow              ; Reads the file content and stores it in buffer2_b.
    MOV SI, OFFSET arrBook_borrow_b   ; Set SI to point to the book borrow array.
    MOV BX, 0                         ; Initialize BX (can be used for counting or other purposes).
    MOV DI, OFFSET buffer2_b           ; Set DI to point to the start of the file buffer.


loop_2_b:
    MOV DL, '$'                       ; Check if the current character is the end marker (`$`).
    CMP [DI], DL
    JE end_loop                       ; If `$` is found, exit the loop.
    
    MOV DL, 'B'                       ; Look for the start of a book ID (character 'B').
    CMP [DI], DL
    JE match6_b                       ; If 'B' is found, jump to the code that handles the book ID.

    INC DI                            ; Otherwise, move to the next character in the buffer.
    JMP loop_2_b                      ; Repeat the loop.

	
match6_b:
    MOV CX, 4                         ; Set the loop counter to 4 (since book IDs are 4 characters long, e.g., `B001`).
loop_3_b:
    MOV AL, [DI]                      ; Load the current character from the buffer.
    MOV [SI], AL                      ; Store it into the destination array.

    INC SI                            ; Move to the next position in the destination array.
    INC DI                            ; Move to the next character in the buffer.
    LOOP loop_3_b                     ; Repeat this loop 4 times to copy the full book ID.

    JMP loop_2_b                      ; After copying a book ID, return to the main loop to search for the next one.

end_loop:
    XOR DI, DI                        ; Clear the DI register.
    XOR SI, SI                        ; Clear the SI register.
    RET                               ; Return from the procedure.


writeArrayBorrow ENDP
borrow_book PROC

start_loop2_b:
	; Call procedures to match book ID, write to the borrow array, and input the book ID
	CALL match_bookID
	CALL writeArrayBorrow
	CALL bookID
	
	MOV SI,OFFSET arrBook_borrow_b
	MOV BX,0
	MOV DI,0
	
loop_10:

    ; Check if four successful matches (of book IDs) have occurred
    CMP BX, 4                        ; If BX == 4, all 4 book IDs matched
    JE successful_compare            ; Jump to success if 4 matches are found
	
    ; Check if the end of the borrow book array is reached (marked by '$')
    MOV DL, '$'
    CMP [SI], DL                     ; If the current book entry is '$', the loop ends
    JE end_loop_10                   ; Jump to end of loop if end of the array is reached

	; Compare the next character of the input book ID with the current array book ID
    MOV AL, result_input_book[DI]    ; Load the current character of the input book ID
    CMP [SI], AL                     ; Compare the input character with the array book character
    JE match7                        ; If they match, continue to the next character

    ; If DI (input index) is less than 4, reset and continue comparison
    CMP DI, 4                        ; If DI < 4, proceed to reset DI and BX
    JL set_zero3                     ; Jump to set_zero3 to reset DI and BX
    
    ; Move to the next characters in both the input and borrow book arrays
    INC DI                           ; Increment DI to the next character in input book ID
    INC SI                           ; Increment SI to the next character in array
    JMP loop_10                      ; Continue loop
	
set_zero3:
    ; Reset DI and BX, and continue the loop
    MOV DI, 0                        ; Reset DI (start from the first character of input again)
    MOV BX, 0                        ; Reset BX (match count)
    INC SI                           ; Move to the next character in array
    JMP loop_10                      ; Continue loop
	
	;The book has been borrow and return the message the book is unavailable
successful_compare:
	MOV AH,09H
	LEA DX,newline_b
	INT 21H
	
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 13       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
	int 10h          ; Call BIOS to set the cursor position
	
	XOR SI,SI
	XOR DI,DI
	MOV DI,OFFSET result_input_book
	LEA SI,is_bookBorrow_b+18
	
	MOV CX,4
loop20_b:
	MOV AL,[DI]
	MOV [SI],AL
	INC SI
	INC DI
	LOOP loop20_b
	
	MOV AH,09H
	LEA DX,is_bookBorrow_b
	INT 21H
	
	; Restart the loop to handle another book
	XOR SI,SI
	XOR DI,DI
    JMP start_loop2_b                ; Go back to the start of the loop
	
match7:
    ; If the current book ID character matches, increment BX (match count)
    INC BX                           ; Increase the match count (BX)
    INC SI                           ; Move to the next character in the array
    INC DI                           ; Move to the next character in the input
    JMP loop_10                      ; Continue comparison
	
	; End of the book array reached, print successful borrow message
end_loop_10:
	MOV AH,09H
	LEA DX,newline_b
	INT 21H
	
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 13       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
	int 10h          ; Call BIOS to set the cursor position
	
	MOV AH,09H
	LEA DX,succesful_borrow_b
	INT 21H
	
    ; Reset SI and DI for any future operations
    XOR SI, SI                       ; Clear SI
    XOR DI, DI                       ; Clear DI
	
	; End the procedure and return control to the caller
    RET                              ; Return from the procedure
	
borrow_book ENDP
borrow_book1 PROC 
	
start_LOOP3_b:
    CALL writeArrayBorrow         ; Writes the array of borrowed book IDs.
    CALL match_bookID1            ; Matches the book ID input by the user.
    CALL bookID1                  ; Another function related to book ID handling.
    MOV SI, OFFSET arrBook_borrow_b ; Set SI to the start of the book borrow array.
    MOV DI, 0                     ; Initialize DI to 0 (for indexing input).
    MOV BX, 0                     ; BX is used as a comparison counter.


loop_12:
    CMP BX, 4                     ; If BX == 4, we've matched a full book ID.
    JE successful_compare1         ; Jump to success if a match is found.
    
    MOV DL, '$'                    ; Check if the end of the book IDs in `arrBook_borrow_b` is reached.
    CMP [SI], DL
    JE end_loop_12                 ; Exit the loop if '$' is encountered.
    
    MOV AL, result_input_book1[DI] ; Get the current character from the input.
    CMP [SI], AL                   ; Compare the input with the book array.
    JE match8                      ; If they match, increment counters.
    
    CMP DI, 4                      ; Check if the input index has exceeded the length.
    JL set_zero4                   ; Reset if input length exceeds 4.
    
    INC DI                         ; Move to the next input character.
    INC SI                         ; Move to the next book array character.
    JMP loop_12                    ; Continue the loop.

	
set_zero4:
	MOV DI,0
	MOV BX,0
	INC SI
	JMP loop_12
	
successful_compare1:
    MOV AH, 09H
    LEA DX, newline_b              ; Print a newline for formatting.
    INT 21H
    
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 16       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
	int 10h          ; Call BIOS to set the cursor position
	
	XOR SI,SI
	XOR DI,DI
	MOV DI,OFFSET result_input_book1
	LEA SI,is_bookBorrow_b+18
	
	MOV CX,4
loop21_b:
	MOV AL,[DI]
	MOV [SI],AL
	INC SI
	INC DI
	LOOP loop21_b
	
    MOV AH, 09H
    LEA DX, is_bookBorrow_b        ; Print a success message.
    INT 21H
    
    MOV AH, 09H
    LEA DX, newline_b              ; Another newline.
    INT 21H
    JMP start_LOOP3_b              ; Loop back to the start.

	
match8:
    INC BX                         ; Increment match counter (BX).
    INC SI                         ; Move to the next character in `arrBook_borrow_b`.
    INC DI                         ; Move to the next character in `result_input_book1`.
    JMP loop_12                    ; Continue the comparison loop.

	
end_loop_12:
    XOR SI, SI
    XOR DI, DI
    XOR BX, BX
    MOV DI, OFFSET result_input_book1 ; Reset DI to the input buffer.
    MOV SI, OFFSET result_input_book  ; Reset SI to the book array.

	
	
loop_13:
    CMP BX, 4                     ; If BX == 4, the book IDs match.
    JE again_input                 ; Prompt for a repeat entry if matched.
    
    MOV AL, '$'                    ; Check for the end of the input array.
    CMP [SI], AL
    JE end2_b                      ; If end is reached, exit.
    
    MOV AL, [SI]
    CMP AL, [DI]                   ; Compare input characters with book array.
    JE match_same                  ; If they match, continue.
    
    INC SI                         ; Move to the next character.
    INC DI
    JMP loop_13                    ; Continue the loop.

	
again_input:
    mov ah, 02h      ; Function: Set cursor position
    mov dh, 16       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position

    MOV AH, 09H
    LEA DX, msg_repeat_b           ; Prompt to repeat the input.
    INT 21H
    JMP start_LOOP3_b              ; Go back to the start of the process.

match_same:
	INC SI
	INC DI
	INC BX
	JMP loop_13

end2_b:
    MOV AH, 09H
    LEA DX, newline_b              ; Print a newline for formatting.
    INT 21H
	
 	mov ah, 02h      ; Function: Set cursor position
    mov dh, 20       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position   
	
    MOV AH, 09H
    LEA DX, succesful_borrow_b     ; Print a successful borrowing message.
    INT 21H
    XOR SI, SI
    XOR DI, DI                     ; Clear pointers before returning.
    RET
borrow_book1 ENDP
borrow_function PROC

	;Display Welcome msg
	CALL Print_header
	
	; Move the cursor to row 15, column 5 for separator
    mov ah, 02h      ; Function: Set cursor position
    mov dh, 4       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	;Display ID
	MOV AH,09H
	LEA DX,showborrowID_b
	INT 21H
	
	CALL generateID
	
	MOV AH,09H
	LEA DX,newline_b
	INT 21H	

    mov ah, 02h      ; Function: Set cursor position
    mov dh, 5       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position	
	;Display Date
	MOV AH,09H
	LEA DX,borrowDate_b
	INT 21H
	
	CALL getDate
	
	XOR SI,SI
	
	MOV AH,09H
	LEA DX,newline_b
	INT 21H	
	;Display Student ID
	
    mov ah, 02h      ; Function: Set cursor position
    mov dh, 6       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	CALL match_studID
	
	MOV AH,09H
	LEA DX,newline_b
	INT 21H
	;Enter the Quantity
	
	CALL validateQty
	MOV BL,inputQty_b

	;Enter the Book ID	
choice_qty:
	CMP BL,'1'
	JE one_book
	
	CMP BL,'2'
	JE two_book
	
	JMP choice_qty
	
one_book:
	CALL borrow_book

	CALL input_validateConfirmation
	MOV AL,isAgain_b
	
	CMP AL,'Y'
	JE write_borrow
	
	CMP AL,'y'
	JE write_borrow

	JMP end_borrow
	
two_book:
	
	CALL borrow_book
	
	MOV AH,09H
	LEA DX,newline_b
	INT 21H
	
	CALL borrow_book1
	
	CALL input_validateConfirmation
	MOV AL,isAgain_b
	
	CMP AL,'Y'
	JE write_borrow2
	
	CMP AL,'y'
	JE write_borrow2	

	JMP end_borrow

	
write_borrow:
	CALL remove_dollar
	CALL first_writeFile
	
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 21       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	MOV AH,09H
	LEA DX,thank_you_b
	INT 21H
	RET
	
write_borrow2:

	CALL remove_dollar
	CALL second_writeFile

	mov ah, 02h      ; Function: Set cursor position
    mov dh, 21       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	MOV AH,09H
	LEA DX,thank_you_b
	INT 21H
	
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 22       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	MOV AH,09H
	LEA DX,separator1_b
	INT 21H	
	
	RET

end_borrow:
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 21       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	MOV AH,09H
	LEA DX,thank_you_cancel_b
	INT 21H
	
	mov ah, 02h      ; Function: Set cursor position
    mov dh, 22       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	MOV AH,09H
	LEA DX,separator1_b
	INT 21H	
	RET
borrow_function ENDP
readFile_borrow PROC
    MOV AH, 3Dh                    ; Function 3Dh: Open file
    MOV AL, 0                      ; AL = 0 (read-only mode)
    LEA DX,filename_b                ; DS:DX points to the filename
    INT 21h
    JC FILE_ERROR_b                  ; If CF is set, jump to error handler
    MOV filehandle_b, AX             ; Store file handle in AX

    ; Read the file
    MOV AH, 3Fh                    ; Function 3Fh: Read from file
    MOV BX, filehandle_b             ; BX = file handle
    LEA DX, buffer2_b                 ; DS:DX points to the buffer
    MOV CX, 400                    ; CX = number of bytes to read (200 bytes)
    INT 21h
    JC FILE_ERROR_b                  ; If CF is set, jump to error handler
    MOV bytesRead_b, AX              ; AX contains the number of bytes read
	
    MOV AH, 3Eh                    ; Function 3Eh: Close file
    MOV BX, filehandle_b             ; BX = file handle
    INT 21h
	RET
	
	FILE_ERROR_b:
    ; Display error message
    MOV AH, 09h
    LEA DX, errorMsg_b
    INT 21h
    JMP exit_program_b               ; Jump to exit after error message
	
exit_program_b:
    MOV AX, 4C00h                  ; Exit with return code 0
    INT 21h
    RET
readFile_borrow ENDP
countLine_borrow PROC
	CALL readFile_borrow
    ; Initialize SI and BX
    LEA SI, buffer2_b
    XOR BX, BX                     ; BX will store the line count
L1_b:
    MOV AL, [SI]                   ; Load the next character into AL
    CMP AL, '$'                      ; Check for end of string (buffer)
    JE done_b                        ; If end, jump to done_b
    CMP AL, 0Ah                    ; Check for newline character (LF)
    JE nextLine1_b                    ; If newline, count the line
    INC SI                         ; Move to the next character
    JMP L1_b                         ; Repeat the loop

nextLine1_b:
    INC BX                         ; Increment line count
    INC SI                         ; Move to the next character
    JMP L1_b                         ; Continue the loop

done_b:
    MOV count_line_borrow_b, BL              ; Store the line count in `count`
	XOR SI,SI
	RET
countLine_borrow ENDP


;Add record
remove_dollar PROC
	CALL readFile_borrow
    ; Process buffer to remove '$' characters
    mov si, offset buffer2_b
    mov di, offset new_buffer_b
    mov cx, bytesRead_b

process_loop_b:
    mov al, [si]               ; Load byte from buffer
    cmp al, '$'                ; Compare with '$'
    je skip_char_b             ; If '$', skip writing to buffer1
    mov [di], al               ; Otherwise, write byte to buffer1
    inc di
	
skip_char_b:
    inc si
    loop process_loop_b

	
    ; Determine the length of the modified buffer
    mov ax, di
    sub ax, offset new_buffer_b
    mov bytesWritten_b, ax

    ; Open the file for writing
    mov ah, 3Ch                ; Function 3Ch: Create file
    mov al, 1                  ; AL = 0 (normal file)
    lea dx, filename_b         ; DS:DX points to the filename
    int 21h
    mov filehandle_b, ax       ; Store file handle in filehandle2

    ; Write the modified data to the file
    mov ah, 40h                ; Function 40h: Write to file
    mov bx, filehandle_b       ; BX = file handle
    lea dx, new_buffer_b       ; DS:DX points to the modified buffer
    mov cx, bytesWritten_b     ; CX = number of bytes to write
    int 21h
    
    ; Close the file
    mov ah, 3Eh                ; Function 3Eh: Close file
    mov bx, filehandle_b       ; BX = file handle
    int 21h
	
	RET
remove_dollar ENDP
first_writeFile PROC

    mov ah, 3Dh                      ; DOS service - Open file
    mov al, 1                     ; Mode: Write access only
    lea dx, filename_b                  ; Point to file name
    int 21h                           ; DOS interrupt
    mov filehandle2_b, ax                ; Store the file handle

    ; Step 2: Move the file pointer to the end of the file
    mov ah, 42h                      ; DOS service - Move file pointer
    mov al, 02h                      ; Move pointer relative to the end of file
    xor cx, cx                       ; Set CX:DX to 0 to move 0 bytes (just go to end)
    xor dx, dx
    mov bx, filehandle2_b                ; File handle
    int 21h                           ; DOS interrupt

	MOV SI,OFFSET writeData_b
	MOV DI,OFFSET storeborrowID_b
	
	MOV CX,5
loop1_b2_b:
	MOV AL,[DI]
	MOV [SI],AL
	INC DI
	INC SI
	LOOP loop1_b2_b
	
	XOR DI,DI
	MOV DI,OFFSET storeDate_b
	MOV CX,9
loop1_b3_b:
	MOV AL,[DI]
	MOV [SI],AL
	INC DI
	INC SI
	LOOP loop1_b3_b
	
	XOR DI,DI
	MOV DI,OFFSET storestudentID_b

	MOV CX,5
loop1_b4_b:	
	MOV AL,[DI]
	MOV [SI],AL
	INC DI
	INC SI
	LOOP loop1_b4_b
	
	XOR DI,DI
	MOV DI,OFFSET result_input_book
	
	MOV CX,4
loop1_b5_b:
	MOV AL,[DI]
	MOV [SI],AL
	INC DI
	INC SI
	LOOP loop1_b5_b
	
	MOV AL,0DH
	MOV [SI],AL
	
	INC SI
	MOV AL,0Ah
	MOV [SI],AL
	
	INC SI
	MOV AL,'$'
	MOV [SI],AL

    mov ah, 40h                       ; DOS service - Write to file
    mov bx, filehandle2_b                ; File handle
    lea dx, writeData_b                 ; Address of data to write
    mov cx,26                         ; Number of bytes to write (length of writeData_b)
    int 21h                           ; DOS interrupt

    ; Step 4: Close the file
    mov ah, 3Eh                       ; DOS service - Close file
    mov bx, filehandle2_b                ; File handle
    int 21h                           ; DOS interrupt

	mov ah, 02h      ; Function: Set cursor position
    mov dh, 20       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	MOV AH,09H
	LEA DX,writeData_b
	INT 21H

	mov ah, 02h      ; Function: Set cursor position
    mov dh, 21       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position	
	
	MOV AH,09H
	LEA DX,successful_write_file_b
	INT 21H
    ; Program successfully ends
	RET

first_writeFile ENDP
second_writeFile PROC

    mov ah, 3Dh                     ; DOS service - Open file
    mov al, 1                     	; Mode: Write access only
    lea dx, filename_b              ; Point to file name
    int 21h                         ; DOS interrupt
   
    mov filehandle2_b, ax           ; Store the file handle

    ; Step 2: Move the file pointer to the end of the file
    mov ah, 42h                      ; DOS service - Move file pointer
    mov al, 02h                      ; Move pointer relative to the end of file
    xor cx, cx                       ; Set CX:DX to 0 to move 0 bytes (just go to end)
    xor dx, dx
    mov bx, filehandle2_b            ; File handle
    int 21h                          ; DOS interrupt
   
   
	XOR SI,SI
	MOV SI,OFFSET writeData_b		 ; Point to the buffer where data will be written
	MOV DI,OFFSET storeborrowID_b

	MOV CX,5
loop_write_2:
	MOV AL,[DI]
	MOV [SI],AL
	
	INC SI
	INC DI
	LOOP loop_write_2
	
	XOR DI,DI
	MOV DI,OFFSET storeDate_b	
	
	MOV CX,9
loop_write_1:
	MOV AL,[DI]
	MOV [SI],AL
	
	INC SI
	INC DI
	LOOP loop_write_1


	XOR DI,DI
	MOV DI,OFFSET storestudentID_b
	
	MOV CX,5
loop_write_3:
	MOV AL,[DI]
	MOV [SI],AL
	
	INC SI
	INC DI
	LOOP loop_write_3
	
	XOR DI,DI
	MOV DI,OFFSET result_input_book
	
	MOV CX,4
loop_write_5:
	MOV AL,[DI]
	MOV [SI],AL
	
	INC SI
	INC DI
	LOOP loop_write_5
	
	MOV BYTE PTR [SI],'|'
	INC SI	
	
	XOR DI,DI
	MOV DI,OFFSET result_input_book1

	MOV CX,4
loop_write_6:
	MOV AL,[DI]
	MOV [SI],AL
	
	INC SI
	INC DI
	LOOP loop_write_6
	
	MOV AL,0DH
	MOV [SI],AL
	
	INC SI
	MOV AL,0Ah
	MOV [SI],AL
	
	INC SI
	MOV AL,'$'
	MOV [SI],AL

   ; Step 3: Write data to the file (append)
    mov ah, 40h                       ; DOS service - Write to file
    mov bx, filehandle2_b             ; File handle
    lea dx, writeData_b               ; Address of data to write
    mov cx, 31                        ; Number of bytes to write (length of writeData_b)
    int 21h                           ; DOS interrupt
	
    ; Step 4: Close the file
    mov ah, 3Eh                       ; DOS service - Close file
    mov bx, filehandle2_b             ; File handle
    int 21h                           ; DOS interrupt

	mov ah, 02h      ; Function: Set cursor position
    mov dh, 17       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
	
	MOV AH,09H
	LEA DX,writeData_b
	INT 21H
	
	RET
second_writeFile ENDP

Print_header PROC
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
    mov dx, offset separator_b     ; Load the separator string into DX
    call PrintString_b               ; Print the string


    ; Move the cursor to row 0, column 5
    mov ah, 02h      ; Function: Set cursor position
    mov dh, 2        ; Row 0 (first row)
    mov dl, 15        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
    
	mov dx, offset msg_welcome_b  ; Point to the welcome message
	call PrintString_b
    ; Move the cursor to row 15, column 5 for separator
    mov ah, 02h      ; Function: Set cursor position
    mov dh, 3       ; Row 15 (move to the 15th row)
    mov dl, 14        ; Column 5 (cursor moves 5 spaces to the right)
    mov bh, 0        ; Page number (active page)
    int 10h          ; Call BIOS to set the cursor position
    
    ; Print the separator
    mov dx, offset separator_b     ; Load the separator string into DX
    call PrintString_b   
	RET
Print_header ENDP
PrintString_b proc
    ; Prints the string pointed by DX
    mov ah, 09h
    int 21h
    ret
PrintString_b endp