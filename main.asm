.MODEL SMALL
.STACK 100
.DATA

	;===================================;
	;========= Welcome Message =========;
	;===================================;
	A_WLCM DB "Welcome to our Library System!!! $"
	A_LOG_IN DB " 1. Login $",0DH,0AH,"$"
	A_SING_UP DB " 2. Sign Up $",0DH,0AH,"$" 
	A_EXIT DB " 3. Exit $",0DH,0AH,"$"
	A_STRINPUT DB "Please select (1, 2 or 3) : $"		
	A_OPT DB ?
	A_DISP_INVAID_OPT DB "Invalid option! Please enter again. "

	
	;===================================;
	;======== Sign up messages =========;
	;===================================;
	A_DISP_ID	DB "Enter Your ID : $"
	A_DISP_PASSWORD DB "Enter Your Password : $"
	A_DISP_CREATEPASSWORD DB "Create Password : $"	
	A_DISP_NAME DB "Enter Your Name : $"
	A_DISP_TEL DB "Enter Your Telephone Number : $"
	A_DISP_EMAIL DB "Enter Your Email : $"
	A_DISP_GENDER DB "Enter Your Gender (M/F) : $"

	A_SUCCESS_MSG DB "Sign Up successfully ! $"
	A_UNSUCCESS_MSG DB "Failed to sign up ! $"

	A_SUC_MSG DB "Login successfully. $"
	A_FAIL_MSG DB "Failed to login. Please enter again. $"
	

	;===================================;
	;========== Sign Up Input ==========;
	;===================================;
	A_INPUT_STAFF_ID LABEL BYTE
		A_MAX_STAFF_ID DB 20
		A_ACT_STAFF_ID DB ?
		A_STAFF_ID DB 20 DUP("$")

	A_INPUT_STAFF_NAME LABEL BYTE
		A_MAX_STAFF_NAME DB 20
		A_ACT_STAFF_NAME DB ?
		A_STAFF_NAME DB 20 DUP("$")

	A_INPUT_PASSWORD LABEL BYTE
		A_MAX_STAFF_PASSWORD DB 20
		A_ACT_STAFF_PASSWORD DB ?
		A_STAFF_PASSWORD DB 20 DUP("$")

	A_INPUT_STAFF_TEL LABEL BYTE
		A_MAX_STAFF_TEL DB 12
		A_ACT_STAFF_TEL DB ?
		A_STAFF_TEL DB 12 DUP("$")

	A_INPUT_STAFF_EMAIL LABEL BYTE
		A_MAX_STAFF_EMAIL DB 50
		A_ACT_STAFF_EMAIL DB ?
		A_STAFF_EMAIL DB 50 DUP("$")

	A_INPUT_STAFF_GENDER LABEL BYTE
		A_MAX_STAFF_GENDER DB 2
		A_ACT_STAFF_GENDER DB ?
		A_STAFF_GENDER DB 2 DUP("$")

	
	;===================================;
	;====== Display menu messages ======;
	;===================================;

	A_DISP_BORROW_BOOK DB " 1. Borrow Book $"
	A_DISP_RETURN_NOOK DB " 2. Return Book $"
	A_DISP_ADD_STUDENT DB " 3. Add student $" 
	A_DISP_VIEW_BORROW_HISTORY DB " 4. View Borrow History $" 
	A_DISP_EXIT DB " 5. Exit $"
	A_DISP_MENU_OPT DB " Please select (1 - 5) : $"
	A_MENU_OPT DB ?

	
	
	; New Line
	NL DB 0DH,0AH,"$"	
	 
.CODE

INCLUDE valid.inc
INCLUDE read.inc
INCLUDE write.inc
INCLUDE dsgn.inc
INCLUDE borrow.inc
INCLUDE return.inc
INCLUDE student.inc
INCLUDE history.inc

