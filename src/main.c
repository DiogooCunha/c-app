#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>
#include <windows.h>
#include <string.h>

#include "contact.h"
#include "agenda.h"

void setColor(int cor) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), cor);
}

/* Discards whatever is left on the current input line. */
void discard_line(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/*
 * Parses a whole line as a contact age. Only an integer surrounded by
 * optional whitespace is accepted, and it must pass is_valid_contact_age.
 * Returns 1 and stores the age on success, 0 otherwise.
 */
int parse_contact_age(const char* line, int* age) {
    char* end;
    long value;

    errno = 0;
    value = strtol(line, &end, 10);
    if (end == line || errno == ERANGE || value < INT_MIN || value > INT_MAX) {
        return 0;
    }
    while (isspace((unsigned char)*end)) {
        end++;
    }
    if (*end != '\0' || !is_valid_contact_age((int)value)) {
        return 0;
    }

    *age = (int)value;
    return 1;
}

/*
 * Prompts for the age until a valid one is typed. Reads whole lines so a
 * non-numeric input never stays in the buffer.
 * Returns 0 with the age stored, or -1 if the input ends first.
 */
int read_contact_age(int* age) {
    char line[32];

    while (1) {
        printf("Idade do novo contato:\n");
        if (fgets(line, sizeof(line), stdin) == NULL) {
            return -1;
        }
        if (strchr(line, '\n') == NULL && !feof(stdin)) {
            discard_line(); /* line too long: never a valid age */
        } else if (parse_contact_age(line, age)) {
            return 0;
        }
        printf("Idade inválida\n");
    }
}

int main() {
    Agenda* agenda = create_agenda();
    int option = 0;
    char nome[100];
    char numero[20];
    int idade;
    int index;

    while (option != 6) {
        system("cls");
        setColor(11);
        printf("----------------------------------\n");
        printf("[1] Incluir contato\n");
        printf("[2] Listar contatos\n");
        printf("[3] Consultar contato pelo nome\n");
        printf("[4] Exportar CSV\n");
        printf("[5] Excluir contato\n");
        printf("[6] Sair\n");
        printf("Escolha uma opção: ");
        scanf("%i", &option);
        printf("----------------------------------\n");

        switch (option)
        {
        case 1:
            setColor(10);
            printf("Nome do novo contato:\n");
            scanf(" %[^\n]", nome);
            printf("Número do novo contato:\n");
            scanf("%20s", numero);
            discard_line();

            if (read_contact_age(&idade) != 0) {
                break;
            }

            Contact* contato = create_contact(nome, numero, idade);
            if (contato == NULL) {
                printf("Erro ao criar contato.\n");
                Sleep(1000);
                break;
            }
            add_contact(agenda, contato);

            printf("Usuário criado com sucesso.\n");
            Sleep(1000);
            break;
        case 2:
            setColor(14);
            list_contacts(agenda);
            Sleep(2000);
            break;
        case 3:
            setColor(14);
            printf("Nome do contato:\n");
            scanf("%100s", nome);

            list_contact_by_name(agenda, nome);
            Sleep(1000);
            break;
        case 4:
            setColor(10);
            export_to_csv(agenda);
            printf("Conteúdo exportado com sucesso!\n");
            Sleep(1000);
            break;
        case 5:
            setColor(12);
            printf("Digite o índice do contato que deseja excluir:\n");
            scanf("%i", &index);
            drop_contact(agenda, index);
            printf("Usuário excluido com sucesso\n");
            Sleep(1000);
            break;
        case 6:
            break;
        default:
            printf("Opção inválida\n");
            break;
        }
    }
    
    destroy_agenda(agenda);
    setColor(7);

    return 0;
}