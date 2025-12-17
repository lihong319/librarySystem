.DATA



;menu variable
	DHEADER DB '                             BORROW HISTORY function$'
	DHEADERLINE DB '/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\$'

	;cborrow_id db 5 dup('$')
	
	;read using student ID
	dRead_student_ID db 5 dup('$')
	dstudID_Recordcount db 0
	dstudid_notfound db 'Student Id not Found$'				
	dread_stud_name db 20 dup('$') 
	dread_Borrow_day db 0
	dread_Borrow_mon db 0
	dread_Borrow_year db 0
	dread_Borrow_id db 5 dup('$')
	dread_book_ID db 5 dup('$')
	dread_book_ID2 db 5 dup('$')
	dread_book_name db 30 dup('$')
	


	

	;prompt msg
	dprompt_stud_id  db 'Student ID: $'
	dprompt_stud_name db 'Student name: $'
	dprompt_bor_id DB 'Borrow ID $'
	dprompt_bor_date db 'Borrow Date $'
	dprompt_book_id DB 'Book ID : $'
	dprompt_book_name1 db '1st Book Name :$'
	dprompt_book_name2 db '2nd Book Name :$'
	dprompt_enter db 'Enter $'
	dprompt_Stu_notfound db 'Student name Not found!$'
	dprompt_book_notfound db 'NO BOOK FOUND!$'
	deg_student_id db '(e.g. S001) $'
	


.CODE

DHEADER1 PROC

	;HEADER
	MOV AH,09H
	LEA DX,DHEADERLINE
	INT 21H

	MOV AH,09H
	LEA DX,NL
	INT 21H

	MOV AH,09H
	LEA DX,DHEADER
	INT 21H

	MOV AH,09H
	LEA DX,NL
	INT 21H

	MOV AH,09H
	LEA DX,DHEADERLINE
	INT 21H

	MOV AH,09H
	LEA DX,NL
	INT 21H


RET
DHEADER1 ENDP

dstudid PROC
LOOP_ENTER_ID:
	;prompt enter book id: 
	mov ah,09h
	lea dx,dprompt_enter
	int 21h
	
	mov ah,09h
	lea dx,dprompt_stud_id
	int 21h
	
	mov ah,09h
	lea dx,deg_student_id
	int 21h
	
	mov ah,02h
	mov dl,':'
	int 21h

;input student id
	mov si,0
	mov cx,4
	DInput_student_id:
		mov ah,01h
		int 21h
		mov dRead_student_ID[si],al
		inc si
	loop DInput_student_id
	;;;mov dRead_student_ID[si], '$'  ; Null-terminate
	
	; Search in student id
    mov cx, 20    ; Number of records
    xor di, di     ; Record index (0 to num_records - 1)

dstudid_loop:
	push cx 			;store cx for nested loop 
	push DI 			;store di for nested loop
	

	;record count for cborrowStudId
	mov si,offset dRead_student_ID
	mov bx,DI
	mov ax,bx
	mov bx,5
	mul bx 					 ; AX = di * 5
	mov bx,ax 					; BX = offset into arrays
	mov di,offset cborrowStudId
	add di,bx 					; DI = address of cborrowBookId[di]
	
	mov cx,5 					; Length of Student ID
	call cCompare_Stud_id
	cmp al,1
	je dmatch_found

	pop DI
	pop cx
	inc di  				 ; Next record
	loop dstudid_loop
	
	jmp dno_studID

dno_studID:

    mov ah, 09h
    lea dx, nl
    int 21h
	
    mov ah, 09h
    lea dx, dstudid_notfound
    int 21h
	
    mov ah, 09h
    lea dx, nl
    int 21h
	
    jmp LOOP_ENTER_ID

dmatch_found:
    mov ah, 09h
    lea dx, nl
    int 21h

    pop di
    pop cx

 ; Calculate offset of cstudId[di]
    mov bx, di
    mov DstudID_Recordcount,bl   
    mov ax, bx
    mov bx, 5
    mul bx                 ; AX = di * 5
    mov [cborrowIndex],ax 
    ;mov dx, offset cstudId
    ;add dx, ax             ; DX = address of matching cborrowStudId[di]