A_WELCOME PROC
	; Display Welcome message
	A_enterOptAgain:
	MOV AH,09H
	LEA DX,A_WLCM
	INT 21H
	
	CALL NEW_LINE
	
	; 1.Login:
	MOV AH,09H
	LEA DX,A_LOG_IN
	INT 21H

	CALL NEW_LINE

	; 2.Sign up
	MOV AH,09H
	LEA DX,A_SING_UP
	INT 21H

	CALL NEW_LINE

	; 3.Exit
	MOV AH,09H
	LEA DX,A_EXIT
	INT 21H
	
	CALL NEW_LINE
	
	; Enter option
	MOV AH,09H
	LEA DX,A_STRINPUT
	INT 21H

	; input(Select) 
	MOV AH,01H
	INT 21H
	SUB AL,30H
	MOV A_OPT,AL


	; Select option
	CMP A_OPT,1
	JE A_L_LOGIN
	CMP A_OPT,2
	JE A_jump_sign_up
	CMP A_OPT,3
	JE A_exitWelcome

	; If the input digit not fuffil the select option then display invalid message and prompt to enter again
	
	A_invalid_welcome:
	CALL NEW_LINE
	MOV AH,09H
	LEA DX,A_DISP_INVAID_OPT
	INT 21H

	CALL NEW_LINE
	CALL A_PRESS_ANY_KEY
	CALL CLEAR_SCREEN
	CALL CLEAR_SCREEN_TO_NORMAL

	JMP MAIN

	A_exitWelcome:
	RET
A_WELCOME ENDP

A_jump_sign_up:
	JMP A_L_SIGNUP

A_LOGIN PROC
	
	A_L_LOGIN:
	CALL CLEAR_SCREEN
	CALL CLEAR_SCREEN_TO_NORMAL	
	; Display header
		CALL NEW_LINE
		CALL A_TITLE_BAR

		MOV AH,09H
		LEA DX,A_DISP_LOGIN_BAR
		INT 21H
		CALL A_TITLE_BAR
		CALL NEW_LINE
		
		;Enter ID
		MOV AH, 09H
		LEA DX, A_DISP_ID
		INT 21H
	
		;Input ID (string)
		MOV AH, 0AH
		LEA DX, A_INPUT_STAFF_ID
		INT 21H
		CALL NEW_LINE
		
		;Enter Password
		MOV AH, 09H
		LEA DX, A_DISP_PASSWORD
		INT 21H
		
		;Input password (String)
		MOV AH,0AH
		LEA DX, A_INPUT_PASSWORD
		INT 21H
		CALL NEW_LINE	

		; Compare id and password to staff.txt file whether same or not
		CALL A_VALIDATE_ID_PW

		; If fail validate, then jump to end
		CMP A_validate_login, 0
		JE A_FAIL_LOGIN

		CALL A_PRESS_ANY_KEY
		CALL CLEAR_SCREEN_TO_NORMAL
		JMP A_end_login

		A_FAIL_LOGIN:
		CALL NEW_LINE
		
		MOV AH,09H
		
		CALL NEW_LINE

		CALL A_PRESS_ANY_KEY
		CALL CLEAR_SCREEN_TO_NORMAL
		JMP A_L_LOGIN
		
	A_end_login:
	JMP A_MENU
RET
A_LOGIN ENDP

A_SIGNUP PROC
	
	;NAME,SALARY,PASSWORD,PSWCONFIRM,TEL,EMAIL,GENDER	
	A_L_SIGNUP:	
	CALL CLEAR_SCREEN
	CALL CLEAR_SCREEN_TO_NORMAL	
	; Display header
	CALL NEW_LINE
	CALL A_TITLE_BAR
	MOV AH,09H
	LEA DX,A_DISP_SIGNUP_BAR
	INT 21H
	CALL A_TITLE_BAR
	; New Line
	CALL NEW_LINE
		
		; Display enter Name
		MOV AH,09H
		LEA DX,A_DISP_NAME
		INT 21H

		; Input staff name
		MOV AH,0AH
		LEA DX,A_INPUT_STAFF_NAME
		INT 21H

		CALL A_VALIDATION_NAME
		CALL NEW_LINE
		
		
		; Display Create Password
		MOV AH,09H
		LEA DX,A_DISP_CREATEPASSWORD
		INT 21H
		
		; Input password
		MOV AH,0AH
		LEA DX,	A_INPUT_PASSWORD
		INT 21H

		CALL A_VALIDATION_PASSWORD
		CALL NEW_LINE

		; Display enter Tel Number
		MOV AH,09H
		LEA DX,A_DISP_TEL
		INT 21H
		
		; Input tel number
		MOV AH,0AH
		LEA DX,A_INPUT_STAFF_TEL
		INT 21H

		CALL A_VALIDATION_TEL		
		CALL NEW_LINE
		
		; Display enter Email
		MOV AH,09H
		LEA DX,A_DISP_EMAIL
		INT 21H
		
		; Input staff email
		MOV AH,0AH
		LEA DX,A_INPUT_STAFF_EMAIL
		INT 21H

		CALL A_VALIDATION_EMAIL		
		CALL NEW_LINE
		
		; Display enter Gender
		MOV AH,09H
		LEA DX,A_DISP_GENDER
		INT 21H
		
		; Input gender
		MOV AH,0AH
		LEA DX,A_INPUT_STAFF_GENDER
		INT 21H
	
		CALL A_VALIDATION_GENDER
		CALL NEW_LINE

		; Add new staff into file
		CALL A_OPEN_ADD_NEW_STAFF

		; Sign up successfully message
		MOV AH,09H
		LEA DX,A_SUCCESS_MSG
		INT 21H

	

		CALL NEW_LINE
		
		; Jump back to start page
		CALL A_PRESS_ANY_KEY
		CALL CLEAR_SCREEN_TO_NORMAL
		JMP MAIN
	RET
