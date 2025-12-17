.DATA

	;===================================;
	;==== Validation check messages ====;
	;===================================;
	A_DISP_INVALID_NAME DB "Your name only can have character and space. Please enter again. $"
	A_DISP_INVALID_PASSWORD DB "Your password must contains at least one uppercase, lowercase, digit and symbol. Please enter again. $"
	A_DISP_INVALID_TEL DB "Your telephone number is invalid. Please enter again. $"
	A_DISP_INVALID_EMAIL DB "Your email must includes ""@"". Please enter again. $"
	A_DISP_INVALID_GENDER DB "You only can enter 'M' for Male and 'F' for Female. Please enter again. $"

	;===================================;
	;========== Sign Up Input ==========;
	;===================================;
	A_countIsDigit DB 0 
    A_countIsUpperCase DB 0
    A_countIsLowerCase DB 0
    A_countIsSpecialCharacter DB 0
	A_numOfAtSign DB 0

	A_VALIDATE_LOGIN DB 0
	A_VALIDATE_PW DB 0
	A_VALIDATE_ID DB 0

.CODE


;=========================================;
;------- Password Validation Check -------;
;=========================================;
A_VALIDATION_PASSWORD PROC 

	A_enterPwAgain:
    MOV A_countIsDigit, 0
    MOV A_countIsUpperCase, 0
    MOV A_countIsLowerCase, 0
    MOV A_countIsSpecialCharacter, 0

    
    LEA SI, A_INPUT_PASSWORD+2 ; Load password from input
    MOV CL, A_ACT_STAFF_PASSWORD ; Password length(Actual number)

    ; Check if length is < 8 or > 20
    CMP CL, 8
    JL A_INVALID_PSW    ; If less than 8, jump to invalid_password
    CMP CL, 20
    JG A_INVALID_PSW  ; If more than 20, jump to invalid_password

	JMP A_checkPwFormat

A_checkPwFormat:
    MOV AL, [SI]

	; Check whether is space or not, if yes then jump to invalid	
    A_CHECK_SPACE:
        CMP AL," "
        JE A_INVALID_PSW

	; first compare if more than 9, then jump to check upper
	; second compare if more than 0, then isDigit increase 1
    A_CHECK_DIGIT:
        CMP AL,'9'
        JG A_CHECK_UPPER
        CMP AL,'0'
        JGE A_INC_IS_DIGIT

	; first compare if larger than Z, then jump to check lower
	; second compare if larger than A, then isUpper increase 1
    A_CHECK_UPPER:
        CMP AL,'Z'
        JG A_CHECK_LOWER
        CMP AL,'A'
        JGE A_INC_IS_UPPER

	; first compare if larger than Z, then jump to check lower
	; second compare if larger than A, then isUpper increase 1
    A_CHECK_LOWER:
        CMP AL,'z'
        JG A_INC_IS_SPECIAL_CHAR
        CMP AL,'a'
        JGE A_INC_IS_LOWER
		; if neither of them, then isSpecialCharacter increase 1
        JMP A_INC_IS_SPECIAL_CHAR


    A_INVALID_PSW:
		; Display invalid message 
        MOV AH,09H
        LEA DX,A_DISP_INVALID_PASSWORD
        INT 21H

		CALL NEW_LINE

		; Prompt to enter again
		MOV AH,09H
		LEA DX,A_DISP_PASSWORD
		INT 21H
		
		;Input password (String)
		MOV AH,0AH
		LEA DX,A_INPUT_PASSWORD
		INT 21H
        
		; Jump back to start of validation
		JMP A_enterPwAgain

	
    A_INC_IS_DIGIT:
        INC A_countIsDigit
        JMP A_NEXT_CHAR

    A_INC_IS_UPPER:
        INC A_countIsUpperCase
        JMP A_NEXT_CHAR

    A_INC_IS_LOWER:
        INC A_countIsLowerCase
        JMP A_NEXT_CHAR
    
    A_INC_IS_SPECIAL_CHAR:
        INC A_countIsSpecialCharacter


    A_NEXT_CHAR:
        INC SI

	LOOP A_checkPwFormat

; After finish loop then come to final check
A_FINAL_CHECK:
    ; All 4 conditons need to be met (at least 1 for each), if not jump to invalid
    CMP A_countIsDigit,0
    JE A_INVALID_PSW
    CMP A_countIsUpperCase,0
    JE A_INVALID_PSW
    CMP A_countIsLowerCase,0
    JE A_INVALID_PSW
    CMP A_countIsSpecialCharacter,0
    JE A_INVALID_PSW

    RET
    
A_VALIDATION_PASSWORD ENDP