; Display the Student ID
	mov ah,09h
	lea dx,NL
	int 21h
	
	mov ah,09h
	lea dx,dprompt_stud_id
	int 21h
	
	mov ah,02h
	mov dl,':'
	int 21h

;copy cborrowStudId[di] to dread_stud_id
	mov ax,[cborrowIndex] 			;Ax = offset
	mov si, offset cborrowStudId		;si = base of cborrow[di]
	add si,ax 						;si points to cborrowId[di]
	
	lea di,dRead_student_ID	;di points to cReturnb_Borrow_id
	mov cx,5 						;number of bytes to Copy
	
	dcopy_student_id_loop:
		mov al,[si] 				;load byte from source
		mov [di],al 				;store byte to destination
		inc si 						;next source byte
		inc di 						;next destination byte
	loop dcopy_student_id_loop 		
	
	;display 
	mov ah,09h
	lea dx, dRead_student_ID
	int 21h
	
	
	mov ah,09h
	lea dx,NL
	int 21h

;display student name 
	mov ah,09h
	lea dx,dprompt_stud_name
	int 21h	
	
	mov cx,10
	mov bx,0
	
dSearch_Student_Loop:
	cmp bx, cx                      ; Have we checked all records?
    jge DNo_Match_Found              ; If bx >= cx, no match found
	
	; Calculate offset into cstudId
    mov ax, bx              ; AX = record index
    mov dx, 5               ; Each student ID is 5 bytes
    mul dx                  ; DX:AX = AX * 5
    mov si, offset cstudId
    add si, ax              ; SI points to cstudId[bx]
	
	; Compare dRead_student_ID with cstudId[bx]
    mov di, offset dRead_student_ID
    mov cx, 5
    push bx                 ; Save BX
    call Compare_Strings    ; Compare [SI] and [DI] for CX bytes
    pop bx                  ; Restore BX
	
	cmp ax, 1
    jne dnext_stud          ; No match, check next student
	
	; Match found
    ; Calculate offset into cstudName
    mov ax, bx              ; AX = record index
    mov dx, 20              ; Each student name is 20 bytes
    mul dx                  ; DX:AX = AX * 20
    mov si, offset cstudName
    add si, ax              ; SI points to cstudName[bx]
	
	; Copy student name to dread_stud_name
    mov di, offset dread_stud_name
    mov cx,20               ; Number of bytes to copy
	dCopy_stud_name:
		mov bl,[si]
		mov [di],bl
		inc si
		inc di 
	
	loop dCopy_stud_name
	
	

    ; Display the student name
    mov ah,09h
    lea dx, dread_stud_name        ; DS:DX points to cReturn_stud_name
    int 21h                          ; Call DOS interrupt to display string

    ; Display newline
    mov ah,09h
    lea dx, NL                       ; Newline characters
    int 21h
	
	jmp dStudentSearchEndb            ; Exit the search loop

dnext_stud:
    inc bx
	jmp dSearch_Student_Loop         ; Repeat the loop
	
	DNo_Match_Found:
    ; Display "Student Name Not found!"
    mov ah,09h
    lea dx, dprompt_Stu_notfound      ; "Student Name Not found!$"
    int 21h
	
    ; Display newline
    mov ah,09h
    lea dx, NL                       ; Newline characters
    int 21h
	
dStudentSearchEndb:

