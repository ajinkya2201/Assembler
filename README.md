	
# Assembler

This code implements a  assembler  in C that processes a subset of 32-bit x86 assembly (NASM-like syntax) and produces an assembler-style listing output.

it translates assembly instructions and data declarations into their corresponding machine-code hex bytes, similar to a NASM .lst file.


# What the Tool Does

## The program reads an assembly source file ##

   ### 1. Handles .data section

    * Parses db, dw, dd directives

    * Converts numeric values into little-endian hex

    * Converts strings into ASCII hex

    * Prints output in aligned NASM-style listing format

    Example:
    input
    section .data
    a dd 10,20,30
    b dw 10,20,30
    c db 10,20,30



### 2. Handles .text section (instruction encoding)

  The tool currently supports encoding of the following x86 instructions:

mov

add

sub

cmp

#### Supported operand types:

* Register to register

* Register to memory

* Register with SIB addressing (base + index * scale)

* Register with immediate values


#### Each instruction is translated into:

* Opcode

* ModR/M byte

* SIB byte (when required)

* Immediate values (little-endian)

    Example:
    section .data

    a dd 10,20,30

    b dw 10,20,30

    c db 10,20,30

    section .text

    mov ecx,ebp

    add edi,ebx 

    sub edi,ebx

    cmp edi,ebx

    sub edi,10

    cmp edi,20

    add edi,[ebx]

    add esi,[edi+ebx*4]

    mov edi,10

    mov eax,30


    ### Output


    section .data
    0A000000140000001E000000 

    0A0014001E00                    

    0A141E                          

    89E9        

    01DF         

    29DF         

    39DF         

    83EF0A       

    83FF14       

    033B         

    03349F    

    BF0A000000   

    B81E000000   



    ### Key Concepts Implemented

    * Little-endian encoding for immediates and data

    * Opcode selection based on instruction and operand order

    * ModR/M byte generation

    * SIB byte parsing (base + index * scale)

    * Directive filtering

    * Skips global, extern, section, and labels (main:)


    * Safe token handling (fixes strtok() mutation bug)

    ### Conclusion 

    This code  demonstrates how assembly language constructs are translated into machine-level representations. By implementing a subset of the x86 instruction set and data directives, the tool provides practical insight into instruction encoding, little-endian data representation, and assembler listing generation. The work lays a strong foundation for understanding how real assemblers operate internally.
