; TEOH LI HONG

.DATA

	;general variable

	delimiter db '|'
	ten db 10
	RM db 'RM$'
	cDotZero db '.00$'
	hun db 100
	
	;menu variable
	creturnheader1 DB '                             Return Book function$'
	cDESIGN1 DB '===============================================================================$'
	cCHOICE1 DB ?
	cPromptInputchoice DB 'Please enter your choice: $'
	
	;return date
	creturn_day db ?
	creturn_month db ?
	creturn_year db ?

	cborrow_id db 5 dup('$')
	
	;return using book ID
	cReturn_book_id db 5 dup('$')
	cBook_Recordcount db 0
	cBookid_notfound db 'Book Id not Found$'
	cReturnb_stud_id db 5 dup('$')  						; Buffer to hold the Student ID
	cReturn_stud_name db 20 dup('$') 
	cReturnb_Borrow_day db 0
	cReturnb_Borrow_mon db 0
	cReturnb_Borrow_year db 0
	cReturnb_Borrow_id db 5 dup('$')
	cReturnb_book_name db 30 dup('$')
	cReturnb_book_price db 0
	cIs_missing db ? 
	cdays_bor db ?
    cdays_delay db ?
	cBase_price db 25
	cAmount_Fined dw ?
	cAmount_Fined2 dw ?

	;prompt msg
	cusing DB 'Return book using $'
	cprompt_stud_id DB 'Student ID $'
	cprompt_stud_name db 'Student name $'
	cprompt_bor_id DB 'Borrow ID $'
	cPrompt_bor_date db 'Borrow Date $'
	cprompt_book_id DB 'Book ID $'
	cprompt_book_name db 'Book Name $'
	cprompt_book_price db 'Book Price $'
	cpromtp_Exit db 'Exit $'
	cprompt_enter db 'Enter $'
	cprompt_invalid db 'Invalid$'
	cprompt_return_date db 'Return Date $'
	cprompt_Stu_notfound db 'Student Name Not found!$'
	ceg_bor_id db '(e.g. W001) $'
	ceg_book_id db '(e.g. B001) $'
	cPrompt_Book_notfound db 'Book Not found!$'
	cPrompt_bookMissing db 'Is the book missing? (Y/N) $'
	cPrompt_days_borrow db 'Number of borrow days $'
    cPrompt_days_delay db 'Days of delay $'
	cPrompt_Price_perDay db 'Borrow Price Per Day $'
	cPrompt_Amount db 'Total Amount Fined $'
	cPrompt_max db 'Fines applied for books overdue beyond 14-day limit. $'
	
	;read student.txt variable
	cfsname db 'student.txt', 0
	cstudId db 20 dup(5 dup('$'))  ; Array for student IDs
    cstudName db 20 dup(20 dup('$')) ; Array for student names
    cstudTel db 20 dup(15 dup('$'))  ; Array for student phone numbers
	cstudIndex dw 0,0,0 ; stud id, name, tel
	cstudRecord dw 0,0,0 ; student count
	cfhandle dw ?  ; Handle for the opened file
	cbuffers db 1024 dup('$')  ; Buffer to hold data read from the file
	
	;read book.txt variable
	cfbname db 'book.txt', 0 
	cbookId db 10 dup(5 dup('$'))  ; Array for book IDs
    cbookName db 10 dup(30 dup('$')) ; Array for book names
    cbookPriceArr db 10 dup(3 dup('$'))  ; Array for book price
	cbookPrice db 10 dup (0) ;actual number for book price
	cbookAuthor db 10 dup(20 dup('$')) ;Array for book author
	cbookIndex dw 0,0,0,0 ; book id, name, price, author index
	cbookRecord dw 0,0,0,0 ; book count
	cbufferb db 1024 dup('$')  ; Buffer to hold data read from the file
    cfhandleb dw ?  ; Handle for the opened file (book)
	
	;read borrow.txt variable
	cfwname db 'borrow.txt',0
	cborrowId db 20 dup(5 dup ('$')) ; Array for Borrow Id
	cborrowDayArr db 20 dup(3 dup('$')) ; Array for borrow day
	cborrowMonArr db 20 dup(3 dup('$')) ; Array for borrow month
	cborrowYearArr db 20 dup(3 dup('$')) ; Array for borrow year
	cborrowStudId db 20 dup(5 dup ('$')) ; Array for stud id in borrow.txt
	cborrowBookId db 20 dup(5 dup ('$')) ; Array for book id in borrow.txt
	cborrowBookId2 db 20 dup(5 dup ('$')) ; Array for second book id in borrow.txt
	cborrowIndex dw 0,0,0,0,0,0,0
	cborrowRecord dw 0,0,0,0,0,0,0
	cbufferw db 1024 dup('$')  ; Buffer to hold data read from the file
	cborrowDay db 20 dup(0)  ;convert '10$' to 10
	cborrowMon db 20 dup(0)
	cborrowYear db 20 dup(0)    
	cfhandlew dw ?  ; Handle for the opened file

.CODE

cread_student PROC
	;open an existing file
		mov ah,3dh
		mov al,0		;1 for writing 2 for read & write
		lea dx,cfsname
		int 21h
		
		mov cfhandle,ax
		
		;read a data from a file
		mov ah,3fh
		lea dx,cbuffers
		mov cx,1024
		mov bx,cfhandle
		int 21h
		
		;close a file
		mov ah,3eh
		mov bx,cfhandle
		int 21h
		
		; Parse the buffer and split data into arrays
    xor bx, bx                ; BX will be the index for buffers
    xor si, si                ; SI will index studId, studName, studTel
    
   
    mov al, 0                 ; AL will count fields (0 = ID, 1 = Name, 2 = Tel)

csplit_loops:
    mov dl, cbuffers[bx]       ; Load current character into DL
    cmp dl, '$'               ; Check if end of buffer
    je cend_splits
    cmp dl,0dh                ; Check if end of line
    je ccheck_nls
    cmp dl, delimiter         ; Check for delimiter
    je cnext_fields
    jmp cstore_chars
	
cend_splits:
	jmp cend_split2s

cnext_fields:
    inc al                    ; Move to next field
    jmp cincrement_indexs
