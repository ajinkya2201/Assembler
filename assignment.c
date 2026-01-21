#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "function.h"

void print_le(long val, int size)
{
    for (int i = 0; i < size; i++)
        printf("%02X", (unsigned char)((val >> (8 * i)) & 0xFF));
}

int main(int argc ,char *argv[])
{
    if(argc < 2)
    {
        printf("Usage: %s <filename.asm>\n",argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1],"r");
    if(!fp)
    {
        perror("Error in opening File...");
        return 1;
    }

    char line[256];
    int in_text_section = 0;
    int in_data_section = 0;

    while(fgets(line,sizeof(line),fp))
    {
        trim(line);
        if(line[0] == '\0') continue;

        //---------- section detection ----------
        if (strstr(line,"section .data"))
        {
            in_data_section = 1;
            in_text_section = 0;
            printf("section .data\n");
            continue;
        }

        if (strstr(line,"section .text") || strstr(line,"main:"))
        {
            in_text_section = 1;
            in_data_section = 0;
            continue;
        }

        // ---------- DATA SECTION  ----------


        if (in_data_section)
        {
            char hexbuf[128] = {0};
            int hexlen = 0;

            char *label = strtok(line," \t");
            char *type  = strtok(NULL," \t");
            char *vals  = strtok(NULL,"\n");

            if (!label || !type || !vals) continue;
            trim(vals);

            
            char vals_copy[128];
            strcpy(vals_copy, vals);

           
            if (vals[0] != '"')
            {
                int size =
                    (strcmp(type,"dd")==0) ? 4 :
                    (strcmp(type,"dw")==0) ? 2 : 1;

                char *v = strtok(vals_copy,",");
                while (v)
                {
                    long n = strtol(v,NULL,0);
                    for (int i = 0; i < size; i++)
                {
                         hexlen += sprintf(hexbuf + hexlen, "%02X",
                        (unsigned char)((n >> (8*i)) & 0xFF));
                }

                    v = strtok(NULL,",");
                }
            }
            
            else
            {
                for (int i = 1; vals[i] && vals[i] != '"'; i++)
                hexlen += sprintf(hexbuf + hexlen, "%02X",
                    (unsigned char)vals[i]);
  
            }

            printf("%-32s %s %s %s\n", hexbuf, label, type, vals);

            continue;
        }

        // ---------- TEXT SECTION  ---------- 
        if (!in_text_section) continue;

        char *token = strtok(line," ,\t\n");
        if(!token) continue;

        /* ----- skip assembler directives ----- */
        if (strcmp(token, "global") == 0 ||
        strcmp(token, "extern") == 0 ||
        strcmp(token, "section") == 0)
        {
            continue;   
        }

int len = strlen(token);
if (token[len-1] == ':')
{
continue;
}


        if(strcmp(token,"mov")==0)
        {
            char *op1 = strtok(NULL," ,\t\n");
            char *op2 = strtok(NULL," ,\t\n");
            if(op1 && op2)
            {
                trim(op1); trim(op2);
                to_lowercase(op1); to_lowercase(op2);
                use_mov(op1,op2);
            }
        }
        else if(strcmp(token,"add")==0)
        {
            char *op1 = strtok(NULL," ,\t\n");
            char *op2 = strtok(NULL," ,\t\n");
            if(op1 && op2)
            {
                trim(op1); trim(op2);
                to_lowercase(op1); to_lowercase(op2);
                use_add(op1,op2);
            }
        }
        else if(strcmp(token,"sub")==0)
        {
            char *op1 = strtok(NULL," ,\t\n");
            char *op2 = strtok(NULL," ,\t\n");
            if(op1 && op2)
            {
                trim(op1); trim(op2);
                to_lowercase(op1); to_lowercase(op2);
                use_sub(op1,op2);
            }
        }
        else if(strcmp(token,"cmp")==0)
        {
            char *op1 = strtok(NULL," ,\t\n");
            char *op2 = strtok(NULL," ,\t\n");
            if(op1 && op2)
            {
                trim(op1); trim(op2);
                to_lowercase(op1); to_lowercase(op2);
                use_cmp(op1,op2);
            }
        }


        else if(strcmp(token,"push")==0)
{
    char *op = strtok(NULL," ,\t\n");
    if(op)
    {
        trim(op);
        to_lowercase(op);
        use_push(op);
    }
}

else if(strcmp(token,"pop")==0)
{
    char *op = strtok(NULL," ,\t\n");
    if(op)
    {
        trim(op);
        to_lowercase(op);
        use_pop(op);
    }
}

        else
            printf("Unknown instruction: %s\n",token);

            
    }

    fclose(fp);
    return 0;
}
