#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void gerar(unsigned int T, int E, int m, int M);

int main(int argc, char** argv) {
    static const char* ajuda = 
            "--help\n"
            "> ajuda.\n"
            "--gerar\n"
            "> gerar a senha no modo padrao. (M=1, m=1, E=1)\n"
            "--gerar -T <1-256>\n"
            "> definir o tamanho da senha. (padrao=16)\n"
            "--gerar -M <1-0>\n"
            "> ativar ou nao, letras maiusculas.\n"
            "--gerar -m <1-0>\n"
            "> ativar ou nao, letras minusculas.\n"
            "--gerar -E <1-0>\n"
            "> ativar ou nao, caracteres especiais.\n"
            "Ex: --gerar -T 12 -M 1 -m 0 -E 1\n"
            "> gerar senha de tamanho 12, maiusculas sim, minusculas nao e especiais sim.\n"; 
    
    srand(time(NULL));
    
    if (argv[1] && strcmp(argv[1], "--help") == 0) {
        printf("%s", ajuda);
        return 0;
    }
    
    else if (argc > 1 && strcmp(argv[1], "--gerar") == 0) {
        int T = 16; int E = 1; int M = 1; int m = 1;
        for (int i = 2; i < argc; i++) {
            if (strcmp(argv[i], "-T") == 0) {
                if (i + 1 >= argc) { printf("faltou valor para -T\n"); return 1; }
                T = atoi(argv[i + 1]);
                if (T < 1 || T > 256) {
                    printf("Tamanho invalido. Use 1 a 256.\n");
                    return 1;
                }   
            }
            else if (strcmp(argv[i], "-E") == 0) {
                if (i + 1 >= argc) { printf("faltou valor para -E\n"); return 1; }
                E = atoi(argv[i + 1]);
                if (E != 0 && E != 1) { printf("-E deve ser 0 ou 1\n"); return 1; }
            }
            else if (strcmp(argv[i], "-M") == 0) {
                if (i + 1 >= argc) { printf("faltou valor para -M\n"); return 1; }
                M = atoi(argv[i + 1]);
                if (M != 0 && M != 1) { printf("-M deve ser 0 ou 1\n"); return 1; }
            }
            else if (strcmp(argv[i], "-m") == 0) {
                if (i + 1 >= argc) { printf("faltou valor para -m\n"); return 1; }
                m = atoi(argv[i + 1]);
                if (m != 0 && m != 1) { printf("-m deve ser 0 ou 1\n"); return 1; }
            }
        }
        gerar(T, E, m, M);
    }
    
    else {
        printf("Use um argumento :/\n");
        return 1;
    } 
 
    return 0;
}

void gerar(unsigned int T, int E, int m, int M) {
    const char esp[] = {'!', '@', '#', '$', '%', '&', '*'};
    const size_t qtd_esp = sizeof(esp) / sizeof(esp[0]);

    const int az_min = 97, az_max = 122;
    const int AZ_min = 65, AZ_max = 90;

    int grupos[3];
    size_t qtd_grupos = 0;

    // Compacta só os grupos ativos em grupos[]. qtd_grupos vira o total ativo.
    if (E == 1) grupos[qtd_grupos++] = 1;
    if (m == 1) grupos[qtd_grupos++] = 2;
    if (M == 1) grupos[qtd_grupos++] = 3;      

    if (qtd_grupos == 0) {
        printf("Nenhum tipo de caractere ativado.\n");
        return;
    }

    for (unsigned int i = 0; i < T; i++) {
        int tipo = grupos[rand() % qtd_grupos];
        char c;

        switch (tipo) {
            case 1:
                c = esp[rand() % qtd_esp];
                break;
            case 2:
                c = (char)(rand() % (az_max - az_min + 1) + az_min);
                break;
            case 3:
                c = (char)(rand() % (AZ_max - AZ_min + 1) + AZ_min);
                break;
            default:
                c = '?';
                break;
        }

        putchar(c);
    }

    putchar('\n');
}