A_SIGNUP ENDP

A_MENU PROC
	backToMenu:
	CALL CLEAR_SCREEN
	CALL CLEAR_SCREEN_TO_NORMAL	
	; Display header
	CALL NEW_LINE
	A_continue_menu:
	CALL A_TITLE_BAR
	MOV AH,09H
	LEA DX,A_DISP_MENU_BAR
	INT 21H
	CALL A_TITLE_BAR
	
	CALL NEW_LINE
	
	;Display Borrow Book
	MOV AH,09H
	LEA DX,A_DISP_BORROW_BOOK	
	INT 21H
	
	CALL NEW_LINE
	
	;Display Return Book
	MOV AH,09H
	LEA DX,A_DISP_RETURN_NOOK
	INT 21H
	
	CALL NEW_LINE
	
	;Display Modify Borrow Details
	MOV AH,09H
	LEA DX,A_DISP_ADD_STUDENT
	INT 21H
	
	CALL NEW_LINE
	
	;Display View Borrow Details
	MOV AH,09H
	LEA DX,A_DISP_VIEW_BORROW_HISTORY
	INT 21H
	
	CALL NEW_LINE

	;Display Log Out
	MOV AH,09H
	LEA DX,A_DISP_EXIT
	INT 21H

	CALL NEW_LINE

	; Display menu select option
	MOV AH,09H
	LEA DX,A_DISP_MENU_OPT
	INT 21H

	MOV AH,01H
	INT 21H
	SUB AL,30H
	MOV A_MENU_OPT,AL

	CMP A_MENU_OPT,1
	JE  A_borrow_function
	CMP A_MENU_OPT,2
	JE A_creturn_book_func
	CMP A_MENU_OPT,3
	JE A_student_function
	CMP A_MENU_OPT,4
	JE A_dreturn_book_func
	CMP A_MENU_OPT,5
	JE end_menu
	
	A_borrow_function:
	CALL borrow_function
	JMP backToMenu

	A_creturn_book_func:
	CALL creturn_book_func
	JMP backToMenu

	A_student_function:
	CALL student_function
	JMP backToMenu

	A_dreturn_book_func:
	CALL dreturn_book_func
	JMP backToMenu

	JMP A_INVALID_MENU_OPT

	A_INVALID_MENU_OPT:
		MOV AH,09H
		LEA DX,A_DISP_INVAID_OPT
		INT 21H

		CALL NEW_LINE
		CALL A_PRESS_ANY_KEY
		CALL CLEAR_SCREEN
		CALL CLEAR_SCREEN_TO_NORMAL

		JMP A_continue_menu

	CALL NEW_LINE

	end_menu:
	CALL CLEAR_SCREEN
	CALL CLEAR_SCREEN_TO_NORMAL
	JMP MAIN
RET
A_MENU ENDP


;===================================================================;
;============================ NEW LINE =============================;
;===================================================================;
NEW_LINE PROC
	MOV AH,09H
	LEA DX,NL
	INT 21H
	RET
NEW_LINE ENDP

;===================================================================;
;========================== MAIN PROGRAM ===========================;
;===================================================================;
 
MAIN PROC
	MOV AX,@DATA
	MOV DS,AX

	CALL PRINT_LOGO
	CALL A_WELCOME
	;CALL A_LOGIN
	;CALL A_SIGNUP
	;CALL A_MENU
	
	
	end_login:
	MOV AX,4C00H
	INT 21H
MAIN ENDP
END MAIN