;=========================================;
;--------- Name Validation Check ---------;
;=========================================;
A_VALIDATION_NAME PROC
    A_enterNameAgain:
	MOV AL,DL
    LEA SI,A_INPUT_STAFF_NAME+2		; Start of the string
    MOV CL,[A_INPUT_STAFF_NAME+1]   ; Actual number
	
	JMP A_check_next_char                  


A_check_next_char:
 
	
	CMP CL,0						; Check if it's the end of the string (null terminator)
	JE A_name_valid

	MOV AL,[SI]

	CMP AL,'$'  			   		; Check if the character is a $
	JE A_name_valid
	
    CMP AL, 20H						; Compare is sapce or not 
    JE A_continue_loop    	 	    ; If it's a space, continue to the next character

    CMP AL, 'A'						; Check if the character is an uppercase letter (A-Z)
    JL A_name_invalid        		; If below 'A', jump to name_invalid
    CMP AL, 'Z'
    JLE A_continue_loop     		; If between 'A' and 'Z', continue to the next character

    
    CMP AL, 'a'						; Check if the character is a lowercase letter (a-z)
    JL A_name_invalid        	 	; If below 'a', jump to name_invalid
    CMP AL, 'z'
    JLE A_continue_loop	   		    ; If between 'a' and 'z', continue to the next character
	INC SI	
    
    JMP A_name_invalid				; If none of the conditions are met, it is invalid



A_continue_loop:
	DEC CL
	INC SI
	JMP A_check_next_char	        ; continue loop until CL = 0 then jump to A_name_valid

A_name_valid: 
    MOV AX,1               	        ; Return 1 to indicate success
    RET
	

A_name_invalid:
	;MOV AX,0               
    MOV AH, 09H						; Display invalid message
    LEA DX, A_DISP_INVALID_NAME	    
    INT 21H               		    
    
    CALL NEW_LINE

	MOV AH,09H						; Prompt user to enter again
	LEA DX,A_DISP_NAME				
	INT 21H
		
	MOV AH,0AH
	LEA DX,A_INPUT_STAFF_NAME		; Input
	INT 21H
	JMP A_enterNameAgain			; Jump back to start of validation
	
A_FIN:
	RET
A_VALIDATION_NAME ENDP

;=========================================;
;------ Telephone Validation Check -------;
;=========================================;
A_VALIDATION_TEL PROC
A_COMPARE_LENGTH:
	
	CMP A_ACT_STAFF_TEL, 10			; Compare the actual number whether = 10 or not
	JE A_VALIDATE_TEL
	
	CMP A_ACT_STAFF_TEL,11			; Compare the actual number whether = 11 or not
	JE A_VALIDATE_TEL
	
	JMP A_INVALID_TEL				; If not then print invalid message
	
A_VALIDATE_TEL:
	
	MOV AL,'0'						; First digit must be 0
	CMP A_STAFF_TEL[0],AL
	JNE A_INVALID_TEL
	
	MOV AL,'1'						; Second digit must be 1
	CMP A_STAFF_TEL[1],AL
	JNE A_INVALID_TEL
									; check 3rd digit 
	MOV AL,'1'						; If 3rd digit is 1 then jump to phone11
	CMP A_STAFF_TEL[2],AL
	JE A_phone_11
	
	MOV AL,'5'						; If 3rd digit is 5 then jump to phone11
	CMP A_STAFF_TEL[2],AL
	JE A_phone_11
	
	MOV AL,'0'						; If 3rd digit is <0  then jump to invalid
	CMP A_STAFF_TEL[2],AL
	JL A_INVALID_TEL
	
	MOV AL,'9'
	CMP A_STAFF_TEL[2],AL			; If 3rd digit < 9 then jump to phone10
	JL A_phone_10

	JMP A_INVALID_TEL				; If not met any condition then jump to invalid

A_INVALID_TEL:	
	MOV AH,09H
	LEA DX,A_DISP_INVALID_TEL 		; Display invalid message
	INT 21H

	CALL NEW_LINE
	JMP A_enterPhoneAgain			; Jump to enter again	


A_phone_10:
	MOV SI, 0
	MOV CX, 10
A_loop_phone1:						; Loop 10 times to ensure all the input is digit
	CMP A_STAFF_TEL[SI], '0'
	JL A_INVALID_TEL

	CMP A_STAFF_TEL[SI], '9'
	JA A_INVALID_TEL

	INC SI
	LOOP A_loop_phone1

	JMP A_VALID_PHONE				; Jump to end this validation
	
A_phone_11:
	MOV SI, 0
	MOV CX, 11
A_loop_phone:						; Loop 11 times to ensure all the input is digit
	CMP A_STAFF_TEL[SI], '0'
	JL A_INVALID_TEL
	
	CMP A_STAFF_TEL[SI], '9'
	JA A_INVALID_TEL
	
	INC SI
	LOOP A_loop_phone

	JMP A_VALID_PHONE				; Jump to end this validation

