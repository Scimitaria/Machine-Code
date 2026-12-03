#include "parser.h"

int current_size=0;

#if defined(__x86_64__) || defined(_M_X64) || defined(__i386__) || defined(_M_IX86)
    u_int8_t* parse_hex(char* fpath){
        //open as binary
        FILE *file = fopen(fpath, "r");
        if (file == NULL) perror("Error opening file");

        current_size = 0;
        u_int8_t* machine_code = malloc(sizeof(u_int8_t)*current_size);

        char c = '\0';
        char str[20] = "";
        while(c!=EOF){
            c = getc(file);
            if(c=='#') skipLine(file);//comment
            else if (!isspace((unsigned char)c) && c != EOF) {
                size_t len = strlen(str);
                if (len < sizeof(str) - 1) {
                    str[len] = c;
                    str[len + 1] = '\0';
                }
            }
            else{
                //don't append empty
                if(strcmp(str,"")==0) continue;

                //append
                current_size++;
                machine_code = realloc(machine_code, current_size * sizeof(u_int8_t));
                machine_code[current_size-1]=(u_int8_t)strtoul(str,NULL,16);

                //reset string
                str[0] = '\0';

                //print_binary(machine_code[current_size-1],0);
            }
        }

        fclose(file);
        return machine_code;
    }

    u_int8_t parse_binary_op(FILE* file){
        u_int8_t code = 0;

        int i=7;
        while(i>=0){
            char c = peek(file);
            if(isspace(c)){
                //skip whitespace
                getc(file);
                continue;
            }
            if((c==EOF)||(c=='\n')||(c=='#')) return code;
            switch(getc(file)){
                case '1': code |= (1<<i);break;
                case '0': break;
                default: 
									perror("Non-binary character");
									exit(EXIT_FAILURE);
            }
            i--;
        }
        return code;
    }
    u_int8_t* parse_binary(char *fpath){
        FILE *file = fopen(fpath, "r");
        if (file == NULL) perror("Error opening file");

        current_size = 0;
        u_int8_t* machine_code = malloc(sizeof(u_int8_t)*current_size);

        char c = peek(file);
        while(c!=EOF){
            if(c=='#'){
                //comment
                skipLine(file);
                c = peek(file);
                continue;
            }
            if(isspace(c)||c=='\n'){
                //not binary
                getc(file);
                c = peek(file);
                continue;
            }
            u_int8_t code = parse_binary_op(file);

            current_size++;
            machine_code = realloc(machine_code, current_size * sizeof(u_int8_t));
            machine_code[current_size-1] = code;

            //printf("%c, %d\n", c, current_size);
            //print_binary(code,0);
            c = peek(file);
        }
        fclose(file);
        return machine_code;
    }

    u_int8_t* parse(char* fpath){
        FILE *file = fopen(fpath, "r");
        
        char c = peek(file);
        while(c!=EOF){
            if(c=='#'){
                //comment
                skipLine(file);
                c = peek(file);
                continue;
            }
            if(isspace(c)||c=='\n'){
                //not binary
                getc(file);
                c = peek(file);
                continue;
            }
            if(getc(file)=='0'&&tolower(peek(file))=='x') {
                fclose(file);
                return parse_hex(fpath);
            }
            break;
        }
        fclose(file);
        return parse_binary(fpath);
    }

#else //ARM
    u_int32_t* parse_hex(char* fpath){
        //open as binary
        FILE *file = fopen(fpath, "r");
        if (file == NULL) perror("Error opening file");

        current_size = 0;
        u_int32_t* machine_code = malloc(sizeof(u_int32_t)*current_size);

        char c = '\0';
        char str[20] = "";
        while(c!=EOF){
            c = getc(file);
            if(c=='#') skipLine(file);//comment
            else if (!isspace((unsigned char)c) && c != EOF) {
                size_t len = strlen(str);
                if (len < sizeof(str) - 1) {
                    str[len] = c;
                    str[len + 1] = '\0';
                }
            }
            else{
                //don't append empty
                if(strcmp(str,"")==0) continue;

                //append
                current_size++;
                machine_code = realloc(machine_code, current_size * sizeof(u_int32_t));
                machine_code[current_size-1]=(u_int32_t)strtoul(str,NULL,16);

                //reset string
                str[0] = '\0';

                //print_binary(machine_code[current_size-1],0);
            }
        }

        fclose(file);
        return machine_code;
    }

    u_int32_t parse_binary_op(FILE* file){
        u_int32_t code = 0b00000000000000000000000000000000;

        int i=31;
        while(i>=0){
            char c = peek(file);
            if(isspace(c)){
                //skip whitespace
                getc(file);
                continue;
            }
            if((c==EOF)||(c=='\n')||(c=='#')) return code;
            switch(getc(file)){
                case '1': code |= (1<<i);break;
                case '0': break;
                default: perror("Non-binary character");
            }
            i--;
        }
        return code;
    }
    u_int32_t* parse_binary(char *fpath){
        FILE *file = fopen(fpath, "r");
        if (file == NULL) perror("Error opening file");

        current_size = 0;
        u_int32_t* machine_code = malloc(sizeof(u_int32_t)*current_size);

        char c = peek(file);
        while(c!=EOF){
            if(c=='#'){
                //comment
                skipLine(file);
                c = peek(file);
                continue;
            }
            if(isspace(c)||c=='\n'){
                //not binary
                getc(file);
                c = peek(file);
                continue;
            }
            u_int32_t code = parse_binary_op(file);

            current_size++;
            machine_code = realloc(machine_code, current_size * sizeof(u_int32_t));
            machine_code[current_size-1] = code;

            //printf("%c, %d\n", c, current_size);
            //print_binary(code,0);
            c = peek(file);
        }
        fclose(file);
        return machine_code;
    }

    u_int32_t* parse(char* fpath){
        FILE *file = fopen(fpath, "r");
        
        char c = peek(file);
        while(c!=EOF){
            if(c=='#'){
                //comment
                skipLine(file);
                c = peek(file);
                continue;
            }
            if(isspace(c)||c=='\n'){
                //not binary
                getc(file);
                c = peek(file);
                continue;
            }
            if(getc(file)=='0'&&tolower(peek(file))=='x') {
                fclose(file);
                return parse_hex(fpath);
            }
            break;
        }
        fclose(file);
        return parse_binary(fpath);
    }
#endif
