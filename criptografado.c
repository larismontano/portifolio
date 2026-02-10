#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <conio.h>

void menu_cadastrado();
void criando_login(char *usuario, char *senha);
void criptografar(char *senha_a_alterar);
void descriptografar(char *senha_retorno);
void login(char *usuario, char *senha);
void cadastro_de_contatos();
void consultar_dados();

char alfabeto[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
char cripto[] =   "QWERTYUIOPASDFGHJKLZXCVBNMqwertyuiopasdfghjklzxcvbnm9876543210";

int main() {
    char usuario[50], senha[50];
    int opcao;

    do {
        printf("+---------------------------------------+\n");
        printf("|              MENU INICIAL             |\n");
        printf("+---------------------------------------+\n");
        printf("|  1 - Login                            |\n");
        printf("|  2 - Cadastrar usuário                |\n");
        printf("|  3 - Sair                             |\n");
        printf("+---------------------------------------+\n\n");
        printf("Escolha uma opcao: ");

        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                login(usuario, senha);
                break;

            case 2:
                criando_login(usuario, senha);
                break;

            case 3:
                printf("O programa sera encerrado\n");
                break;

            default:
                printf("Voce inseriu a opcao invalida\n");
        }
    } while (opcao != 3);

    return 0;
}

void criando_login(char *usuario, char *senha) {
    system("title Cadastro");
    int tentativa = 0;
    char confirmacao_senha[50];
    printf("Insira um nome de usuario: ");
    scanf("%s", usuario);

    while (tentativa < 2) {
        int simbolo = 0, maiuscula = 0, minuscula = 0, numero = 0;
        printf("A senha deve conter no minimo:\n[8] Caracteres\n[1] Simbolo\n[1] Letra maiuscula\n[1] Numero\n");
        printf("Insira sua senha: ");
        scanf("%s", senha);

        printf("Digite novamente a senha para confirmacao: ");
        scanf("%s", confirmacao_senha);

        if (strcmp(senha, confirmacao_senha) != 0) {
            printf("Senhas nao coincidem.\n");
            tentativa++;
            continue;
        }

        if (strlen(senha) >= 8) {
            for (int i = 0; i < strlen(senha); i++) {
                if (isupper(senha[i])) {
                    maiuscula++;
                } else if (islower(senha[i])) {
                    minuscula++;
                } else if (isdigit(senha[i])) {
                    numero++;
                } else if (ispunct(senha[i])) {
                    simbolo++;
                }
            }
        } else {
            printf("Senha incorreta. Numero de caracteres insuficientes\n");
            tentativa++;
            continue;
        }

        if (maiuscula >= 1 && minuscula >= 1 && simbolo >= 1 && numero >= 1) {
            printf("Cadastro completo.\n");
            break;
        } else {
            printf("Voce nao digitou a quantidade minima de requisitos para a criacao da senha.\n");
            tentativa++;
        }
    }

    criptografar(usuario);
    criptografar(senha);

    FILE *senha_arquivo = fopen("senha.txt", "a");
    fprintf(senha_arquivo, "%s %s\n", usuario, senha);
    fclose(senha_arquivo);
}

void login(char *usuario, char *senha) {
    system("title Login");
    char tentativa_usuario[50], tentativa_senha[50];
    char usuario_arquivo[50], senha_arquivo[50];
    FILE *arquivo = fopen("senha.txt", "r");

    if (!arquivo) {
        printf("Nenhum usuário cadastrado ainda.\n");
        return;
    }

    printf("Login\n");
    printf("Digite seu nome de usuario: ");
    scanf("%s", tentativa_usuario);
    printf("Digite a sua senha: ");
    scanf("%s", tentativa_senha);

    criptografar(tentativa_usuario);
    criptografar(tentativa_senha);

    int achou = 0;

    while (!feof(arquivo)) {
        if (fscanf(arquivo, "%s %s", usuario_arquivo, senha_arquivo) == 2) {
            if (strcmp(tentativa_usuario, usuario_arquivo) == 0 &&
                strcmp(tentativa_senha, senha_arquivo) == 0) {
                achou = 1;
                break;
            }
        }
    }

    fclose(arquivo);

    if (achou) {
        printf("Login bem-sucedido.\n");
        menu_cadastrado();
    } else {
        printf("Usuário ou senha incorretos.\n");
    }
}

void criptografar(char *senha_a_alterar) {
    for (int i = 0; i < strlen(senha_a_alterar); i++) {
        for (int j = 0; j < strlen(alfabeto); j++) {
            if (senha_a_alterar[i] == alfabeto[j]) {
                senha_a_alterar[i] = cripto[j];
                break;
            }
        }
    }
}

void descriptografar(char *senha_retorno) {
    for (int i = 0; i < strlen(senha_retorno); i++) {
        for (int j = 0; j < strlen(cripto); j++) {
            if (senha_retorno[i] == cripto[j]) {
                senha_retorno[i] = alfabeto[j];
                break;
            }
        }
    }
}

void menu_cadastrado() {
    system("title Menu cadastral");

    int opcaoo;

    do {
        printf("\n");
        printf("+---------------------------------------+\n");
        printf("|              MENU DE CADASTRO         |\n");
        printf("+---------------------------------------+\n");
        printf("|  1 - Cadastrar dados                  |\n");
        printf("|  2 - Consultar dados                  |\n");
        printf("|  3 - Sair                             |\n");
        printf("+---------------------------------------+\n");

        printf("Escolha uma opcao: ");
        scanf("%d", &opcaoo);

        switch (opcaoo) {
            case 1:
                cadastro_de_contatos();
                break;

            case 2:
                consultar_dados();
                break;

            case 3:
                printf("Voltando ao menu principal...\n");
                break;

            default:
                printf("Voce inseriu uma opcao invalida\n");
        }
    } while (opcaoo != 3);
}

void cadastro_de_contatos() {
    char nome[50], telefone[20];
    FILE *agenda;

    printf("Insira o nome de contato: ");
    scanf("%s", nome);
    printf("Insira o telefone de contato: ");
    scanf("%s", telefone);

    criptografar(nome);
    criptografar(telefone);

    agenda = fopen("agenda.txt", "a");
    fprintf(agenda, "%s %s\n", nome, telefone);
    fclose(agenda);

    printf("O contato foi salvo\n");
}

void consultar_dados() {
    FILE *arquivo = fopen("agenda.txt", "r");
    char nome[50], telefone[20];

    if (arquivo == NULL) {
        printf("Não há nenhum contato no arquivo.\n");
        return;
    }

    printf("Contatos Salvos:\n");

    while (!feof(arquivo)) {
        if (fscanf(arquivo, "%s %s", nome, telefone) == 2) {
            descriptografar(nome);
            descriptografar(telefone);
        printf("+---------------------------------------+\n");
        printf("|  Nome: %s                             |\n");
        printf("|  Telefone: %s                         |\n");
        printf("+---------------------------------------+\n");
        }
    }

    fclose(arquivo);
}