A_enterPhoneAgain:
	;Tel Number
	MOV AH,09H
	LEA DX,A_DISP_TEL				; Prompt to enter again
	INT 21H
	
	MOV AH,0AH
	LEA DX,A_INPUT_STAFF_TEL		; Input again
	INT 21H

	JMP A_COMPARE_LENGTH			; Jump back to start of validation

A_VALID_PHONE:						; If valid then just return
	RET
A_VALIDATION_TEL ENDP

;=========================================;
;--------- Email Validation Check --------;
;=========================================;
A_VALIDATION_EMAIL PROC
	A_enterEmailAgain:
	MOV CL,A_ACT_STAFF_EMAIL					; Actual number
	LEA SI,A_INPUT_STAFF_EMAIL+2			; Start of string
	MOV AL,[SI]
	
	
	MOV BYTE PTR A_numOfAtSign,0			;Reset numOfSign counter
	JMP A_loop_email
	
A_loop_email:
	MOV AL,[SI]
	
	; After looping all char if CL reaches 0, jmp to check whether contain only one @
	CMP CL,0
	JE A_check_overall_email
	
	CMP AL,'.'								; check is ('.') then continue loop
	JE A_next_step
	
	CMP AL,'-'								; check is ('-') then continue loop
	JE A_next_step
	
	CMP AL,'0'								; check whether at the range(0-9)
	JL A_check_invalid_email
	CMP AL,'9'
	JLE A_next_step
	
	CMP AL,'@'								; if '@', jump to check_one_@ to INCREASE 1
	JE A_check_one_@
	
	CMP AL,'A'								; check whether at the range (A-Z)
	JL A_check_invalid_email
	CMP AL,'Z'
	JLE A_next_step
	
	CMP AL,'a'								; check whether at the range (a-z)
	JL A_check_invalid_email
	CMP AL,'z'
	JLE A_next_step
	
	JMP A_check_invalid_email
	
A_next_step:
	INC SI 
	DEC CL
	JMP A_loop_email
	
A_check_one_@:
	
	; Ensure that '@' is not the First or last character
	LEA BX, A_INPUT_STAFF_EMAIL + 2 		; Load the address of the first character of the email into BX
	MOV AL, [BX]                   			; Load the first character into AL
	CMP AL, '@'                    			; Compare the first character with '@'
	JE A_check_invalid_email         		; If equal, jump to invalid email 
	
    CMP AL, 1                				; Check if '@' is the last character
    JE A_check_invalid_email
	
	
	MOV BL, A_numOfAtSign					; Increment of numOfSign
	INC BL
	MOV A_numOfAtSign, BL

	INC SI
	DEC CL
	JMP A_loop_email
	
A_check_overall_email:
	
	MOV BH,A_numOfAtSign  					
	CMP BH,1								; Ensure '@' can exist one only
	JE A_check_valid_email

A_check_invalid_email:

	MOV AH,09H
	LEA DX,A_DISP_INVALID_EMAIL				; Display invalid message
	INT 21H
	MOV AX,0
	
	CALL NEW_LINE
	
	MOV AH,09H
	LEA DX,A_DISP_EMAIL						; Prompt to enter again.
	INT 21H

	MOV AH,0AH
	LEA DX,A_INPUT_STAFF_EMAIL				; Input again
	INT 21H

	JMP A_enterEmailAgain					; Jump back to start of validation 
	
A_check_valid_email:						; If valid then return
	MOV AX,1
	
RET

A_VALIDATION_EMAIL ENDP

;=========================================;
;--------- Gender Validation Check -------;
;=========================================;
A_VALIDATION_GENDER PROC
	A_enterGenderAgain:

	CMP A_STAFF_GENDER[0],'M'				; check is 'M' or 'm' represent male.
	JE A_check_valid_gender
	
	CMP A_STAFF_GENDER[0],'m'
	JE A_check_valid_gender_lowercase		; jump to convert to uppercase
	
	CMP A_STAFF_GENDER[0],'F'				; check is 'F' or 'f' represent female.
	JE A_check_valid_gender
	
	CMP A_STAFF_GENDER[0],'f'
	JE A_check_valid_gender_lowercase		; jump to convert to uppercase

	JMP A_check_invalid_gender				; if not met any condition then invalid
	

A_check_invalid_gender:
	MOV AH,09H
	LEA DX,A_DISP_INVALID_GENDER			; Display invalid message
	INT 21H

	CALL NEW_LINE
	
	MOV AH,09H
	LEA DX,A_DISP_GENDER					; Prompt to enter again
	INT 21H

	MOV AH,0AH
	LEA DX,A_INPUT_STAFF_GENDER				; Input again
	INT 21H

	JMP A_enterGenderAgain					; Jump back to start of validation
	
	
