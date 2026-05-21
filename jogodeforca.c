#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "cabecario.h" //arquivo de cabeçalho, onde ficam as declarações das funções e variáveis globais que eu criei

//variáveis globais
char palavrasecreta[TAMANHO_PALAVRA];
char chutes[26];
int chutesdados = 0;

void abertura(){
    printf("**************************************\n");
    printf("           JOGO DE FORCA              \n");
    printf("**************************************\n");
}
void chuta(){
    char chute; 
        scanf(" %c", &chute);

        chutes[chutesdados] = chute;
        chutesdados++;
}

int jachutou(char letra){
    int achou = 0;

    for(int j = 0; j < chutesdados; j++){

        if(chutes[j] == letra){

            achou = 1;
            break;
        }
    }

    return achou; //devolve pra quem te chamou se achou ou não a letra chutada

}

void desenhaforca(){

    int erros = chuteserrados();

    printf("  _______       \n");
    printf(" |/      |      \n");
    printf(" |      %c%c%c  \n", (erros >= 1) ? '(' : ' ', (erros >= 2) ? '_' : ' ', (erros >= 3) ? ')' : ' ');

//(erros >= 1) ? '(' : ' ' é uma expressão condicional que verifica se o número de erros é maior ou igual a 1, se for verdade, retorna '(', caso contrário, retorna um espaço em branco ' '. O mesmo vale para os outros dois caracteres, onde o segundo caractere é '_' se erros >= 2 e o terceiro caractere é ')' se erros >= 3.

    printf(" |      %c%c%c   \n",  (erros >=3) ? '\\' : ' ', (erros >= 2) ? '|' : ' ', (erros >=3) ? '/' : ' ');
    printf(" |       %c      \n", (erros >= 2) ? '|' : ' ');
    printf(" |      %c %c    \n", (erros >=4) ? '/' : ' ', (erros >=4) ? '\\' : ' ');
    printf(" |               \n");
    printf("_|___            \n");
    printf("\n");


    for (size_t i = 0; i < strlen(palavrasecreta); i++){ //size_t é um tipo de dado inteiro sem sinal, usado para representar o tamanho de objetos em bytes, e é o tipo de retorno da função strlen, que conta o número de caracteres em uma string, sem contar o caractere nulo de terminação

        int achou = jachutou(palavrasecreta[i]);

        if(achou){
            printf("%c ", palavrasecreta[i]);

        } else {
            printf("_ ");
        }
    }

    printf("\n");
}

void adicionarpalavra(){

    char resposta;
    printf("Deseja adicionar uma nova palavra no jogo? (S/N): \n");
    scanf(" %c", &resposta);

    if(resposta == 'S' || resposta == 's'){

        char novapalavra[TAMANHO_PALAVRA];
        printf("Digite a nova palavra: \n");
        scanf("%s", novapalavra);

        FILE* f;
        f = fopen("palavras.txt", "r+"); //r+ é o modo de abertura que permite ler e escrever no arquivo, sem apagar o conteúdo existente, e posiciona o cursor no início do arquivo

        if(f == 0){
            printf("Desculpe, banco de palavras não disponível\n");
            exit(1);
        }

        int qtd;
        fscanf(f, "%d", &qtd);
        qtd++;

        fseek(f, 0, SEEK_SET); //fseek é a função que move o cursor do arquivo para uma posição específica, recebe três parâmetros: o ponteiro para o arquivo, o deslocamento (nesse caso, 0 para começar do início) e a origem (nesse caso, SEEK_SET para indicar que o deslocamento é a partir do início)
        fprintf(f, "%d\n", qtd); //atualiza a quantidade de palavras no início do arquivo

        fseek(f, 0, SEEK_END); //move o cursor para o final do arquivo, curso significa que a próxima escrita vai ser feita no final do arquivo, sem apagar o conteúdo existente

        fprintf(f, "%s\n", novapalavra); //escreve a nova palavra no final do arquivo

        fclose(f);
    }

}

void escolhepalavra(){

    FILE* f; //variável do tipo ponteiro para arquivo, que vai receber o endereço do arquivo que eu quero ler

    f = fopen("palavras.txt", "r"); //fopen é a função que abre o arquivo, recebe dois parâmetros: o nome do arquivo e o modo de abertura (r para leitura, w para escrita, etc)

    if(f == 0){

        printf("Desculpe, banco de palavras não disponível\n");
        exit(1); //exit é a função que termina o programa, recebe um código de saída (0 para sucesso, 1 para erro, etc)
    }


    int qntdepalavras;
    fscanf(f, "%d", &qntdepalavras); //fscanf é a função que lê do arquivo, recebe três parâmetros: o ponteiro para o arquivo, o formato de leitura (nesse caso, %d para ler um inteiro) e o endereço da variável onde vai ser armazenado o valor lido

    srand(time(0));

    int randomico = rand() % qntdepalavras; //gera um número aleatório entre 0 e a quantidade de palavras, para escolher uma palavra aleatória do arquivo

    for(int i = 0; i <= randomico; i++){
        fscanf(f, "%s", palavrasecreta);//lê do arquivo a palavra secreta, recebe três parâmetros: o ponteiro para o arquivo, o formato de leitura (nesse caso, %s para ler uma string) e o endereço da variável onde vai ser armazenado o valor lido

        printf("Palavra: %s\n", palavrasecreta);
    }

    fclose(f);
}


int acertou (){

    for(size_t i = 0; i < strlen(palavrasecreta); i++){
        if(!jachutou(palavrasecreta[i])){
            return 0;
        }
    }

    return 1;
}//devolve 1 se ganhou, 0 se não ganhou

int chuteserrados(){

    int erros = 0;

        for(int i = 0; i < chutesdados; i++){
            
            int existe = 0;

            for(size_t j = 0; j < strlen(palavrasecreta); j++){
                if(chutes[i] == palavrasecreta[j]){
                    
                    existe = 1;
                    break;
                }
            }
            if(!existe){
                erros++;
            }
    }
    return erros;
}

int enforcou(){

    return chuteserrados() >= 5;
}

int main (){

    escolhepalavra();

    abertura();

    do {

        desenhaforca();
        chuta();

    } while (!acertou() && !enforcou());

    if(acertou()){
        printf("Parabens, voce ganhou!\n");
    } else {
        printf("Puxa, você foi enforcado!\n");
        printf("A palavra era **%s**\n", palavrasecreta);
    }

    printf("Adicionando nova palavra...\n");
    adicionarpalavra();

}