ccheck_nls:
	inc bx                       ; Move past CR
    mov dl, cbuffers[bx]          ; Load next character (should be LF)
    cmp dl, 0ah
    je cincrement_records
    jmp csplit_loops               ; In case it's not a LF, continue
	
cincrement_records:
    ;inc byte ptr [cx]         ; Increment record counter
    xor al, al                ; Reset field counter
    jmp creset_indicess

cstore_chars:
    cmp al, 0
    je cstore_ids
    cmp al, 1
    je cstore_names
    cmp al, 2
    je cstore_tels

cstore_ids:
	mov si,cstudIndex[0]
    mov cstudId[si], dl
    inc si
	mov cstudIndex[0],si
    jmp cincrement_indexs

cstore_names:
	mov si,cstudIndex[2]
    mov cstudName[si], dl
    inc si
	mov cstudIndex[2],si
    jmp cincrement_indexs

cstore_tels:
	mov si,cstudIndex[4]
    mov cstudTel[si], dl
    inc si
	mov cstudIndex[4],si
    jmp cincrement_indexs

cincrement_indexs:
    inc bx                    ; Move to next character in buffer
    jmp csplit_loops

creset_indicess:
	;
	mov si,cstudRecord[0]
    add si, 5                 ; Reset SI to start of next ID slot
	mov cstudIndex[0],si
	mov cstudRecord[0],si
	
	mov si,cstudRecord[2]
    add si, 20                ; Reset DI to start of next Name slot
	mov cstudIndex[2],si
	mov cstudRecord[2],si
	
	mov si,cstudRecord[4]
    add si, 15                ; Reset DX to start of next Tel slot
	mov cstudIndex[4],si
	mov cstudRecord[4],si
	
    inc bx                    ; Skip new line
    
    jmp csplit_loops

cend_split2s:
		
RET
cread_student ENDP
cread_book PROC
	;open an existing file
		mov ah,3dh
		mov al,0		;1 for writing ;2 for read & write ;0 for read only
		lea dx,cfbname
		int 21h
		
		mov cfhandleb,ax
		
		;read a data from a file
		mov ah,3fh
		lea dx,cbufferb
		mov cx,1024
		mov bx,cfhandleb
		int 21h
		
		;close a file
		mov ah,3eh
		mov bx,cfhandleb
		int 21h
		
		;split data into arrays
		xor bx,bx			; BX will be the index for buffers
		xor si,si 			; si will be the index for book id, name, price, author
		mov al,0 			; AL will count field (0 = ID, 1 = Name, 2 = price, 3 = Author)
		
		csplit_loopb:
			mov dl,cbufferb[bx] 			; load current character into dl
			cmp dl, '$' 				; check if end of Buffer
			je cend_splitb
			
			cmp dl,0dh 					; check if end of line
			je ccheck_nlb
			
			cmp dl,delimiter 			; check for delimiter '|'
			je cnext_fieldb
			
			jmp cstore_charb
			
		cend_splitb:
			jmp cend_split2b				;je cannot jmp out of 10 bytes
			
		cnext_fieldb:
			inc al 						; mov to next field
			jmp cincrement_indexb
		
		ccheck_nlb:
			inc bx 						; mov to 0ah
			mov dl,cbufferb[bx]			; load to next character
			cmp dl,0ah
			je cincrement_recordb
			jmp csplit_loopb 				; if it is not nl, continue
			
		cincrement_recordb:
			xor al, al 					; reset field counter (0 = ID, 1 = Name, 2 = price, 3 = Author)
			jmp creset_indicesb
			
		cstore_charb:
			cmp al,0
			je cstore_idb
			cmp al,1
			je cstore_nameb
			cmp al,2
			je cstore_priceb
			cmp al,3
			je cstore_authorb
			
		cstore_idb:
			mov si,cbookIndex[0]
			mov cbookId[si],dl
			inc si
			mov cbookIndex[0],si
			jmp cincrement_indexb
			
		cstore_nameb:
			mov si,cbookIndex[2]
			mov cbookName[si],dl
			inc si
			mov cbookIndex[2],si
			jmp cincrement_indexb
			
		cstore_priceb:
			mov si,cbookIndex[4]
			mov cbookPriceArr[si],dl
			inc si
			mov cbookIndex[4],si
			jmp cincrement_indexb
			
		cstore_authorb:
			mov si,cbookIndex[6]
			mov cbookAuthor[si],dl
			inc si
			mov cbookIndex[6],si
			jmp cincrement_indexb
			
		cincrement_indexb:
			inc bx		; move to next char in Buffer
			jmp csplit_loopb
			
		creset_indicesb:
			;reset book id array B001$B start from new record first index
			mov si,cbookRecord[0]
			add si,5 
			mov cbookIndex[0],si
			mov cbookRecord[0],si
			
			mov si,cbookRecord[2]
			add si,30
			mov cbookIndex[2],si
			mov cbookRecord[2],si
			
			mov si,cbookRecord[4]
			add si,3
			mov cbookIndex[4],si
			mov cbookRecord[4],si
			
			mov si,cbookRecord[6]
			add si,20
			mov cbookIndex[6],si
			mov cbookRecord[6],si
			
			inc bx 						; skip new line
			
			jmp csplit_loopb
			
		cend_split2b:
		
		
		
		;convert '11$' to 11 convert character array into digit
		mov cx,10
		mov si,0
		mov di,0
		
		cconvert_digitb:
			;first digit mul 10
			mov al,cbookPriceArr[si]
			sub al,30h 
			mul ten
			
			inc si
			;second digit add only
			mov bl,cbookPriceArr[si]
			sub bl,30h
			add al,bl
			
			mov cbookPrice[di],al
			
			add si,2
			inc di
		
		loop cconvert_digitb		
		
	
