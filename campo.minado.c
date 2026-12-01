#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int tela[9][9];
char telaXis[9][9];

void inicializaTela(){
    srand(time(NULL));
    int colRandom;
    int linRandom;

    for(int i=0;i<9;i++){
        for(int j=0;j<9;j++){
            tela[i][j]=0;
        }
    }
    
    for(int i=0;i<10;i++){
        do{
        colRandom = rand() % 9; //0-8
        linRandom = rand() % 9;
        }while(tela[linRandom][colRandom]==-1);//colocação das bombas
        tela[linRandom][colRandom]=-1;
    }
    
    
    for(int i=0;i<9;i++){
        for(int j=0;j<9;j++){
            if(tela[i][j] == -1){
            for(int k=-1; k<=1; k++){
    for(int y=-1; y<=1; y++){

        int ni = i + k;
        int nj = j + y;

        if(ni >= 0 && ni < 9 && nj >= 0 && nj < 9 && tela[ni][nj] != -1){ // confere se a soma vai sair da matriz e para não pegar o local da bomba
            tela[ni][nj]++;
        }
    }
        }
    }
        }
}
}

void imprimeTelaJogador(){
    
    for(int i=0;i<9;i++){
        for(int j=0;j<9;j++){
            telaXis[i][j]='X';
        }
    }
    
     for(int i=0;i<9;i++){
        printf("%d |",i);
        for(int j=0;j<9;j++){
            printf(" %c ",telaXis[i][j]);
        }
        printf("\n");
    }
}

void imprimeTelaOriginal(){
    printf("X   0  1  2  3  4  5  6  7  8\n");
    printf("  ---------------------------\n");
    for(int i=0;i<9;i++){
        printf("%d |",i);
        for(int j=0;j<9;j++){
            if(tela[i][j]==-1)
            printf("\033[31m%d\033[0m",tela[i][j]);
            else
            printf(" %d ",tela[i][j]);
        }
        printf("\n");
    }
}

void abreZero(int i, int j){
    if(tela[i][j]==0){
        for(int k=-1; k<=1; k++){
            for(int y=-1; y<=1; y++){

        int ni = i + k;
        int nj = j + y;

        if(ni >= 0 && ni < 9 && nj >= 0 && nj < 9 && tela[ni][nj] != -1&&telaXis[ni][nj]=='X'){
            telaXis[ni][nj]=tela[ni][nj];
            abreZero(ni,nj);
        }
    }
        }
    }
}

void posicaoEscolhida(int linha, int coluna){
        for(int i=0;i<9;i++){
        for(int j=0;j<9;j++){
            if(i==linha&&j==coluna){
                telaXis[i][j]=tela[i][j];
            }
        }
    }
    abreZero(linha,coluna);

    printf("X   0  1  2  3  4  5  6  7  8\n");
    printf("  ---------------------------\n");
        for(int i=0;i<9;i++){
        printf("%d |",i);
        for(int j=0;j<9;j++){
            if(telaXis[i][j]!='X')
            printf(" %d ",telaXis[i][j]); // se fosse %c não identificaria os números
            else
            printf(" %c ",telaXis[i][j]);
        }
        printf("\n");
    }
}




int main(){

    int coluna, linha, cont=0;

    printf("---------CAMPO MINADO---------\n");
    printf("X   0  1  2  3  4  5  6  7  8\n");
    printf("  ---------------------------\n");
    imprimeTelaJogador();
    printf("\n");
    inicializaTela();
    
    while(1){
    printf("Digite uma linha e uma coluna (linha,coluna): ");
    scanf("%d,%d",&linha,&coluna);
    while(linha<0||linha>8||coluna>8||coluna<0){
        printf("Digite uma linha e uma coluna válida (0-8): ");
        scanf("%d,%d",&linha,&coluna);
    }
    if(tela[linha][coluna] == -1){
        printf("\033[31mFim de jogo! Você pisou em uma mina\033[0m\n");
        imprimeTelaOriginal();
        break;
    }
    posicaoEscolhida(linha,coluna); 
    
    cont=0;
    for(int i=0;i<9;i++){
        for(int j=0;j<9;j++){
            if(telaXis[i][j]=='X')
            cont++;
        }
    }
    if(cont==10){
    printf("Parabéns! Você encontrou todas as minas!");
        break;
    }
    
    }
   
	return 0;
}