; Display the borrow ID
	mov ah,09h
	lea dx,NL
	int 21h
	
	mov ah,09h
	lea dx,dprompt_bor_id
	int 21h
	
	mov ah,02h
	mov dl,':'
	int 21h
	
	;copy cborrowId[di] to ,dread_Borrow_id 
	mov ax,[cborrowIndex] 			;Ax = offset
	mov si, offset cborrowId 		;si = base of cborrow[di]
	add si,ax 						;si points to cborrowId[di]
	
	lea di,dread_Borrow_id 		;di points to dread_Borrow_id 	
	mov cx,5 						;number of bytes to Copy
	
	d_copy_borrow_id_loop:
		mov al,[si] 				;load byte from source
		mov [di],al 				;store byte to destination
		inc si 						;next source byte
		inc di 						;next destination byte
	loop d_copy_borrow_id_loop 		
	
	;display 
	mov ah,09h
	lea dx, dread_borrow_id 
	int 21h
	
	
	mov ah,09h
	lea dx,NL
	int 21h
	
	;display borrow date 
	;find index 
	mov ah,0
	mov al,dstudID_Recordcount
	mov bx, 1
        mul bx                 ; AX = di * 1
	
	mov si,ax 				;copy index 
	
	mov bl,cborrowDay[si]
	mov dread_Borrow_day,bl 
	
	mov bl,cborrowMon[si]
	mov dread_Borrow_mon,bl
	
	mov bl,cborrowYear[si]
	mov dread_Borrow_year,bl
	
	;display borrow date 
	mov ah,09h
	lea dx, dprompt_bor_date
	int 21h
	
	mov ah,02h
	mov dl,':'
	int 21h
	
	;display 2 digit borrow day
	mov ah,0
	mov al,dread_Borrow_day
	div ten
	mov bx,ax
	
	mov ah,02h
	mov dl,bl
	add dl,30h
	int 21h
	
	mov ah,02h
	mov dl,bh
	add dl,30h
	int 21h
	
	mov ah,02h
	mov dl,'/'
	int 21h
	
	;display 2 digit borrow month
	mov ah,0
	mov al,dread_Borrow_mon
	div ten
	mov bx,ax
	
	mov ah,02h
	mov dl,bl
	add dl,30h
	int 21h
	
	mov ah,02h
	mov dl,bh
	add dl,30h
	int 21h
	
	mov ah,02h
	mov dl,'/'
	int 21h
	
	;display 2 digit borrow year 
	mov ah,0
	mov al, dread_Borrow_year 
	div ten
	mov bx,ax
	
	mov ah,02h
	mov dl,bl
	add dl,30h
	int 21h
	
	mov ah,02h
	mov dl,bh
	add dl,30h
	int 21h
	
	mov ah,09h
	lea dx,NL
	int 21h

	;bookid
	mov ah,0
	mov al,dstudID_Recordcount 
	mov bx, 5
        mul bx                 ; AX = di * 3
	mov cborrowIndex[5],ax


	mov si,offset cborrowBookId
	add si,cborrowIndex[5]
	mov di, offset dread_book_ID
	mov cx, 5
	
	dcopy_bookid_b:
		mov al,[si]
		mov [di],al
		
		inc si
		inc di
	
	loop dcopy_bookid_b


	mov ah,09h
	lea dx,dprompt_book_id
	int 21h

	mov ah,09h
	lea dx, dread_book_ID
	int 21h
	
	mov ah,09h
	lea dx,NL
	int 21h

;display book1 name
	mov ah,09h
	lea dx,dprompt_book_name1
	int 21h	
	
	; Now search cbookId for matching Book ID
	mov cx, 10          ; Number of book records
	mov bx, 0           ; Record index
	
	dSearchBookLoopb:
		cmp bx, cx
		jge dBookNotFound ;;;;
		jmp dfoundBookResume
		
		dBookNotFound:
			jmp dBookNotFound2
		
		dfoundBookResume:
		; Calculate offset into cbookId
		mov ax, bx
		mov dx, 5
		mul dx
		mov si, offset cbookId
		add si, ax      ; SI points to cbookId[bx]
		
	; Compare dread_book_ID with cbookId[bx]
		mov di, offset dread_book_ID
		push cx  						;store outer loop
		mov cx, 5
		push bx
		call Compare_Strings
		pop bx
		pop cx
		
		cmp ax, 1
		jne dnext_book
		
		; Match found
		; Calculate offset into cbookName
		mov ax, bx
		mov dx, 30
		mul dx
		mov si, offset cbookName
		add si, ax      ; SI points to cbookName[bx]
		
		; Copy book name to  dread_book_name
		mov di, offset dread_book_name
		mov cx,30
		dCopy_book_name:
			mov dl,[si]
			mov [di],dl
			inc si
			inc di 
	
		loop dCopy_book_name

    

    ; Display Book Name
    mov ah,09h
    lea dx, dread_book_name
    int 21h
	
	
	mov ah,09h
	lea dx,NL
	int 21h

	
	
	
	jmp dBookFound
	
	dnext_book:
    inc bx
    jmp dSearchBookLoopb