RET
cread_book ENDP
cread_borrow PROC
	;open an existing file
		mov ah,3dh
		mov al,0		;0 for read only
		lea dx,cfwname
		int 21h
		
		mov cfhandlew,ax
		
		;read a data from a file
		mov ah,3fh
		lea dx,cbufferw
		mov cx,1024
		mov bx,cfhandlew
		int 21h
		
		;close a file
		mov ah,3eh
		mov bx,cfhandlew
		int 21h
		
		;split data into arrays
		xor bx,bx 			; Bx will be the index for bufferw
		xor si,si 			; si will be the index for borrow id, borrow day, borrow month, borrow year, stud id, book Id
		mov al,0 			; AL will count field (0 = id, 1 = day, 2 = month, 3 = year, 4 = stud id, 5 = book id
		
		csplit_loopw:
			mov dl,cbufferw[bx] 			; load current character into dl
			cmp dl,'$' 					; check if end of Buffer
			je cend_splitw 
			
			cmp dl,0dh 					; check if end of line
			je ccheck_nlw
			
			cmp dl,delimiter 			; check for delimiter '|'
			je cnext_fieldw
			
			jmp cstore_charw
		
		cend_splitw:
			jmp cend_split2w 			;je cannot jmp out of 10 bytes
		
		cnext_fieldw:
			inc al 						; mov to next field
			jmp cincrement_indexw
			
		ccheck_nlw:
			inc bx 						; mov to 0ah
			mov dl,cbufferw[bx] 			; load to next character
			cmp dl,0ah
			je cincrement_recordw
			jmp csplit_loopw 			; if it is not nl, continue
			
		cincrement_recordw:
			xor al,al 					; reset field counter (0 = id, 1 = day, 2 = month, 3 = year, 4 = stud id, 5 = book id
			jmp creset_indicesw
			
		cstore_charw:
			cmp al,0
			je cstore_idw
			cmp al,1 
			je cstore_dayw
			cmp al,2
			je cstore_monthw
			cmp al,3
			je cstore_yearw
			cmp al,4
			je cstore_sidw
			cmp al,5
			je cstore_bidw
			cmp al,6
			je cstore_bidw2
			
		cstore_idw:
			mov si,cborrowIndex[0]
			mov cborrowId[si],dl
			inc si
			mov cborrowIndex[0],si
			jmp cincrement_indexw
			
		cstore_dayw:
			mov si,cborrowIndex[2]
			mov cborrowDayArr[si],dl
			inc si
			mov cborrowIndex[2],si
			jmp cincrement_indexw
			
		cstore_monthw:
			mov si,cborrowIndex[4]
			mov cborrowMonArr[si],dl
			inc si
			mov cborrowIndex[4],si
			jmp cincrement_indexw
			
		cstore_yearw:
			mov si,cborrowIndex[6]
			mov cborrowYearArr[si],dl
			inc si
			mov cborrowIndex[6],si
			jmp cincrement_indexw
			
		cstore_sidw:
			mov si,cborrowIndex[8]
			mov cborrowStudId[si],dl
			inc si
			mov cborrowIndex[8],si
			jmp cincrement_indexw
			
		cstore_bidw:
			mov si,cborrowIndex[10]
			mov cborrowBookId[si],dl
			inc si
			mov cborrowIndex[10],si
			jmp cincrement_indexw
			
		cstore_bidw2:
			mov si,cborrowIndex[12]
			mov cborrowBookId2[si],dl
			inc si
			mov cborrowIndex[12],si
			jmp cincrement_indexw
			
		cincrement_indexw:
			inc bx 				; move to next char in Buffer
			jmp csplit_loopw
			
		creset_indicesw:
			;mov the index start from next record
			mov si,cborrowRecord[0]
			add si,5
			mov cborrowIndex[0],si
			mov cborrowRecord[0],si
			
			mov si,cborrowRecord[2]
			add si,3
			mov cborrowIndex[2],si
			mov cborrowRecord[2],si
			
			mov si,cborrowRecord[4]
			add si,3
			mov cborrowIndex[4],si
			mov cborrowRecord[4],si
			
			mov si,cborrowRecord[6]
			add si,3
			mov cborrowIndex[6],si
			mov cborrowRecord[6],si
			
			mov si,cborrowRecord[8]
			add si,5
			mov cborrowIndex[8],si
			mov cborrowRecord[8],si
			
			mov si,cborrowRecord[10]
			add si,5
			mov cborrowIndex[10],si
			mov cborrowRecord[10],si
			
			mov si,cborrowRecord[12]
			add si,5
			mov cborrowIndex[12],si
			mov cborrowRecord[12],si
			
			inc bx
			jmp csplit_loopw
			
		cend_split2w:
			mov si,0
			mov di,0
			;convert '10$' into 10 in day month year
			cconvert_digitw:
				mov al,cborrowDayArr[si]
				cmp al,'$'
				jne cconvertingw				
				jmp cexit_convertw
				
				cconvertingw:
					;first digit mul 10 (day)
					mov al,cborrowDayArr[si]
					sub al,30h
					mul ten
					mov cborrowDay[di],al ; after mul store
					
					;first digit mul 10 (month)
					mov al,cborrowMonArr[si]
					sub al,30h
					mul ten
					mov cborrowMon[di],al 
					
					;first digit mul 10 (year)
					mov al,cborrowYearArr[si]
					sub al,30h
					mul ten
					mov cborrowYear[di],al
					
					inc si ;mov to second index of Array
					
					;second digit add only (day)
					mov bl,cborrowDayArr[si]
					sub bl,30h
					add cborrowDay[di],bl
					
					;second digit add only (month)
					mov bl,cborrowMonArr[si]
					sub bl,30h
					add cborrowMon[di],bl
					
					;second digit add only (year)
					mov bl,cborrowYearArr[si]
					sub bl,30h
					add cborrowYear[di],bl
					
					add si,2
					inc di
		
			jmp cconvert_digitw
			
			cexit_convertw:
			
			
RET
cread_borrow ENDP
cDesign PROC

	call cClearScreen
	
	;set cursor
	mov ah,02h
	mov bh,00
	mov dh,00
	mov dl,00
	int 10h
	
	mov ah, 09h       ; Function 09h - Write Character and Attribute
	mov bh, 00h       ; Page number (usually 0)
	mov bl, 01h       ; Blue color for text (foreground)
	mov cx, 300         ; Number of times to print the character
	int 10h           ; BIOS video interrupt

	;DESIGN
	MOV AH,09H
	LEA DX,cDESIGN1
	INT 21H

	MOV AH,09H
	LEA DX,NL
	INT 21H

	MOV AH,09H
	LEA DX,creturnheader1
	INT 21H

	MOV AH,09H
	LEA DX,NL
	INT 21H

	MOV AH,09H
	LEA DX,cDESIGN1
	INT 21H

	MOV AH,09H
	LEA DX,NL
	INT 21H


RET
cDesign ENDP

cBook_id PROC
	
	
cEnterBId_again:
	;set cursor
	mov ah,02h
	mov bh,00
	mov dh,04
	mov dl,09
	int 10h

	;prompt enter book id: 
	
	
	mov ah,09h
	lea dx,cprompt_enter
	int 21h
	
	mov ah,09h
	lea dx,cprompt_book_id
	int 21h
	
	mov ah,09h
	lea dx,ceg_book_id
	int 21h
	
	;set cursor
	mov ah,02h
	mov bh,00
	mov dh,04
	mov dl,39
	int 10h
	
	mov ah,02h
	mov dl,':'
	int 21h
	
	;input book id
	mov si,0
	mov cx,4
	cInput_book_id:
		mov ah,01h
		int 21h
		mov cReturn_book_id[si],al
		inc si
	loop cInput_book_id
	;;;mov cReturn_book_id[si], '$'  ; Null-terminate
	
	; Search in borrow records
    mov cx, 20    ; Number of records
    xor di, di             ; Record index (0 to num_records - 1)
	
crecord_loop:
	push cx 			;store cx for nested loop 
	push DI 			;store di for nested loop
	
	;compare with first book ID
	;record count for cborrowBookId
	mov si,offset cReturn_book_id
	mov bx,DI
	mov ax,bx
	mov bx,5
	mul bx 					 ; AX = di * 5
	mov bx,ax 					; BX = offset into arrays
	mov di,offset cborrowBookId
	add di,bx 					; DI = address of cborrowBookId[di]
	
	mov cx,5 					; Length of book ID
	call cCompare_book_id
	cmp al,1
	je cmatch_found
	
	;compare with second book ID
	lea si, cReturn_book_id 		;input book ID
	lea di, cBorrowbookId2  		;second book id in borrow.txt
	add di,bx 						;point to cBorrowbookId2[di]
	
	mov al,[di] 					;check if second book id exists
	cmp al,'$'
	je cNo_second_book_id
	
	mov cx,5 						;length of book ID
	call cCompare_book_id 			;Compare cReturn_book_id with cborrowBookId2[di]
	cmp al,1
	je cmatch_found
	
cNo_second_book_id:
	pop DI
	pop cx
	inc di  				 ; Next record
	loop crecord_loop
	
	;no match Found
	call cDisplay_newLine
	call cDisplay_newLine
	
	;set cursor
	mov ah,02h
	mov bh,00
	mov dh,06
	mov dl,30
	int 10h
	
	mov ah, 09h       ; Function 09h - Write Character and Attribute
	mov bh, 00h       ; Page number (usually 0)
	mov bl, 04h       ; red color for text (foreground)
	mov cx, 17        ; Number of times to print the character
	int 10h           ; BIOS video interrupt
	
	mov ah, 09h
    lea dx, cBookid_notfound
    int 21h
	
	call cDisplay_newLine
	
    jmp cEnterBId_again
	
cmatch_found:
	call cDisplay_newLine
	
	;clear screen 
	mov ah, 06h       ; Scroll up function (AH = 06h)
	mov al, 00h       ; Scroll entire window
	mov bh, 07h       ; Attribute (color: 07h for white on black)
	mov cx, 0600h     ; Upper left corner of the screen (row 6, column 0)
	mov dx, 184Fh     ; Lower right corner of the screen (row 24, column 79)
	int 10h           ; BIOS video interrupt
	
	pop di
    pop cx

    ; Calculate offset of cborrowId[di]
    mov bx, di
	mov cBook_Recordcount,bl    ;first / second / third record 
    mov ax, bx
    mov bx, 5
    mul bx                 ; AX = di * 5
	mov [cborrowIndex],ax 
    ;mov dx, offset cborrowId
    ;add dx, ax             ; DX = address of matching cborrowId[di]

    ; Display the borrow ID
	call cDisplay_newLine
	
	;set cursor
	mov ah,02h
	mov bh,00
	mov dh,06 			;row
	mov dl,09 			;column
	int 10h
	
	mov ah,09h
	lea dx,cprompt_bor_id
	int 21h
	
	;set cursor
	mov ah,02h
	mov bh,00
	mov dh,06 			;row
	mov dl,39 			;column
	int 10h
	
	mov ah,02h
	mov dl,':'
	int 21h
	
	;copy cborrowId[di] to cReturnb_Borrow_id
	mov ax,[cborrowIndex] 			;Ax = offset
	mov si, offset cborrowId 		;si = base of cborrow[di]
	add si,ax 						;si points to cborrowId[di]
	
	lea di,cReturnb_Borrow_id 		;di points to cReturnb_Borrow_id
	mov cx,5 						;number of bytes to Copy
	
	copy_borrow_id_loop:
		mov al,[si] 				;load byte from source
		mov [di],al 				;store byte to destination
		inc si 						;next source byte
		inc di 						;next destination byte
	loop copy_borrow_id_loop 		
	
	;display 
	mov ah,09h
	lea dx, cReturnb_borrow_id 
	int 21h
	
	
	call cDisplay_newLine
	
	;display borrow date 
	;find index 
	mov ah,0
	mov al,cBook_Recordcount
	mov bx, 1
    mul bx                 ; AX = di * 1
	
	mov si,ax 				;copy index 
	
	mov bl,cborrowDay[si]
	mov cReturnb_Borrow_day,bl 
	
	mov bl,cborrowMon[si]
	mov cReturnb_Borrow_mon,bl
	
	mov bl,cborrowYear[si]
	mov cReturnb_Borrow_year,bl
	
	;set cursor
	mov ah,02h
	mov bh,00
	mov dh,07 			;row
	mov dl,09 			;column
	int 10h
	
	;display borrow date 
	mov ah,09h
	lea dx, cPrompt_bor_date
	int 21h
	
	;set cursor
	mov ah,02h
	mov bh,00
	mov dh,07 			;row
	mov dl,39 			;column
	int 10h
	
	mov ah,02h
	mov dl,':'
	int 21h
	
	;display 2 digit borrow day
	mov ah,0
	mov al,cReturnb_Borrow_day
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
	mov al,cReturnb_Borrow_mon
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
	mov al,cReturnb_Borrow_year 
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
	
	call cDisplay_newLine

	
	;display student ID
	;find index
	mov ah,0
	mov al,cBook_Recordcount
	mov bx, 5
    mul bx                 ; AX = di * 3
	mov cborrowIndex[4],ax 
	
	;Copy Student ID from cborrowStudId to cReturnb_stud_id
	mov si,offset cborrowStudId
	add si,cborrowIndex[4]
	mov di, offset cReturnb_stud_id
	mov cx, 5
	
	Ccopy_stuid_b:
		mov al,[si]
		mov [di],al
		
		inc si
		inc di
	
	loop Ccopy_stuid_b
	
	;set cursor
	mov ah,02h
	mov bh,00
	mov dh,08 			;row
	mov dl,09 			;column
	int 10h
	
	;display stud id 
	mov ah,09h
	lea dx,cprompt_stud_id
	int 21h
	
	;set cursor
	mov ah,02h
	mov bh,00
	mov dh,08 			;row
	mov dl,39 			;column
	int 10h
	
	mov ah,02h
	mov dl,':'
	int 21h
	
	mov ah,09h
	lea dx, cReturnb_stud_id
	int 21h
	
	call cDisplay_newLine

	

	
	;set cursor
	mov ah,02h
	mov bh,00
	mov dh,09 			;row
	mov dl,09 			;column
	int 10h
	
	;display student name 
	mov ah,09h
	lea dx,cprompt_stud_name
	int 21h	
	
	;set cursor
	mov ah,02h
	mov bh,00
	mov dh,09 			;row
	mov dl,39 			;column
	int 10h
	
	mov ah,02h
	mov dl,':'
	int 21h
	
	
	
	mov cx,20
	mov bx,0
	
cSearch_Student_Loop:
	push cx 
	cmp bx, cx                      ; Have we checked all records?
    jge No_Match_Found              ; If bx >= cx, no match found
	
	; Calculate offset into cstudId
    mov ax, bx              ; AX = record index
    mov dx, 5               ; Each student ID is 5 bytes
    mul dx                  ; DX:AX = AX * 5
    mov si, offset cstudId
    add si, ax              ; SI points to cstudId[bx]
	
	; Compare cReturnb_stud_id with cstudId[bx]
    mov di, offset cReturnb_stud_id
    mov cx, 5
    push bx                 ; Save BX
    call Compare_Strings    ; Compare [SI] and [DI] for CX bytes
    pop bx                  ; Restore BX
	
	cmp ax, 1
    jne cnext_stud          ; No match, check next student
	
	; Match found
    ; Calculate offset into cstudName
    mov ax, bx              ; AX = record index
    mov dx, 20              ; Each student name is 20 bytes
    mul dx                  ; DX:AX = AX * 20
    mov si, offset cstudName
    add si, ax              ; SI points to cstudName[bx]
	
	; Copy student name to cReturn_stud_name
    mov di, offset cReturn_stud_name
    mov cx,20               ; Number of bytes to copy
	cCopy_stud_name:
		mov bl,[si]
		mov [di],bl
		inc si
		inc di 
	
	loop cCopy_stud_name
	
	

    ; Display the student name
    mov ah,09h
    lea dx, cReturn_stud_name        ; DS:DX points to cReturn_stud_name
    int 21h                          ; Call DOS interrupt to display string

    ; Display newline
    call cDisplay_newLine

	
	jmp cStudentSearchEndb            ; Exit the search loop

cnext_stud:
    inc bx
	pop cx ;
	jmp cSearch_Student_Loop         ; Repeat the loop
	
	No_Match_Found:
    ; Display "Student Name Not found!"
    mov ah,09h
    lea dx, cprompt_Stu_notfound      ; "Student Name Not found!$"
    int 21h
	
    ; Display newline
    call cDisplay_newLine

	
cStudentSearchEndb:
	;set cursor
	mov ah,02h
	mov bh,00
	mov dh,10 			;row
	mov dl,09 			;column
	int 10h
	
	;display Book id 
	mov ah,09h
	lea dx,cprompt_book_id
	int 21h
	
	;set cursor
	mov ah,02h
	mov bh,00
	mov dh,10 			;row
	mov dl,39 			;column
	int 10h
	
	mov ah,02h
	mov dl,':'
	int 21h
	
	mov ah,09h
	lea dx,cReturn_book_id ; 
	int 21h
	
	call cDisplay_newLine

	
	;set cursor
	mov ah,02h
	mov bh,00
	mov dh,11 			;row
	mov dl,09 			;column
	int 10h
	
	;display book name
	mov ah,09h
	lea dx,cprompt_book_name
	int 21h
	
	;set cursor
	mov ah,02h
	mov bh,00
	mov dh,11 			;row
	mov dl,39 			;column
	int 10h
	
	mov ah,02h
	mov dl,':'
	int 21h
	
	; Now search cbookId for matching Book ID
	mov cx, 10          ; Number of book records
	mov bx, 0           ; Record index
	
	cSearchBookLoopb:
		cmp bx, cx
		jge cBookNotFound ;;;;
		jmp cfoundBookResume
		
		cBookNotFound:
			jmp cBookNotFound2
		
		cfoundBookResume:
		; Calculate offset into cbookId
		mov ax, bx
		mov dx, 5
		mul dx
		mov si, offset cbookId
		add si, ax      ; SI points to cbookId[bx]
		
	; Compare cReturn_book_id with cbookId[bx]
		mov di, offset cReturn_book_id
		push cx  						;store outer loop
		mov cx, 5
		push bx
		call Compare_Strings
		pop bx
		pop cx
		
		cmp ax, 1
		jne cnext_book
		
		; Match found
		; Calculate offset into cbookName
		mov ax, bx
		mov dx, 30
		mul dx
		mov si, offset cbookName
		add si, ax      ; SI points to cbookName[bx]
		
		; Copy book name to cReturnb_book_name
		mov di, offset cReturnb_book_name
		mov cx,30
		cCopy_book_name:
			mov dl,[si]
			mov [di],dl
			inc si
			inc di 
	
		loop cCopy_book_name

    

    ; Display Book Name
    mov ah,09h
    lea dx, cReturnb_book_name
    int 21h
	
	call cDisplay_newLine

	
	; Get Book Price
    ; Each price is 1 byte in cbookPrice
    mov ax, bx          ; Record index
    mov si, offset cbookPrice
    add si, ax          ; SI points to cbookPrice[bx]

    mov al, [si]        ; AL = Book Price
    mov cReturnb_book_price, al
	
	;set cursor
	mov ah,02h
	mov bh,00
	mov dh,12 			;row
	mov dl,09 			;column
	int 10h
	
	;display book price 
	mov ah,09h
	lea dx,cprompt_book_price
	int 21h
	
	;set cursor
	mov ah,02h
	mov bh,00
	mov dh,12 			;row
	mov dl,39 			;column
	int 10h
	
	mov ah,02h
	mov dl,':'
	int 21h
	
	mov ah,09h
	lea dx,RM
	int 21h
	               
	; Convert price to ASCII and display
    mov al, cReturnb_book_price
    call Display_Number
	
	
	mov ah,09h
	lea dx,cDotZero
	int 21h
	
	mov ah,09h
	lea dx,NL
	int 21h
	
	jmp cBookFound
	
	cnext_book:
    inc bx
    jmp cSearchBookLoopb

cBookNotFound2:
    ; Display "Book not found!"
    mov ah,09h
    lea dx, cPrompt_Book_notfound
    int 21h

    call cDisplay_newLine
	
	cBookFound:
	
	call cDisplay_newLine
	
	;set cursor
	mov ah,02h
	mov bh,00
	mov dh,14 			;row
	mov dl,09 			;column
	int 10h
	
	;display system return date 
	mov ah,09h
	lea dx,cprompt_return_date
	int 21h
	
	;set cursor
	mov ah,02h
	mov bh,00
	mov dh,14 			;row
	mov dl,39 			;column
	int 10h
	
	mov ah,02h
	mov dl,':'
	int 21h
	
	
	call cSys_return_date
	
	
	
	call cDisplay_newLine
	
	
	
	call cCal_days_bor
	call cCalDaysOfDelay

	call cDisplay_newLine
	
	cInvalid_missing:
	
		;set cursor
		mov ah,02h
		mov bh,00
		mov dh,15 			;row
		mov dl,09 			;column
		int 10h
	
		;ask is the book missing 
		mov ah,09h
		lea dx,cPrompt_bookMissing
		int 21h
		
		;set cursor
		mov ah,02h
		mov bh,00
		mov dh,15 			;row
		mov dl,39 			;column
		int 10h
		
		mov ah,02h
		mov dl,':'
		int 21h
		
		mov ah,01h
		int 21h
		mov cIs_missing,al 
		
		call cDisplay_newLine
		call cDisplay_newLine
		
		cmp cIs_missing,'y'
		je cMissing_yes
		
		cmp cIs_missing,'Y'
		je cMissing_yes
		
		cmp cIs_missing,'n'
		je cMissing_no
		
		cmp cIs_missing,'N'
		je cMissing_no
		
		;set cursor
		mov ah,02h
		mov bh,00
		mov dh,17 			;row
		mov dl,37 			;column
		int 10h
		
		mov ah, 09h       ; Function 09h - Write Character and Attribute
		mov bh, 00h       ; Page number (usually 0)
		mov bl, 04h       ; Blue color for text (foreground)
		mov cx, 7         ; Number of times to print the character
		int 10h           ; BIOS video interrupt
		
		;invalid msg 
		mov ah,09h
		lea dx, cprompt_invalid
		int 21h
		
		call cDisplay_newLine	
	jmp cInvalid_missing
	
	cMissing_yes:
		;clear screen 
		mov ah, 06h       ; Scroll up function (AH = 06h)
		mov al, 00h       ; Scroll entire window
		mov bh, 07h       ; Attribute (color: 07h for white on black)
		mov ch, 17
		mov cl, 0     ; Upper left corner of the screen (row 6, column 0)
		mov dx, 184Fh     ; Lower right corner of the screen (row 24, column 79)
		int 10h           ; BIOS video interrupt
		
		call cMissingBook_yes
	
	jmp cReturn_end
	cMissing_no:
		;clear screen 
		mov ah, 06h       ; Scroll up function (AH = 06h)
		mov al, 00h       ; Scroll entire window
		mov bh, 07h       ; Attribute (color: 07h for white on black)
		mov ch, 17
		mov cl, 0     ; Upper left corner of the screen (row 6, column 0)
		mov dx, 184Fh     ; Lower right corner of the screen (row 24, column 79)
		int 10h           ; BIOS video interrupt
		
		call cMissingBook_No
	
	jmp cReturn_end
	
	cReturn_end:
	
RET
cBook_id ENDP
Display_Number PROC
    ; AL contains the number to display (0-99)
    ; Converts AL to ASCII and displays the digits

    push ax
    push bx
    push dx

    mov ah, 0
    mov bl, 10
    div bl          ; Divide AL by 10
    mov bh, al      ; BH = tens digit
    mov bl, ah      ; BL = units digit

    ; Display tens digit
    add bh, 30h     ; Convert to ASCII
    mov dl, bh
    mov ah, 02h
    int 21h

    ; Display units digit
    add bl, 30h     ; Convert to ASCII
    mov dl, bl
    mov ah, 02h
    int 21h

    pop dx
    pop bx
    pop ax
    ret
Display_Number ENDP
Compare_Strings PROC
    ; Compares CX bytes from DS:SI and DS:DI
    ; Returns:
    ; - AX = 1 if all bytes match
    ; - AX = 0 if any byte does not match

    
    
    push cx

    mov ax, 1              ; Assume a match
Compare_Loop:
    mov bl, [si]
    cmp bl, [di]
    jne Compare_NoMatch
    inc si
    inc di
    loop Compare_Loop
    jmp Compare_Done

Compare_NoMatch:
    mov ax, 0              ; No match

Compare_Done:
    pop cx
    
    ret
Compare_Strings ENDP
cDisplay_newLine PROC
	mov ah,09h
	lea dx, NL
	int 21h
RET
cDisplay_newLine ENDP
cCompare_Stud_id PROC
	cCompare_Strings:
		push ax
		push bx
		push cx
		
	;compare loop
	c1Compare_Loop:
		mov al,[si]
		mov bl,[di]
		cmp al,bl
		jne cCompare_NoMatch
		inc si
		inc DI
	loop c1Compare_Loop
	
	;if all bytes matched
	pop cx
	pop bx
	pop ax
	RET
	
	cCompare_NoMatch:
		;if no match, clear ZF
		pop CX
		pop bx
		pop ax
		xor ax,ax 	;set ax to 0

RET
cCompare_Stud_id ENDP
ccompare_book_id PROC
	; SI: cReturn_book_id
    ; DI: cborrowBookId[di] or cborrowBookId2[di]
    ; CX: Length of the ID (5)
    ; Returns AL = 1 if match, AL = 0 if not
	
	push si
    push di
    push cx

    mov al, 1              ; Assume a match
ccompare_loop:
    mov ah, [si]
    cmp ah, [di]
    jne ccompare_fail
    inc si
    inc di
    loop ccompare_loop
    jmp ccompare_done

ccompare_fail:
    mov al, 0              ; No match
ccompare_done:
    pop cx
    pop di
    pop si
    


	
RET
ccompare_book_id ENDP

cCal_days_bor PROC
	mov bl,creturn_year
	sub bl,cReturnb_Borrow_year
	cmp bl,0
	je cLmonth
	
	jmp cEnd_cal
	
	cLmonth:
		mov al,creturn_month
		sub al,cReturnb_Borrow_mon
		cmp al,0
		je cLday
		
		mov ah,31
		mul ah
		add al,creturn_day
		sub al,cReturnb_Borrow_day
		mov cdays_bor,al
		
		jmp cEnd_cal
	cLday:
		mov ah,creturn_day
		sub ah,cReturnb_Borrow_day
		mov cdays_bor,ah
		
cEnd_cal:

cCalDaysOfDelay PROC
	cmp cdays_bor,14
	jge cPenalty
	
	;no penalty
	mov cdays_delay,0
	jmp cEnd_cal_delay
	
	cPenalty: 
		mov al,cdays_bor
		sub al,14
		mov cdays_delay,al
	
	cEnd_cal_delay:

RET
cCalDaysOfDelay ENDP	

RET
cCal_days_bor ENDP
cMissingBook_yes PROC
	;set cursor
		mov ah,02h
		mov bh,00
		mov dh,17 			;row
		mov dl,09 			;column
		int 10h
	
		mov ah,09h
		lea dx,cPrompt_max
		int 21h


	;set cursor
		mov ah,02h
		mov bh,00
		mov dh,18 			;row
		mov dl,09 			;column
		int 10h
	
	;Number of borrow days : 
		mov ah,09h
		lea dx,cPrompt_days_delay
		int 21h
		
		;set cursor
		mov ah,02h
		mov bh,00
		mov dh,18 			;row
		mov dl,39 			;column
		int 10h
		
		mov ah,02h
		mov dl,':'
		int 21h
		
		;display 2 digit days of borrow 
		mov ah,0
		mov al,cdays_delay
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
		
		call cDisplay_newLine
		
		;set cursor
		mov ah,02h
		mov bh,00
		mov dh,19 			;row
		mov dl,09 			;column
		int 10h
		
		;Borrow Price Per Day : cBase_price
		mov ah,09h
		lea dx,cPrompt_Price_perDay
		int 21h
		
		;set cursor
		mov ah,02h
		mov bh,00
		mov dh,19 			;row
		mov dl,39 			;column
		int 10h
		
		mov ah,02h
		mov dl,':'
		int 21h
		
		;display 2 digit base price 
		mov ah,09h
		lea dx,RM 
		int 21h
		
		mov ah,0
		mov al,cBase_price
		div ten
		mov bx,ax
		
		mov ah,02h
		mov dl,bl
		add dl,30h
		int 21h
		
		mov ah,02h
		mov dl,'.'
		int 21h
		
		mov ah,02h
		mov dl,bh
		add dl,30h
		int 21h
		
		mov ah,02h
		mov dl,0
		add dl,30h
		int 21h
		
		call cDisplay_newLine
		
		;set cursor
		mov ah,02h
		mov bh,00
		mov dh,20 			;row
		mov dl,09 			;column
		int 10h
		
		;Book Price : cprompt_book_price
		mov ah,09h
		lea dx,cprompt_book_price
		int 21h
		
		;set cursor
		mov ah,02h
		mov bh,00
		mov dh,20 			;row
		mov dl,39 			;column
		int 10h
		
		mov ah,02h
		mov dl,':'
		int 21h
		
		mov ah,09h
		lea dx,RM
		int 21h
		
		;display 2 digit return month
		mov ah,0
		mov al,cReturnb_book_price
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
		lea dx,cDotZero
		int 21h
		
		call cDisplay_newLine
		
		;set cursor
		mov ah,02h
		mov bh,00
		mov dh,21 			;row
		mov dl,09 			;column
		int 10h
		
		;Total Amount Fined :
		mov ah,09h
		lea dx,cPrompt_Amount
		int 21h
		
		;set cursor
		mov ah,02h
		mov bh,00
		mov dh,21 			;row
		mov dl,39 			;column
		int 10h
		
		mov ah,02h
		mov dl,':'
		int 21h
		
		call cCal_AmountFined2
		
		call cDisplay_newLine
RET
cMissingBook_yes ENDP

cSetCursor_front PROC
	mov ah,02h
	mov bh,00
	mov dh,01
	mov dl,09
	int 10h
RET
cSetCursor_front ENDP
cClearScreen PROC
	;clear screen 
	mov ah, 06h       ; Scroll up function (AH = 06h)
	mov al, 00h       ; Scroll entire window
	mov bh, 07h       ; Attribute (color: 07h for white on black)
	mov cx, 0000h     ; Upper left corner of the screen (row 0, column 0)
	mov dx, 184Fh     ; Lower right corner of the screen (row 24, column 79)
	int 10h           ; BIOS video interrupt
RET
cClearScreen ENDP

cMissingBook_No PROC

	;set cursor
		mov ah,02h
		mov bh,00
		mov dh,17 			;row
		mov dl,09 			;column
		int 10h
	
		mov ah,09h
		lea dx,cPrompt_max
		int 21h


	;set cursor
		mov ah,02h
		mov bh,00
		mov dh,18 			;row
		mov dl,09 			;column
		int 10h
		
	;Number of borrow days :
		mov ah,09h
		lea dx,cPrompt_days_delay
		int 21h
		
		;set cursor
		mov ah,02h
		mov bh,00
		mov dh,18 			;row
		mov dl,39 			;column
		int 10h
		
		mov ah,02h
		mov dl,':'
		int 21h
		
		;display 2 digit days of borrow 
		mov ah,0
		mov al,cdays_delay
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
		
		call cDisplay_newLine
		
		;set cursor
		mov ah,02h
		mov bh,00
		mov dh,19 			;row
		mov dl,09 			;column
		int 10h
		
		;Borrow Price Per Day : cReturnb_book_price
		mov ah,09h
		lea dx,cPrompt_Price_perDay
		int 21h
		
		;set cursor
		mov ah,02h
		mov bh,00
		mov dh,19 			;row
		mov dl,39 			;column
		int 10h
		
		mov ah,02h
		mov dl,':'
		int 21h
		
		;display 2 digit base price 
		mov ah,09h
		lea dx,RM 
		int 21h
		
		mov ah,0
		mov al,cBase_price
		div ten
		mov bx,ax
		
		mov ah,02h
		mov dl,bl
		add dl,30h
		int 21h
		
		mov ah,02h
		mov dl,'.'
		int 21h
		
		mov ah,02h
		mov dl,bh
		add dl,30h
		int 21h
		
		mov ah,02h
		mov dl,0
		add dl,30h
		int 21h
		
		call cDisplay_newLine
		
		;set cursor
		mov ah,02h
		mov bh,00
		mov dh,20 			;row
		mov dl,09 			;column
		int 10h
		
		;Total Amount Fined :
		mov ah,09h
		lea dx,cPrompt_Amount
		int 21h	
		
		;set cursor
		mov ah,02h
		mov bh,00
		mov dh,20 			;row
		mov dl,39 			;column
		int 10h
		
		mov ah,02h
		mov dl,':'
		int 21h
		
		call cCal_AmountFined
		
		call cDisplay_newLine
RET
cMissingBook_No ENDP
cCal_AmountFined PROC
	
	;Calculate amount of fined 
	mov al,cBase_price
	mov bl,cdays_delay
	
	mul bl
	mov cAmount_Fined,ax 
	
	;if 100, display 3 digit 
	cmp cAmount_Fined,100
	jge c2Display3
	
	;display 2 digit amount fined 
		
		mov ax,cAmount_Fined
		div ten
		mov bx,ax
		
		mov ah,09h
		lea dx,RM
		int 21h
		
		mov ah,02h
		mov dl,bl
		add dl,30h
		int 21h
		
		
		
		jmp cEnd_Cal1
	
	c2Display3:
		mov ax,cAmount_Fined
		div hun
		mov cl,al 		;cl store first digit
		
		mov al,ah
		mov ah,0
		div ten
		mov bx,ax 		;bh store third digit, bl store second digit
		
		mov ah,09h
		lea dx,RM
		int 21h
		
		mov ah,02h
		mov dl,cl
		add dl,30h
		int 21h
		
		MOV AH,02H
		MOV DL,BL
		ADD DL,30H
		INT 21H
	
		
		jmp cEnd_cal1
		
		
		
		
	cEnd_Cal1:
		mov ah,02h
		mov dl,'.'
		int 21h
		
		mov ah,02h
		mov dl,bh
		add dl,30h
		int 21h
		
		mov ah,02h
		mov dl,0
		add dl,30h
		int 21h
RET
cCal_AmountFined ENDP
cCal_AmountFined2 PROC
	;Calculate amount of fined 
	mov al,cBase_price
	mov bl,cdays_delay
	
	mul bl 				;ax = cAmount_Fined
	div ten
	mov ch,ah 			;ch store remainder
	mov cl,al 			;cl store quotient
	
	add cl,cReturnb_book_price
	
	mov ah,0
	mov al,cl
	div ten 
	mov bx,ax
	
	;display 
	mov ah,09h
	lea dx,RM
	int 21h
	
	MOV AH,02H
	MOV DL,BL
	ADD DL,30H
	INT 21H

	MOV AH,02H
	MOV DL,BH
	ADD DL,30H
	INT 21H
	
	MOV AH,02H
	MOV DL,'.'
	INT 21H
	
	MOV AH,02H
	MOV DL,ch
	ADD DL,30H
	INT 21H
	
	MOV AH,02H
	MOV DL,0
	ADD DL,30H
	INT 21H
	
	
	
RET
cCal_AmountFined2 ENDP
cSys_return_date PROC
	MOV AH,2AH    ; To get System Date
	INT 21H
	MOV AL,DL     ; Day is in DL
	mov creturn_day, dl ;store day to do calculation
	AAM
	MOV BX,AX
	CALL cSys_return_date_display

	MOV DL,'/'
	MOV AH,02H    ; To Print / in DOS
	INT 21H


	MOV AH,2AH    ; To get System Date
	INT 21H
	MOV AL,DH     ; Month is in DH
	mov creturn_month,dh ;store month to do calculation
	AAM
	MOV BX,AX
	CALL cSys_return_date_display

	MOV DL,'/'    ; To Print / in DOS
	MOV AH,02H
	INT 21H


	MOV AH,2AH    ; To get System Date
	INT 21H
	sub cx,2000
	mov creturn_year,cl ; store year to do calculation
	add cx,2000
	ADD CX,0F830H ; To negate the effects of 16bit value,
	MOV AX,CX     ; since AAM is applicable only for AL (YYYY -> YY)
	AAM
	MOV BX,AX
	CALL cSys_return_date_display
RET
cSys_return_date ENDP
cSys_return_date_display PROC
	MOV DL,BH      ; Since the values are in BX, BH Part
	ADD DL,30H     ; ASCII Adjustment

	MOV AH,02H     ; To Print in DOS
	INT 21H

	MOV DL,BL      ; BL Part 
	ADD DL,30H     ; ASCII Adjustment

	MOV AH,02H     ; To Print in DOS
	INT 21H

RET
cSys_return_date_display ENDP
cReturn_book_func PROC

	call cread_student
	
	call cread_book
	call cread_borrow
	; Initialize indices



	CALL cDesign 							;display design
	
	call cBook_id
RET
creturn_book_func ENDP