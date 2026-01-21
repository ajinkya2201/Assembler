

        section .data
        a dd 10,20,30
        b dw 10,20,30
        c db 10,20,30

        section .text
        global main

main:
        mov ecx,ebp
        add edi,ebx
        sub edi,ebx
        cmp edi,ebx

       
        
        sub edi,10
        cmp edi,20


        add edi,[ebx]
        add ecx,[ebx]
        add eax,[ebx]
        add esi,[ebx]
        add ebx,[ebx]


        sub edi,[ebx]
        sub ecx,[ebx]
        sub eax,[ebx]

        cmp edi,[ebx]

        add esi,[edi+ebx*8]
        add esi,[edi+ebx*4]
        add esi,[edi+ebx*2]
        add esi,[edi+ebx*1]

        mov edi,10
        mov ebx,20
        mov eax,30

        mov edi,[ebx+ecx*2]
        sub edi,[ebx+ecx*2]
        cmp edi,[ebx+ecx*2]
	push eax
	push ecx
	push edx
	pop eax
	pop ecx
	pop edx


       
        
