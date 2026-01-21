#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include"function.h"   

//----------------Register Check--------------------------------------

int is_register(const char *s)
{
	const char *regs[] = {"eax","ebx","ecx","edx","esi","edi","esp","ebp"};
	for(int i = 0;i<8;i++)
	{
		if(strcmp(s,regs[i]) == 0)
			return 1;
	}
	return 0;
}

//-----------Registers and there values------------------------------

int getRegisterCode(const char *reg)
{
	if(strcmp(reg,"eax")==0)return 0b000;
	if(strcmp(reg,"ecx")==0)return 0b001;
	if(strcmp(reg,"edx")==0)return 0b010;
	if(strcmp(reg,"ebx")==0)return 0b011;
	if(strcmp(reg,"esp")==0)return 0b100;
	if(strcmp(reg,"ebp")==0)return 0b101;
	if(strcmp(reg,"esi")==0)return 0b110;
	if(strcmp(reg,"edi")==0)return 0b111;
	return -1;
}


//------------Scale bits------------------------------

int getScaleBits(int scale)
{
	switch (scale)
	{
	
		case 1:return 0b00;
		case 2:return 0b01;
		case 4:return 0b10;
		case 8:return 0b11;
		default:return -1;
	}
}

//Function to detects if operand is an memory
int is_memory(const char *s)
{	if(!s) return 0;

	int len = strlen(s);
	if(len<3) return 0;
	return (s[0] == '[' && s[len-1] == ']');	
}
//To remove the bracket from e.g [ebx]
void extract_register(const char *mem ,char *out)
{

	const char *start = strchr(mem,'[');
	const char *end  = strchr(mem,']');

	if(start && end && end > start)
	{
		strncpy(out,start+1,end-start-1);
		out[end - start -1]='\0';
	}
	else
	{
		strcpy(out,mem);
	}
	
}

// Parse  SIB

int parse_sib(const char *mem,char *base,char *index,int *scale)

{
	const char *start = strchr(mem,'[');
	const char *end  = strchr(mem,']');

	if(!start || !end || end<=start) return 0;

	char inside[64];
    strncpy(inside, start + 1, end - start - 1);
    inside[end - start - 1] = '\0';

    char *plus = strchr(inside, '+');
    if (!plus) return 0;

    *plus = '\0';
    strcpy(base, inside);

    char *mul = strchr(plus + 1, '*');
    if (!mul) return 0;

    *mul = '\0';
    strcpy(index, plus + 1);
    *scale = atoi(mul + 1);  

    trim(base);
    trim(index);
    to_lowercase(base);
    to_lowercase(index);

	if(*scale != 1 && *scale != 2 &&*scale != 4 && *scale != 8 )
	return 0;


return 1;
}



// Mov IMMEDIATE CHECK FUNCTION

int is_immediate(const char *s)
{
    if (!s || !*s) return 0;
    if (isdigit(s[0]) || (s[0] == '-' && isdigit(s[1])) || (s[0]=='0' && (s[1]=='x' || s[1]=='X')))
        return 1;
    return 0;
}


void trim(char *s) {
    if (!s) return;
    int len = strlen(s);
    // remove trailing spaces/newlines
    while (len > 0 && (s[len-1] == '\n' || s[len-1] == '\r' || s[len-1] == ' ' || s[len-1] == '\t'))
        s[--len] = '\0';
    // remove leading spaces
    int i = 0;
    while (s[i] == ' ' || s[i] == '\t')
        i++;
    if (i > 0)
        memmove(s, s + i, strlen(s + i) + 1);
}

void to_lowercase(char *s) {
    if (!s) return;
    for (int i = 0; s[i]; i++)
        s[i] = tolower((unsigned char)s[i]);
}


//---------------INSTRUCTION FUNCTIONS ---------------------------------

//--------------- MOV FUNCTION-------------------------------