A_check_valid_gender:
	RET

A_check_valid_gender_lowercase:				; Here is to ensure all the input is in UPPERCASE to store in file
	MOV AL, A_STAFF_GENDER[0]
	SUB AL, 20H								; From lower char to upper char is subtract 20H
	MOV A_STAFF_GENDER[0], AL

	MOV AH, 02H
	MOV DL, A_STAFF_GENDER[0]				; Diplay character
	INT 21H

	RET

A_VALIDATION_GENDER ENDP

;=========================================;
;-------------- User ID Check ------------;
;=========================================;
A_CHECK_USER_ID PROC
    MOV  A_VALIDATE_ID, 0
    MOV  DI, 0

A_READ_USERID_LOOP:   
    MOV  BL, [SI]					; SI is my input Buffer (which is the details is in my file)
    CMP  A_STAFF_ID[DI], BL			; Then compare input and input buffer
    JNE  A_FAIL_CMP_ID				; If not equal, jump to fail cmp id

    INC  SI							; If yes increase SI & DI
    INC  DI

    MOV  BL, [SI]					; Read until reach delimter '|' means success
    CMP  BL, "|"                  	
    JE   A_SUCCESS_CMP_ID

    JMP  A_READ_USERID_LOOP			; If haven't reach, then keep looping

A_SUCCESS_CMP_ID:     
    MOV  A_VALIDATE_ID, 1			; = 1 means success
    INC  SI							; increase SI to next char
    RET

A_FAIL_CMP_ID:        
    MOV  A_VALIDATE_ID, 0			; = 0 means fail 
    RET
A_CHECK_USER_ID ENDP

;=========================================;
;-------------- User PW Check ------------;
;=========================================;
A_CHECK_USER_PW PROC
    MOV  A_VALIDATE_PW, 0
    MOV  DI, 0

A_READ_USER_PW_LOOP:   
    MOV  BL, [SI]					; SI is my input Buffer (which is the details is in my file)
    CMP  A_STAFF_PASSWORD[DI], BL	; Then compare input and input buffer
    JNE  A_FAIL_CMP_PW				; If not equal, jump to fail cmp pw

    INC  SI							; If yes increase SI & DI
    INC  DI

    MOV  BL, [SI]					; Read until reach delimter '|' means success
    CMP  BL, "|"                  
    JE   A_SUCCESS_CMP_PW

    JMP  A_READ_USER_PW_LOOP		; If haven't reach, then keep looping

A_SUCCESS_CMP_PW:     
    MOV  A_VALIDATE_PW, 1			; = 1 means success
    INC  SI							; increase SI to next char
    RET

A_FAIL_CMP_PW:        
    MOV  A_VALIDATE_PW, 0			; = 0 means fail 
    RET
A_CHECK_USER_PW ENDP

;=========================================;
;----------- User ID & PW Check ----------;
;=========================================;
A_VALIDATE_ID_PW PROC 
	CALL A_OPEN_READ_STAFF_FILE				; Call read staff file
	A_VALIDATE_ID_PW_LOOP: 
		CALL A_CHECK_USER_ID				; Call check user id
		CMP  A_VALIDATE_ID, 0				; Compare whether validate id = 0
		JE   A_READ_UNTIL_NEXT_LINE			; If yes then jump to read new line

		CALL A_CHECK_USER_PW				; Call check user pw
		CMP  A_VALIDATE_PW, 0				; Compare whether validate pw = 0
		JE   A_READ_UNTIL_NEXT_LINE			; If yes then jump to read new line

		JMP  A_SUCCESS_VALIDATE				; If != 0 then validate successfully

	A_READ_UNTIL_NEXT_LINE:					; read next line to keep finding what the details i want 
		CALL A_STRING_NEXT_LINE				

		MOV  AX, 0
		MOV  AL, [SI]
		CMP  AX, 0
		JE   A_FAIL							; if SI = 0 then jump to fail

		JMP  A_VALIDATE_ID_PW_LOOP			; if SI != 0 then loop again

	A_SUCCESS_VALIDATE:
		CALL A_CLOSE_READ_STAFF_FILE			; Close read file
		MOV AH, 09H
		LEA DX, A_SUC_MSG					; Displlay success message
		INT 21H

		MOV A_VALIDATE_LOGIN, 1				; set to 1

		RET

	A_FAIL:									
		CALL A_CLOSE_READ_STAFF_FILE
		MOV AH, 09H							; Display failed attempt logging in
		LEA DX, A_FAIL_MSG
		INT 21H

		MOV A_VALIDATE_LOGIN, 0

		RET

A_VALIDATE_ID_PW ENDP

