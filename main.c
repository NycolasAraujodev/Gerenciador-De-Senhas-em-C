#include <stdio.h>     // funcoes de entrada e saida 
#include <string.h>    //funcoes de manipulacao de string 

#define MAX 100
#define ARQUIVO "senhas.txt"

struct Credencial{
    char servico[50];
    char usuario[50];
    char senha[50];
};

void exibirMenu(){
    printf("\n====== Gerenciador de Senhas =====\n");
    printf("[1]- Cadastrar Nova Senha\n[2]- Listar Senhas\n[3]- Deletar Senha\n[0]- Sair\n");
    printf("\nEscolha uma opcao: ");
}

void tirarEnter(char *str){
    // fgets sempre deixa o \n no final, entao tiro aqui
    str[strcspn(str, "\n")] = '\0';
}

int carregarDoArquivo(struct Credencial credenciais[]){
    FILE *arq = fopen(ARQUIVO, "r");
    if(arq == NULL) return 0; // primeira vez rodando, ainda nao tem arquivo

    int total = 0;
    while(total < MAX && fgets(credenciais[total].servico, 50, arq) &&
          fgets(credenciais[total].usuario, 50, arq) &&
          fgets(credenciais[total].senha, 50, arq)){
        tirarEnter(credenciais[total].servico);
        tirarEnter(credenciais[total].usuario);
        tirarEnter(credenciais[total].senha);
        total++;
    }
    fclose(arq);
    return total;
}

void salvarNoArquivo(struct Credencial credenciais[], int total){
    FILE *arq = fopen(ARQUIVO, "w");
    if(arq == NULL){
        printf("Deu erro ao salvar :(\n");
        return;
    }
    for(int i = 0; i < total; i++){
        fprintf(arq, "%s\n%s\n%s\n", credenciais[i].servico, credenciais[i].usuario, credenciais[i].senha);
    }
    fclose(arq);
}

int main(){
    int opcao;
    struct Credencial credenciais[MAX];
    int total = carregarDoArquivo(credenciais);

    do{
        exibirMenu();
        scanf("%d", &opcao);
        while(getchar() != '\n');

        switch(opcao){

            case 1:
                if(total >= MAX){
                    printf("Limite de senhas atingido!\n");
                    break;
                }

                printf("Digite o servico: ");
                fgets(credenciais[total].servico, 50, stdin);
                tirarEnter(credenciais[total].servico);

                printf("Digite o usuario: ");
                fgets(credenciais[total].usuario, 50, stdin);
                tirarEnter(credenciais[total].usuario);

                printf("Digite a senha: ");
                fgets(credenciais[total].senha, 50, stdin);
                tirarEnter(credenciais[total].senha);

                total++;
                salvarNoArquivo(credenciais, total);
                printf("Sua Credencial foi cadastrada com sucesso!\n");
                break;

            case 2:
                if(total == 0){
                    printf("Nenhuma senha cadastrada ainda.\n");
                    break;
                }
                for(int i = 0; i < total; i++){
                    printf("[%d] Servico: %s | Usuario: %s | Senha: %s\n",
                        i + 1, credenciais[i].servico, credenciais[i].usuario, credenciais[i].senha);
                }
                break;

            case 3: {
                if(total == 0){
                    printf("Nenhuma senha cadastrada ainda.\n");
                    break;
                }

                for(int i = 0; i < total; i++){
                    printf("[%d] Servico: %s | Usuario: %s\n", i + 1, credenciais[i].servico, credenciais[i].usuario);
                }

                printf("Qual numero quer deletar? (0 pra cancelar): ");
                int n;
                scanf("%d", &n);
                while(getchar() != '\n');

                if(n == 0){
                    printf("Cancelado.\n");
                    break;
                }
                if(n < 1 || n > total){
                    printf("Numero invalido!\n");
                    break;
                }

                // desloca tudo uma posicao pra tras a partir do que foi deletado
                for(int i = n - 1; i < total - 1; i++){
                    credenciais[i] = credenciais[i + 1];
                }
                total--;
                salvarNoArquivo(credenciais, total);
                printf("Deletado com sucesso!\n");
                break;
            }

            case 0:
                printf("Saindo do gerenciador. Ate mais!\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }
    } while(opcao != 0);

    return 0;
}