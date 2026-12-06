//Integrantes do projeto: Marcos Vinicius Aires de Medeiros, José Bernardo da Silva
#ifndef JOGO_H
#define JOGO_H

#include "raylib.h"
#include "stdio.h"
#include "stdlib.h"
#include "math.h"
#include "string.h"
#include "stdbool.h"

#define GRID_LINHAS 10
#define GRID_COLUNAS 10
#define TAM_EVENTO 64

typedef enum {
    ESTADO_MENU,
    ESTADO_VERTICAL,
    ESTADO_HORIZONTAL,
    ESTADO_GAMEOVER,
    ESTADO_VITORIA,
    ESTADO_RANKING
} EstadoJogo;

typedef enum {
    DIR_ESQUERDA,
    DIR_DIREITA
} Direcao;

typedef enum {
    SAPO_BASE,
    SAPO_PULANDO,
    SAPO_NO_AR
} EstadoSapo;

typedef struct {
    float x, y;
} Ponto2D;

typedef struct {
    Ponto2D pos;
    Vector2 vel;
    bool ativa;
    Color cor;
    int frameAtual;
    float tempoFrame;
} Mosca;

typedef struct {
    Ponto2D pos;
    Vector2 vel;
    float yBase;
    float faseVoo;
    bool ativa;
    Direcao direcao;
    int frameAtual;
    float tempoAnimacao;
} Abelha;

typedef struct {
    Ponto2D pos;
    Vector2 vel;
    float raio;
    bool ativa;
    float tempoVida;
} JatoAgua;

typedef struct {
    Ponto2D pos;
    float raio;
    bool ativo;
} ItemObjetivo;

typedef struct {
    Ponto2D pos;
    Vector2 vel;
    bool noChao;
    Direcao direcao;
    int pontos;
    float tempoAnimacao;
    EstadoSapo animState;
} Sapo;

typedef struct {
    Rectangle rect;
    Color cor;
} Plataforma;

typedef struct NoHistorico {
    char evento[TAM_EVENTO];
    int pontuacao;
    struct NoHistorico *proximo;
} NoHistorico;

typedef struct {
    NoHistorico *topo;
    int tamanho;
} PilhaHistorico;

typedef struct {
    Sapo sapo;
    
    Mosca *moscas;            
    int numMoscas;

    Abelha *abelhas;
    int numAbelhas;
    int plataformasDesdeUltimaAbelha;

    JatoAgua *jatos;
    int numJatos;
    float cooldownAgua;

    ItemObjetivo itemObjetivo;
    
    Plataforma *plataformas;   
    int numPlataformas;

    EstadoJogo estado;
    EstadoJogo ultimoModoJogado;
    char msgStatus[100];     

    Texture2D texSapoBase;
    Texture2D texSapoPuloInicial;
    Texture2D texSapoNoAr;
    Texture2D texSapoMorto;
    
    Texture2D texMosca[5];
    Texture2D texAbelha[2];

    Music musicaMenu;
    Music musicaJogo;
    Music musicaGameover;
    EstadoJogo estadoMusicaAtual;

    float camY;          
    float camX;
    float altMax;   
    float yUltimaPlat;  
    float xUltimaPlat;

    float tempoGameover;
    float tempoVitoria;
    bool morreuPorAbelha;
    float posMorteX;
    float posMorteY;

    int bgGrid[GRID_LINHAS][GRID_COLUNAS];

    int scores[10];
    int numScores;

    PilhaHistorico historico;
} Jogo;

void InicializarPilha(PilhaHistorico *pilha);
void EmpilharEvento(PilhaHistorico *pilha, const char *evento, int pontuacao);
bool DesempilharEvento(PilhaHistorico *pilha, char *eventoOut, int *pontuacaoOut);
void LimparPilha(PilhaHistorico *pilha);

Jogo* CriarJogo(int largura, int altura);
void ReiniciarJogo(Jogo *jogo, EstadoJogo novoEstado);
void AtualizarJogo(Jogo *jogo);
void DesenharJogo(const Jogo *jogo);
void DestruirJogo(Jogo *jogo);
void GerarMundoVertical(Jogo *jogo);
void GerarMundoHorizontal(Jogo *jogo);
void SalvarPontuacao(Jogo *jogo);
void CarregarPontuacoes(Jogo *jogo);
void OrdenarScores(Jogo *jogo);
int BuscarScore(Jogo *jogo, int valor);
void AtualizarMusicas(Jogo *jogo);

#endif