dBookNotFound2:
    ; Display "Book not found!"
    mov ah,09h
    lea dx, dprompt_Book_notfound
    int 21h

	mov ah,09h
	lea dx,NL
	int 21h
	
	dBookFound:


	mov ah,09h
	lea dx,NL
	int 21h

;bookid2
	mov ah,0
	mov al,dstudID_Recordcount 
	mov bx, 5
        mul bx                 ; AX = di * 3
	mov cborrowIndex[6],ax


	mov si,offset cborrowBookId2
	add si,cborrowIndex[6]
	mov di, offset dread_book_ID2
	mov cx, 5
	
	dcopy_bookid2_b:
		mov al,[si]
		mov [di],al
		
		inc si
		inc di
	
	loop dcopy_bookid2_b
	
	mov ah,09h
	lea dx,dprompt_book_id
	int 21h

	mov ah,09h
	lea dx, dread_book_ID2
	int 21h
	
	mov ah,09h
	lea dx,NL
	int 21h

;display book2 name
	mov ah,09h
	lea dx,dprompt_book_name2
	int 21h	
	
	; Now search cbookId for matching Book ID
	mov cx, 10          ; Number of book records
	mov bx, 0           ; Record index
	
	dSearchBookLoopb2:
		cmp bx, cx
		jge dBookNotFound12 ;;;;
		jmp dfoundBookResume2
		
		dBookNotFound12:
			jmp dBookNotFound22
		
		dfoundBookResume2:
		; Calculate offset into cbookId
		mov ax, bx
		mov dx, 5
		mul dx
		mov si, offset cbookId
		add si, ax      ; SI points to cbookId[bx]
		
	; Compare dread_book_ID2 with cbookId[bx]
		mov di, offset dread_book_ID2
		push cx  						;store outer loop
		mov cx, 5
		push bx
		call Compare_Strings
		pop bx
		pop cx
		
		cmp ax, 1
		jne dnext_book2
		
		; Match found
		; Calculate offset into cbookName
		mov ax, bx
		mov dx, 30
		mul dx
		mov si, offset cbookName
		add si, ax      ; SI points to cbookName[bx]
		
		; Copy book name to  dread_book_name
		mov di, offset dread_book_name
		mov cx,30
		dCopy_book_name2:
			mov dl,[si]
			mov [di],dl
			inc si
			inc di 
	
		loop dCopy_book_name2

    

    ; Display Book Name
    mov ah,09h
    lea dx, dread_book_name
    int 21h
	
	
	mov ah,09h
	lea dx,NL
	int 21h

	
	
	
	jmp dBookFound2
	
	dnext_book2:
    inc bx
    jmp dSearchBookLoopb2

dBookNotFound22:
    ; Display "Book not found!"
    mov ah,09h
    lea dx, dprompt_Book_notfound
    int 21h

	mov ah,09h
	lea dx,NL
	int 21h
	
	dBookFound2:


	mov ah,09h
	lea dx,NL
	int 21h



	
dstudid ENDP

;Compare_Strings PROC
;    ; Compares CX bytes from DS:SI and DS:DI
;    ; Returns:
;    ; - AX = 1 if all bytes match
;    ; - AX = 0 if any byte does not match;

;    
;    
;    push cx;

;    mov ax, 1              ; Assume a match
;Compare_Loop:
;    mov bl, [si]
;    cmp bl, [di]
;    jne Compare_NoMatch
;    inc si
;    inc di
;    loop Compare_Loop
;    jmp Compare_Done;

;Compare_NoMatch:
;    mov ax, 0              ; No match;

;Compare_Done:
;    pop cx
;    
;    ret
;Compare_Strings ENDP





dreturn_book_func PROC

	call cread_student
	
	call cread_book
	call cread_borrow
	; Initialize indices


    CALL NEW_LINE
	CALL DHEADER1 							;display design
	
	call dstudid 
RET
dreturn_book_func ENDP