void use_mov(char *op1,char *op2)
{
	if(is_register(op1) && is_register(op2))
	{
		unsigned char opcode = 0x89;

		int reg_bit = getRegisterCode(op2);
		int rm_bit = getRegisterCode(op1);
		int mod_bit = 0b11;

		if(reg_bit == -1 || rm_bit == -1)
		{
			printf("Invalid register..");
			return;
		}

		unsigned char modrm = (mod_bit<<6)|(reg_bit<<3)|rm_bit;
		printf("%02X%02X \t\t mov %s,%s  \n",opcode, modrm,op1,op2 );
	}
	
	//CASE 2 REGISTER [BASE+INDEX*SCALE]

	else if(is_register(op1) && is_memory(op2))
	{

		char base[10];
		char index[10];
		int scale = 1;
		
		if(parse_sib(op2,base,index, &scale))
		{
			unsigned char opcode = 0x8B;
			int reg_field = getRegisterCode(op1);
			int base_field = getRegisterCode(base);
			int index_field = getRegisterCode(index);
			int scale_bit = getScaleBits(scale); 

			if(scale_bit == -1)
		{
			printf("Invalid scale value ..\n");
			return;
		}

		if(reg_field == -1 || index_field == -1 || base_field == -1)
		{
			printf("Invalid Register in SIB...");
			return;
		}

		int mod = 0x00;
		int rm = 0x04;


		unsigned char modrm = (mod << 6)|(reg_field << 3) | rm;
		unsigned char sib = (scale_bit << 6)|(index_field << 3)|base_field;

		printf("%02X%02X%02X\t\t mov %s,[%s+%s*%d]\n",opcode,modrm,sib,op1,base,index,scale);


		}

	}

	// CASE 3 REGISTER , IMM32

	else if (is_register(op1) && is_immediate(op2))
	{
		
		int reg_code = getRegisterCode(op1);
		if(reg_code == -1)
		{
			printf("Invalid Register....");
			return ;
		}
		unsigned char opcode = 0xB8 + reg_code;

		
		trim(op2);
		long imm_val = (int) strtol(op2,NULL,0);
		unsigned char imm_bytes[4];

		imm_bytes[0] = imm_val & 0xFF;
		imm_bytes[1] = (imm_val >> 8) & 0xFF;
		imm_bytes[2] = (imm_val >>16) & 0xFF;
		imm_bytes[3] = (imm_val >>24) & 0xFF;


		printf("%02X%02X%02X%02X%02X\t mov %s,%s\n",opcode,imm_bytes[0],
			imm_bytes[1],imm_bytes[2],imm_bytes[3],op1,op2);


	
	}
	
	else
	printf("\n Invalid Instruction ...");
}

//---------------ADD FUNCTION----------------------------------

void use_add(char *op1,char *op2)
{

	trim(op1);
	trim(op2);
	to_lowercase(op1);
	to_lowercase(op2);
	
	//CASE 1 : REGISTER REGISTER

	if(is_register(op1) && is_register(op2))
	{
		unsigned char opcode = 0x01;
		int reg_bit = getRegisterCode(op2);
		int rm_bit = getRegisterCode(op1);
		int mod_bit = 0b11;

		if(reg_bit == -1 || rm_bit == -1)
		{
			printf("Invalid register..");
			return;
		}
		unsigned char modrm = (mod_bit<<6)|(reg_bit<<3)|rm_bit;
		printf("%02X%02X \t\t add %s,%s  \n",opcode, modrm,op1,op2 );
	}

	//CASE 2 REGISTER [BASE+INDEX*SCALE]

	else if(is_register(op1) && is_memory(op2))
	{

		char base[10];
		char index[10];
		int scale = 1;
		
		if(parse_sib(op2,base,index, &scale))
		{
			unsigned char opcode = 0x03;
			int reg_field = getRegisterCode(op1);
			int base_field = getRegisterCode(base);
			int index_field = getRegisterCode(index);
			int scale_bit = getScaleBits(scale); 

			if(scale_bit == -1)
		{
			printf("Invalid scale value ..\n");
			return;
		}

		if(reg_field == -1 || index_field == -1 || base_field == -1)
		{
			printf("Invalid Register in SIB...");
			return;
		}

		int mod = 0x00;
		int rm = 0x04;


		unsigned char modrm = (mod << 6)|(reg_field << 3) | rm;
		unsigned char sib = (scale_bit << 6)|(index_field << 3)|base_field;

		printf("%02X%02X%02X\t\t add %s,[%s+%s*%d]\n",opcode,modrm,sib,op1,base,index,scale);


		}
	//CASE 3  REGISTER [REGISTER]
	else if (is_register(op1) && is_memory(op2))
	{
		char mem_reg[10];
		extract_register(op2,mem_reg);

		unsigned char opcode = 0x03;

		int reg_field = getRegisterCode(op1);
		int rm_field = getRegisterCode(mem_reg);
		int mod_bit = 0b00;

		if(reg_field == -1 || rm_field == -1)
		{
			printf("Invalid Register..");
			return;
		}

		int modrm = (mod_bit << 6) | (reg_field << 3)| rm_field;
		printf("%02X%02X\t\t add %s,[%s]\n",opcode,modrm,op1,mem_reg);
		
	}

	

	//CASE 4 REGISTER IMM8
	else if (is_register(op1) && !is_register(op2))
	{
		unsigned char opcode = 0x83;
		int reg_field = 0b000;  //add ->> 000
		int rm_bit = getRegisterCode(op1);
		int mod_bit = 0b11;
		
		if(rm_bit == -1)
		{
			printf("Invalid register ..\n");
			return;
		}

		unsigned char modrm = (mod_bit << 6)|(reg_field << 3)| rm_bit;

		int imm_val = (int)strtol(op2,NULL,0);

		unsigned char imm8 = (unsigned char)imm_val;	
		
		printf("%02X%02X%02X\t\t add %s %d\n",opcode,modrm,imm8,op1,imm_val);
	}

	


	}
	
	
	
		
else
	printf("\n Invalid Instruction ...\n");
}

//--------------SUB FUNCTION---------------------------------------

void use_sub(char *op1,char *op2)

{
	if(is_register(op1) && is_register(op2))
	{
		unsigned char opcode = 0x29;
		int reg_bit = getRegisterCode(op2);
		int rm_bit = getRegisterCode(op1);
		int mod_bit = 0b11;

		if(reg_bit == -1 || rm_bit == -1)
		{
			printf("Invalid register..");
			return;
		}
		unsigned char modrm = (mod_bit<<6)|(reg_bit<<3)|rm_bit;
		printf("%02X%02X \t\t sub %s,%s  \n",opcode, modrm,op1,op2 );
	}

	//CASE 2 REGISTER [BASE+INDEX*SCALE]

	else if(is_register(op1) && is_memory(op2))
	{

		char base[10];
		char index[10];
		int scale = 1;
		
		if(parse_sib(op2,base,index, &scale))
		{
			unsigned char opcode = 0x2B;
			int reg_field = getRegisterCode(op1);
			int base_field = getRegisterCode(base);
			int index_field = getRegisterCode(index);
			int scale_bit = getScaleBits(scale); 

			if(scale_bit == -1)
		{
			printf("Invalid scale value ..\n");
			return;
		}

		if(reg_field == -1 || index_field == -1 || base_field == -1)
		{
			printf("Invalid Register in SIB...");
			return;
		}

		int mod = 0x00;
		int rm = 0x04;


		unsigned char modrm = (mod << 6)|(reg_field << 3) | rm;
		unsigned char sib = (scale_bit << 6)|(index_field << 3)|base_field;

		printf("%02X%02X%02X\t\t sub %s,[%s+%s*%d]\n",opcode,modrm,sib,op1,base,index,scale);


		}
	}
	

	//CASE 3  REGISTER [REGISTER]
	else if (is_register(op1) && is_memory(op2))
	{
		char mem_reg[10];
		extract_register(op2,mem_reg);

		unsigned char opcode = 0x02B;

		int reg_field = getRegisterCode(op1);
		int rm_field = getRegisterCode(mem_reg);
		int mod_bit = 0b00;

		if(reg_field == -1 || rm_field == -1)
		{
			printf("Invalid Register..");
			return;
		}

		int modrm = (mod_bit << 6) | (reg_field << 3)| rm_field;
		printf("%02X%02X\t\t sub %s,[%s]\n",opcode,modrm,op1,mem_reg);
		
	}

	//CASE 4 REGISTER IMM8
	else if (is_register(op1) && !is_register(op2))
	{
		unsigned char opcode = 0x83;
		int reg_field = 0b101;  //sub ->> 101
		int rm_bit = getRegisterCode(op1);
		int mod_bit = 0b11;
		
		if(rm_bit == -1)
		{
			printf("Invalid register ..\n");
			return;
		}

		unsigned char modrm = (mod_bit << 6)|(reg_field << 3)| rm_bit;

		int imm_val = (int)strtol(op2,NULL,0);

		unsigned char imm8 = (unsigned char)imm_val;	
		
		printf("%02X%02X%02X\t\t sub %s %d\n",opcode,modrm,imm8,op1,imm_val);
	}
	else
	printf("\n Invalid Instruction ...");
}

//---------------CMP FUNCTION--------------------------------------------------------
void use_cmp(char *op1,char *op2)
{
	if(is_register(op1) && is_register(op2))
	{
		unsigned char opcode = 0x39;

		int reg_bit = getRegisterCode(op2);
		int rm_bit = getRegisterCode(op1);
		int mod_bit = 0b11;

		if(reg_bit == -1 || rm_bit == -1)
		{
			printf("Invalid register..");
			return;
		}

		unsigned char modrm = (mod_bit<<6)|(reg_bit<<3)|rm_bit;
		printf("%02X%02X \t\t cmp %s,%s  \n",opcode, modrm,op1,op2 );
	}

	//CASE 2 REGISTER [BASE+INDEX*SCALE]

	else if(is_register(op1) && is_memory(op2))
	{

		char base[10];
		char index[10];
		int scale = 1;
		
		if(parse_sib(op2,base,index, &scale))
		{
			unsigned char opcode = 0x3B;
			int reg_field = getRegisterCode(op1);
			int base_field = getRegisterCode(base);
			int index_field = getRegisterCode(index);
			int scale_bit = getScaleBits(scale); 

			if(scale_bit == -1)
		{
			printf("Invalid scale value ..\n");
			return;
		}

		if(reg_field == -1 || index_field == -1 || base_field == -1)
		{
			printf("Invalid Register in SIB...");
			return;
		}

		int mod = 0x00;
		int rm = 0x04;


		unsigned char modrm = (mod << 6)|(reg_field << 3) | rm;
		unsigned char sib = (scale_bit << 6)|(index_field << 3)|base_field;

		printf("%02X%02X%02X\t\t cmp %s,[%s+%s*%d]\n",opcode,modrm,sib,op1,base,index,scale);


		}
	}

	//CASE 3  REGISTER [REGISTER]
	else if (is_register(op1) && is_memory(op2))
	{
		char mem_reg[10];
		extract_register(op2,mem_reg);

		unsigned char opcode = 0x03B;

		int reg_field = getRegisterCode(op1);
		int rm_field = getRegisterCode(mem_reg);
		int mod_bit = 0b00;

		if(reg_field == -1 || rm_field == -1)
		{
			printf("Invalid Register..");
			return;
		}

		int modrm = (mod_bit << 6) | (reg_field << 3)| rm_field;
		printf("%02X%02X\t\t cmp %s,[%s]\n",opcode,modrm,op1,mem_reg);
		
	}	


	//CASE 3 REGISTER IMM8
	else if (is_register(op1) && !is_register(op2))
	{
		unsigned char opcode = 0x83;
		int reg_field = 0b111;  //cmp ->> 111
		int rm_bit = getRegisterCode(op1);
		int mod_bit = 0b11;
		
		if(rm_bit == -1)
		{
			printf("Invalid register ..\n");
			return;
		}

		unsigned char modrm = (mod_bit << 6)|(reg_field << 3)| rm_bit;

		int imm_val = (int)strtol(op2,NULL,0);

		unsigned char imm8 = (unsigned char)imm_val;	
		
		printf("%02X%02X%02X\t\t cmp %s %d\n",opcode,modrm,imm8,op1,imm_val);
	}
}


	/* ================= PUSH ================= */
	void use_push(char *op)
	{
    if (!is_register(op))
    {
        printf("Invalid operand for push\n");
        return;
    }

    int reg = getRegisterCode(op);
    unsigned char opcode = 0x50 + reg;

    printf("%02X\t\t push %s\n", opcode, op);
}

/* ================= POP ================= */
void use_pop(char *op)
{
    if (!is_register(op))
    {
        printf("Invalid operand for pop\n");
        return;
    }

    int reg = getRegisterCode(op);
    unsigned char opcode = 0x58 + reg;

    printf("%02X\t\t pop %s\n", opcode, op);
}
// else

// 	printf("\n Invalid Instruction ...");

// }




/*
 ----  gcc assignment.c function.c -o assignment
-----  ./assignment demo.asm 
*/
