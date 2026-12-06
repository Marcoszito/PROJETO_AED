//Integrantes do projeto: Marcos Vinicius Aires de Medeiros, José Bernardo da Silva
#include "jogo.h"

void InicializarPilha(PilhaHistorico *pilha) {
    pilha->topo = NULL;
    pilha->tamanho = 0;
}

void EmpilharEvento(PilhaHistorico *pilha, const char *evento, int pontuacao) {
    NoHistorico *novo = (NoHistorico*) malloc(sizeof(NoHistorico));
    if (novo == NULL) return;
    snprintf(novo->evento, TAM_EVENTO, "%s", evento);
    novo->pontuacao = pontuacao;
    novo->proximo = pilha->topo;
    pilha->topo = novo;
    pilha->tamanho++;
}

bool DesempilharEvento(PilhaHistorico *pilha, char *eventoOut, int *pontuacaoOut) {
    if (pilha->topo == NULL) return false;
    NoHistorico *temp = pilha->topo;
    if (eventoOut != NULL) {
        snprintf(eventoOut, TAM_EVENTO, "%s", temp->evento);
    }
    if (pontuacaoOut != NULL) {
        *pontuacaoOut = temp->pontuacao;
    }
    pilha->topo = temp->proximo;
    pilha->tamanho--;
    free(temp);
    return true;
}

void LimparPilha(PilhaHistorico *pilha) {
    while (DesempilharEvento(pilha, NULL, NULL)) {}
}

Jogo* CriarJogo(int largura, int altura) {
    Jogo *jogo = (Jogo*) malloc(sizeof(Jogo));

    jogo->texSapoBase = LoadTexture("assets/sprites/sapo_base.png");
    jogo->texSapoPuloInicial = LoadTexture("assets/sprites/sapo_pulo_inicial.png");
    jogo->texSapoNoAr = LoadTexture("assets/sprites/sapo_no_ar.png");
    jogo->texSapoMorto = LoadTexture("assets/sprites/sapo_morto.png");
    
    jogo->texMosca[0] = LoadTexture("assets/sprites/mosca_normal.png");
    jogo->texMosca[1] = LoadTexture("assets/sprites/mosca_bater_asas1.png");
    jogo->texMosca[2] = LoadTexture("assets/sprites/mosca_bater_asas2.png");
    jogo->texMosca[3] = LoadTexture("assets/sprites/mosca_bater_asas3.png");
    jogo->texMosca[4] = LoadTexture("assets/sprites/mosca_bater_asas4.png");

    jogo->texAbelha[0] = LoadTexture("assets/sprites/abelha_bater_de_asa_1.png");
    jogo->texAbelha[1] = LoadTexture("assets/sprites/abelha_bater_de_asa_2.png");

    jogo->musicaMenu = LoadMusicStream("assets/sound/Menu.ogg");
    jogo->musicaJogo = LoadMusicStream("assets/sound/gameplay.ogg");
    jogo->musicaGameover = LoadMusicStream("assets/sound/Gameover.ogg");

    SetMusicVolume(jogo->musicaMenu, 0.5f);
    SetMusicVolume(jogo->musicaJogo, 0.5f);
    SetMusicVolume(jogo->musicaGameover, 0.5f);

    jogo->musicaMenu.looping = true;
    jogo->musicaJogo.looping = true;
    jogo->musicaGameover.looping = false; 

    jogo->estadoMusicaAtual = (EstadoJogo)-1;

    jogo->moscas = NULL;
    jogo->numMoscas = 0;
    jogo->abelhas = NULL;
    jogo->numAbelhas = 0;
    jogo->plataformasDesdeUltimaAbelha = 0;
    jogo->jatos = NULL;
    jogo->numJatos = 0;
    jogo->cooldownAgua = 0.0f;
    jogo->itemObjetivo = (ItemObjetivo){ { 0, 0 }, 22.0f, false };
    jogo->plataformas = NULL;

    for (int l = 0; l < GRID_LINHAS; l++) {
        for (int c = 0; c < GRID_COLUNAS; c++) {
            jogo->bgGrid[l][c] = (l + c) % 2;
        }
    }

    jogo->estado = ESTADO_MENU;
    jogo->ultimoModoJogado = ESTADO_VERTICAL;
    jogo->numScores = 0;
    jogo->tempoVitoria = 0.0f;
    jogo->morreuPorAbelha = false;
    jogo->posMorteX = 0.0f;
    jogo->posMorteY = 0.0f;
    InicializarPilha(&jogo->historico);
    CarregarPontuacoes(jogo);

    return jogo;
}

void AtualizarMusicas(Jogo *jogo) {
    EstadoJogo estadoAlvoMusica = jogo->estado;

    if (estadoAlvoMusica == ESTADO_RANKING) {
        estadoAlvoMusica = ESTADO_MENU;
    }

    if (jogo->estadoMusicaAtual != estadoAlvoMusica) {
        StopMusicStream(jogo->musicaMenu);
        StopMusicStream(jogo->musicaJogo);
        StopMusicStream(jogo->musicaGameover);

        if (estadoAlvoMusica == ESTADO_MENU) {
            PlayMusicStream(jogo->musicaMenu);
        } else if (estadoAlvoMusica == ESTADO_VERTICAL || estadoAlvoMusica == ESTADO_HORIZONTAL || estadoAlvoMusica == ESTADO_VITORIA) {
            PlayMusicStream(jogo->musicaJogo);
        } else if (estadoAlvoMusica == ESTADO_GAMEOVER) {
            PlayMusicStream(jogo->musicaGameover);
        }

        jogo->estadoMusicaAtual = estadoAlvoMusica;
    }

    if (jogo->estadoMusicaAtual == ESTADO_MENU) {
        UpdateMusicStream(jogo->musicaMenu);
    } else if (jogo->estadoMusicaAtual == ESTADO_VERTICAL || jogo->estadoMusicaAtual == ESTADO_HORIZONTAL || jogo->estadoMusicaAtual == ESTADO_VITORIA) {
        UpdateMusicStream(jogo->musicaJogo);
    } else if (jogo->estadoMusicaAtual == ESTADO_GAMEOVER) {
        UpdateMusicStream(jogo->musicaGameover);
    }
}

void ReiniciarJogo(Jogo *jogo, EstadoJogo novoEstado) {
    jogo->estado = novoEstado;
    if (novoEstado == ESTADO_VERTICAL || novoEstado == ESTADO_HORIZONTAL) {
        jogo->ultimoModoJogado = novoEstado;
    }

    jogo->sapo.pos.x = 100.0f;
    jogo->sapo.pos.y = 400.0f;
    jogo->sapo.vel.x = 0;
    jogo->sapo.vel.y = 0;
    jogo->sapo.noChao = false;
    jogo->sapo.direcao = DIR_DIREITA;
    jogo->sapo.pontos = 0;
    jogo->sapo.tempoAnimacao = 0.0f;
    jogo->sapo.animState = SAPO_BASE;
    jogo->tempoGameover = 0.0f;
    jogo->tempoVitoria = 0.0f;
    jogo->cooldownAgua = 0.0f;
    jogo->morreuPorAbelha = false;
    jogo->posMorteX = 0.0f;
    jogo->posMorteY = 0.0f;

    jogo->camY = 0.0f;
    jogo->camX = 0.0f;
    jogo->altMax = jogo->sapo.pos.y;

    LimparPilha(&jogo->historico);
    EmpilharEvento(&jogo->historico, novoEstado == ESTADO_VERTICAL ? "Inicio Modo Infinito" : "Inicio Modo Aventura", 0);

    if (jogo->plataformas != NULL) free(jogo->plataformas);
    if (jogo->moscas != NULL) free(jogo->moscas);
    if (jogo->abelhas != NULL) free(jogo->abelhas);
    if (jogo->jatos != NULL) free(jogo->jatos);

    jogo->plataformas = NULL;
    jogo->numPlataformas = 0;
    jogo->moscas = NULL;
    jogo->numMoscas = 0;
    jogo->abelhas = NULL;
    jogo->numAbelhas = 0;
    jogo->plataformasDesdeUltimaAbelha = 0;
    jogo->jatos = NULL;
    jogo->numJatos = 0;
    jogo->itemObjetivo = (ItemObjetivo){ { 0, 0 }, 22.0f, false };

    if (novoEstado == ESTADO_VERTICAL) {
        snprintf(jogo->msgStatus, sizeof(jogo->msgStatus), "Moscas Capturadas: 0");

        jogo->numPlataformas = 5;
        jogo->plataformas = (Plataforma*) malloc(jogo->numPlataformas * sizeof(Plataforma));
        
        jogo->plataformas[0] = (Plataforma){ { 0, 550, 800, 50 }, DARKGREEN };
        jogo->plataformas[1] = (Plataforma){ { 300, 420, 200, 20 }, DARKBROWN };
        jogo->plataformas[2] = (Plataforma){ { 100, 300, 180, 20 }, DARKBROWN };
        jogo->plataformas[3] = (Plataforma){ { 500, 180, 180, 20 }, DARKBROWN };
        jogo->plataformas[4] = (Plataforma){ { 250, 60, 180, 20 }, DARKBROWN };

        jogo->yUltimaPlat = 60.0f;

        jogo->numMoscas = 2;
        jogo->moscas = (Mosca*) malloc(jogo->numMoscas * sizeof(Mosca));

        jogo->moscas[0] = (Mosca){ { 150, 220 }, { 2.0f, 0 }, true, DARKGRAY, GetRandomValue(0, 4), (float)GetRandomValue(0, 8) * 0.01f };
        jogo->moscas[1] = (Mosca){ { 550, 100 }, { -1.5f, 0 }, true, DARKGRAY, GetRandomValue(0, 4), (float)GetRandomValue(0, 8) * 0.01f };

        jogo->numAbelhas = 1;
        jogo->abelhas = (Abelha*) malloc(jogo->numAbelhas * sizeof(Abelha));
        jogo->abelhas[0] = (Abelha){ { 400, 130 }, { 1.6f, 0 }, 130.0f, 0.0f, true, DIR_DIREITA, 0, 0.0f };
    } else if (novoEstado == ESTADO_HORIZONTAL) {
        snprintf(jogo->msgStatus, sizeof(jogo->msgStatus), "Objetivo: Gema Sagrada");

        jogo->numPlataformas = 15;
        jogo->plataformas = (Plataforma*) malloc(jogo->numPlataformas * sizeof(Plataforma));
        
        jogo->plataformas[0] = (Plataforma){ { 0, 550, 440, 50 }, DARKGREEN };
        jogo->plataformas[1] = (Plataforma){ { 510, 460, 200, 20 }, DARKBROWN };
        jogo->plataformas[2] = (Plataforma){ { 780, 390, 200, 20 }, DARKBROWN };
        jogo->plataformas[3] = (Plataforma){ { 1050, 320, 200, 20 }, DARKBROWN };
        jogo->plataformas[4] = (Plataforma){ { 1320, 380, 200, 20 }, DARKBROWN };
        jogo->plataformas[5] = (Plataforma){ { 1590, 310, 200, 20 }, DARKBROWN };
        jogo->plataformas[6] = (Plataforma){ { 1860, 250, 200, 20 }, DARKBROWN };
        jogo->plataformas[7] = (Plataforma){ { 2130, 330, 200, 20 }, DARKBROWN };
        jogo->plataformas[8] = (Plataforma){ { 2400, 270, 200, 20 }, DARKBROWN };
        jogo->plataformas[9] = (Plataforma){ { 2670, 210, 200, 20 }, DARKBROWN };
        jogo->plataformas[10] = (Plataforma){ { 2940, 290, 200, 20 }, DARKBROWN };
        jogo->plataformas[11] = (Plataforma){ { 3210, 230, 200, 20 }, DARKBROWN };
        jogo->plataformas[12] = (Plataforma){ { 3480, 170, 200, 20 }, DARKBROWN };
        jogo->plataformas[13] = (Plataforma){ { 3750, 240, 200, 20 }, DARKBROWN };
        jogo->plataformas[14] = (Plataforma){ { 4020, 180, 280, 24 }, DARKBROWN };

        jogo->xUltimaPlat = 4020.0f;

        jogo->numAbelhas = 6;
        jogo->abelhas = (Abelha*) malloc(jogo->numAbelhas * sizeof(Abelha));
        jogo->abelhas[0] = (Abelha){ { 610, 390 }, { 1.5f, 0 }, 390.0f, 0.0f, true, DIR_DIREITA, 0, 0.0f };
        jogo->abelhas[1] = (Abelha){ { 1150, 250 }, { -1.6f, 0 }, 250.0f, 1.4f, true, DIR_ESQUERDA, 1, 0.0f };
        jogo->abelhas[2] = (Abelha){ { 1690, 240 }, { 1.7f, 0 }, 240.0f, 2.8f, true, DIR_DIREITA, 0, 0.0f };
        jogo->abelhas[3] = (Abelha){ { 2230, 260 }, { -1.6f, 0 }, 260.0f, 0.7f, true, DIR_ESQUERDA, 1, 0.0f };
        jogo->abelhas[4] = (Abelha){ { 2770, 140 }, { 1.8f, 0 }, 140.0f, 2.1f, true, DIR_DIREITA, 0, 0.0f };
        jogo->abelhas[5] = (Abelha){ { 3580, 100 }, { -1.7f, 0 }, 100.0f, 3.5f, true, DIR_ESQUERDA, 1, 0.0f };

        jogo->itemObjetivo = (ItemObjetivo){ { 4160.0f, 138.0f }, 22.0f, true };
    }
}

void SalvarPontuacao(Jogo *jogo) {
    CarregarPontuacoes(jogo);
    if (jogo->numScores < 10) {
        jogo->scores[jogo->numScores++] = jogo->sapo.pontos;
    } else {
        int menorIdx = 0;
        for (int i = 1; i < jogo->numScores; i++) {
            if (jogo->scores[i] < jogo->scores[menorIdx]) {
                menorIdx = i;
            }
        }
        if (jogo->sapo.pontos > jogo->scores[menorIdx]) {
            jogo->scores[menorIdx] = jogo->sapo.pontos;
        }
    }
    OrdenarScores(jogo);
    FILE *f = fopen("pontuacoes.dat", "wb");
    if (f != NULL) {
        fwrite(jogo->scores, sizeof(int), jogo->numScores, f);
        fclose(f);
    }
}

void CarregarPontuacoes(Jogo *jogo) {
    FILE *f = fopen("pontuacoes.dat", "rb");
    jogo->numScores = 0;
    if (f != NULL) {
        int val;
        while (fread(&val, sizeof(int), 1, f) == 1 && jogo->numScores < 10) {
            jogo->scores[jogo->numScores++] = val;
        }
        fclose(f);
    }
}

void OrdenarScores(Jogo *jogo) {
    for (int i = 0; i < jogo->numScores - 1; i++) {
        for (int j = 0; j < jogo->numScores - i - 1; j++) {
            if (jogo->scores[j] < jogo->scores[j+1]) {
                int temp = jogo->scores[j];
                jogo->scores[j] = jogo->scores[j+1];
                jogo->scores[j+1] = temp;
            }
        }
    }
}

int BuscarScore(Jogo *jogo, int valor) {
    OrdenarScores(jogo);
    int inicio = 0;
    int fim = jogo->numScores - 1;
    while (inicio <= fim) {
        int meio = inicio + (fim - inicio) / 2;
        if (jogo->scores[meio] == valor) return meio;
        if (jogo->scores[meio] < valor) fim = meio - 1;
        else inicio = meio + 1;
    }
    return -1;
}

void GerarMundoVertical(Jogo *jogo) {
    while (jogo->yUltimaPlat > jogo->altMax - 800.0f) {
        float dy = (float)GetRandomValue(130, 180);
        float novoY = jogo->yUltimaPlat - dy;
        float novoX = (float)GetRandomValue(50, 570);
        float largPlat = (float)GetRandomValue(160, 240);

        jogo->numPlataformas++;
        jogo->plataformas = (Plataforma*) realloc(jogo->plataformas, jogo->numPlataformas * sizeof(Plataforma));
        jogo->plataformas[jogo->numPlataformas - 1] = (Plataforma){ { novoX, novoY, largPlat, 20 }, DARKBROWN };

        jogo->yUltimaPlat = novoY;
        jogo->plataformasDesdeUltimaAbelha++;

        if (GetRandomValue(1, 100) <= 60) {
            jogo->numMoscas++;
            jogo->moscas = (Mosca*) realloc(jogo->moscas, jogo->numMoscas * sizeof(Mosca));

            float velX = (float)GetRandomValue(1, 3);
            if (GetRandomValue(0, 1) == 0) velX *= -1;

            jogo->moscas[jogo->numMoscas - 1] = (Mosca){ 
                { novoX + largPlat / 2.0f - 15.0f, novoY - 40.0f }, 
                { velX, 0 }, 
                true, 
                DARKGRAY,
                GetRandomValue(0, 4),
                (float)GetRandomValue(0, 8) * 0.01f
            };
        }

        if (jogo->plataformasDesdeUltimaAbelha >= 8 && GetRandomValue(1, 100) <= 15) {
            jogo->numAbelhas++;
            jogo->abelhas = (Abelha*) realloc(jogo->abelhas, jogo->numAbelhas * sizeof(Abelha));

            float velAbelha = (float)GetRandomValue(1, 2) + 0.5f;
            Direcao dirAbelha = DIR_DIREITA;
            if (GetRandomValue(0, 1) == 0) {
                velAbelha *= -1;
                dirAbelha = DIR_ESQUERDA;
            }
            float yAbelha = novoY - 75.0f;

            jogo->abelhas[jogo->numAbelhas - 1] = (Abelha){
                { novoX + largPlat / 2.0f - 25.0f, yAbelha },
                { velAbelha, 0 },
                yAbelha,
                (float)GetRandomValue(0, 628) * 0.01f,
                true,
                dirAbelha,
                GetRandomValue(0, 1),
                0.0f
            };
            jogo->plataformasDesdeUltimaAbelha = 0;
        }
    }
}

void GerarMundoHorizontal(Jogo *jogo) {
    (void)jogo;
}

void AtualizarJogo(Jogo *jogo) {
    if (jogo->estado == ESTADO_MENU) {
        if (IsKeyPressed(KEY_ONE)) ReiniciarJogo(jogo, ESTADO_VERTICAL);
        if (IsKeyPressed(KEY_TWO)) ReiniciarJogo(jogo, ESTADO_HORIZONTAL);
        if (IsKeyPressed(KEY_THREE)) {
            CarregarPontuacoes(jogo);
            OrdenarScores(jogo);
            jogo->estado = ESTADO_RANKING;
        }
        return;
    }

    if (jogo->estado == ESTADO_RANKING) {
        if (IsKeyPressed(KEY_ENTER)) {
            jogo->estado = ESTADO_MENU;
        }
        return;
    }

    if (jogo->estado == ESTADO_GAMEOVER) {
        jogo->tempoGameover += GetFrameTime();
        if (jogo->tempoGameover >= 3.0f) {
            if (IsKeyPressed(KEY_R)) ReiniciarJogo(jogo, jogo->ultimoModoJogado);
            if (IsKeyPressed(KEY_M)) jogo->estado = ESTADO_MENU;
        }
        return;
    }

    if (jogo->estado == ESTADO_VITORIA) {
        jogo->tempoVitoria += GetFrameTime();
        if (jogo->tempoVitoria >= 1.5f) {
            if (IsKeyPressed(KEY_R)) ReiniciarJogo(jogo, ESTADO_HORIZONTAL);
            if (IsKeyPressed(KEY_M)) jogo->estado = ESTADO_MENU;
        }
        return;
    }

    float dt = GetFrameTime();
    jogo->sapo.tempoAnimacao += dt;
    if (jogo->cooldownAgua > 0.0f) {
        jogo->cooldownAgua -= dt;
    }

    const float velMovimento = 6.0f;
    const float gravidade = 0.6f;
    const float forcaPulo = -20.0f;

    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) {
        jogo->sapo.pos.x -= velMovimento;
        jogo->sapo.direcao = DIR_ESQUERDA;
    }
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) {
        jogo->sapo.pos.x += velMovimento;
        jogo->sapo.direcao = DIR_DIREITA;
    }

    if (jogo->estado == ESTADO_VERTICAL) {
        if (jogo->sapo.pos.x < -25) jogo->sapo.pos.x = 800;
        if (jogo->sapo.pos.x > 800) jogo->sapo.pos.x = -25;
    } else {
        if (jogo->sapo.pos.x < 0) jogo->sapo.pos.x = 0;
    }

    if (jogo->estado == ESTADO_HORIZONTAL && IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && jogo->cooldownAgua <= 0.0f) {
        float dirX = (jogo->sapo.direcao == DIR_DIREITA) ? 1.0f : -1.0f;
        float origemX = (jogo->sapo.direcao == DIR_DIREITA) ? (jogo->sapo.pos.x + 52.0f) : (jogo->sapo.pos.x - 2.0f);
        float origemY = jogo->sapo.pos.y + 25.0f;
        float velJato = 12.0f;

        jogo->numJatos++;
        jogo->jatos = (JatoAgua*) realloc(jogo->jatos, jogo->numJatos * sizeof(JatoAgua));
        jogo->jatos[jogo->numJatos - 1] = (JatoAgua){
            { origemX, origemY },
            { dirX * velJato, 0.0f },
            9.0f,
            true,
            1.4f
        };
        jogo->cooldownAgua = 0.25f;
        EmpilharEvento(&jogo->historico, "Ataque de agua", jogo->sapo.pontos);
    }

    jogo->sapo.pos.y += jogo->sapo.vel.y;
    jogo->sapo.vel.y += gravidade;

    Rectangle rectSapo = { jogo->sapo.pos.x, jogo->sapo.pos.y, 50, 50 };
    jogo->sapo.noChao = false;

    for (int i = 0; i < jogo->numPlataformas; i++) {
        if (jogo->sapo.vel.y >= 0 && CheckCollisionRecs(rectSapo, jogo->plataformas[i].rect)) {
            float peAnterior = (jogo->sapo.pos.y + 50) - jogo->sapo.vel.y;
            if (peAnterior <= jogo->plataformas[i].rect.y + 20.0f) {
                jogo->sapo.pos.y = jogo->plataformas[i].rect.y - 50;
                jogo->sapo.vel.y = 0;
                jogo->sapo.noChao = true;
                break;
            }
        }
    }

    bool pular = IsKeyDown(KEY_SPACE) || IsKeyDown(KEY_UP) || IsKeyDown(KEY_W);
    if (pular && jogo->sapo.noChao) {
        jogo->sapo.vel.y = forcaPulo;
        jogo->sapo.noChao = false;
        jogo->sapo.animState = SAPO_PULANDO;
        EmpilharEvento(&jogo->historico, "Pulo realizado", jogo->sapo.pontos);
    }

    if (jogo->sapo.noChao) {
        jogo->sapo.animState = SAPO_BASE;
    } else {
        if (jogo->sapo.animState == SAPO_PULANDO && jogo->sapo.vel.y >= 0) {
            jogo->sapo.animState = SAPO_NO_AR;
        }
    }

    if (jogo->estado == ESTADO_VERTICAL) {
        if (jogo->sapo.pos.y < jogo->altMax) {
            jogo->altMax = jogo->sapo.pos.y;
        }
        
        float alvoCamY = jogo->altMax - 300.0f;
        if (alvoCamY < jogo->camY) {
            jogo->camY = alvoCamY;
        }

        GerarMundoVertical(jogo);

        if (jogo->sapo.pos.y > jogo->camY + 650.0f) {
            jogo->morreuPorAbelha = false;
            EmpilharEvento(&jogo->historico, "Game Over", jogo->sapo.pontos);
            SalvarPontuacao(jogo);
            jogo->tempoGameover = 0.0f;
            jogo->estado = ESTADO_GAMEOVER;
            return;
        }
    } else {
        float alvoCamX = jogo->sapo.pos.x - 300.0f;
        if (alvoCamX > jogo->camX) {
            jogo->camX = alvoCamX;
        }

        GerarMundoHorizontal(jogo);

        if (jogo->sapo.pos.y > 650.0f) {
            jogo->morreuPorAbelha = false;
            EmpilharEvento(&jogo->historico, "Game Over", jogo->sapo.pontos);
            SalvarPontuacao(jogo);
            jogo->tempoGameover = 0.0f;
            jogo->estado = ESTADO_GAMEOVER;
            return;
        }

        if (jogo->itemObjetivo.ativo) {
            Vector2 centroSapo = { jogo->sapo.pos.x + 25.0f, jogo->sapo.pos.y + 25.0f };
            Vector2 centroItem = { jogo->itemObjetivo.pos.x, jogo->itemObjetivo.pos.y };
            if (CheckCollisionCircles(centroSapo, 25.0f, centroItem, jogo->itemObjetivo.raio)) {
                jogo->itemObjetivo.ativo = false;
                jogo->sapo.pontos += 10;
                EmpilharEvento(&jogo->historico, "Vitoria na aventura", jogo->sapo.pontos);
                SalvarPontuacao(jogo);
                jogo->tempoVitoria = 0.0f;
                jogo->estado = ESTADO_VITORIA;
                return;
            }
        }
    }

    for (int i = 0; i < jogo->numJatos; i++) {
        if (!jogo->jatos[i].ativa) continue;

        jogo->jatos[i].pos.x += jogo->jatos[i].vel.x;
        jogo->jatos[i].pos.y += jogo->jatos[i].vel.y;
        jogo->jatos[i].tempoVida -= dt;

        if (jogo->jatos[i].tempoVida <= 0.0f) {
            jogo->jatos[i].ativa = false;
            continue;
        }

        for (int j = 0; j < jogo->numAbelhas; j++) {
            if (!jogo->abelhas[j].ativa) continue;
            Rectangle rectAbelha = { jogo->abelhas[j].pos.x + 8.0f, jogo->abelhas[j].pos.y + 8.0f, 34.0f, 34.0f };
            Vector2 centroJato = { jogo->jatos[i].pos.x, jogo->jatos[i].pos.y };
            if (CheckCollisionCircleRec(centroJato, jogo->jatos[i].raio, rectAbelha)) {
                jogo->abelhas[j].ativa = false;
                jogo->jatos[i].ativa = false;
                jogo->sapo.pontos++;
                EmpilharEvento(&jogo->historico, "Abelha derrotada com agua", jogo->sapo.pontos);
                break;
            }
        }
    }

    for (int i = 0; i < jogo->numMoscas; i++) {
        if (!jogo->moscas[i].ativa) continue;

        jogo->moscas[i].tempoFrame += dt;
        if (jogo->moscas[i].tempoFrame >= 0.1f) {
            jogo->moscas[i].frameAtual = (jogo->moscas[i].frameAtual + 1) % 5;
            jogo->moscas[i].tempoFrame = 0.0f;
        }

        if (jogo->estado == ESTADO_VERTICAL) {
            jogo->moscas[i].pos.x += jogo->moscas[i].vel.x;
            if (jogo->moscas[i].pos.x <= 20.0f || jogo->moscas[i].pos.x >= 750.0f) {
                jogo->moscas[i].vel.x *= -1;
            }
        }

        Rectangle rectMosca = { jogo->moscas[i].pos.x, jogo->moscas[i].pos.y, 30, 30 };
        if (CheckCollisionRecs(rectSapo, rectMosca)) {
            jogo->moscas[i].ativa = false;
            jogo->sapo.pontos++;
            EmpilharEvento(&jogo->historico, "Mosca capturada", jogo->sapo.pontos);
            snprintf(jogo->msgStatus, sizeof(jogo->msgStatus), "Moscas Capturadas: %d", jogo->sapo.pontos);
        }
    }

    for (int i = 0; i < jogo->numAbelhas; i++) {
        if (!jogo->abelhas[i].ativa) continue;

        jogo->abelhas[i].tempoAnimacao += dt;
        if (jogo->abelhas[i].tempoAnimacao >= 0.08f) {
            jogo->abelhas[i].frameAtual = (jogo->abelhas[i].frameAtual + 1) % 2;
            jogo->abelhas[i].tempoAnimacao = 0.0f;
        }

        jogo->abelhas[i].pos.x += jogo->abelhas[i].vel.x;
        jogo->abelhas[i].pos.y = jogo->abelhas[i].yBase + sinf((float)GetTime() * 5.0f + jogo->abelhas[i].faseVoo) * 12.0f;

        if (jogo->abelhas[i].vel.x > 0) {
            jogo->abelhas[i].direcao = DIR_DIREITA;
        } else if (jogo->abelhas[i].vel.x < 0) {
            jogo->abelhas[i].direcao = DIR_ESQUERDA;
        }

        if (jogo->estado == ESTADO_VERTICAL) {
            if (jogo->abelhas[i].pos.x <= 20.0f || jogo->abelhas[i].pos.x >= 730.0f) {
                jogo->abelhas[i].vel.x *= -1;
            }
        } else {
            if (jogo->abelhas[i].pos.x <= jogo->camX + 20.0f) {
                jogo->abelhas[i].vel.x = fabsf(jogo->abelhas[i].vel.x);
            } else if (jogo->abelhas[i].pos.x >= jogo->camX + 740.0f) {
                jogo->abelhas[i].vel.x = -fabsf(jogo->abelhas[i].vel.x);
            }
        }

        Rectangle rectAbelha = { jogo->abelhas[i].pos.x + 11.0f, jogo->abelhas[i].pos.y + 11.0f, 28.0f, 28.0f };
        if (CheckCollisionRecs(rectSapo, rectAbelha)) {
            jogo->morreuPorAbelha = true;
            jogo->posMorteX = jogo->sapo.pos.x;
            jogo->posMorteY = jogo->sapo.pos.y;
            EmpilharEvento(&jogo->historico, "Picado por abelha", jogo->sapo.pontos);
            SalvarPontuacao(jogo);
            jogo->tempoGameover = 0.0f;
            jogo->estado = ESTADO_GAMEOVER;
            return;
        }
    }
}

void DesenharJogo(const Jogo *jogo) {
    if (jogo->estado == ESTADO_MENU) {
        DrawRectangleGradientV(0, 0, 800, 600, (Color){ 70, 130, 180, 255 }, (Color){ 30, 60, 90, 255 });
        DrawCircle(400, 150, 60, (Color){ 255, 255, 255, 20 });
        DrawText("Jornada de Peppo", 212, 132, 45, (Color){ 0, 0, 0, 100 });
        DrawText("Jornada de Peppo", 210, 130, 45, (Color){ 140, 255, 140, 255 });
        DrawRectangle(180, 230, 440, 230, (Color){ 0, 0, 0, 100 });
        DrawRectangleLines(180, 230, 440, 230, (Color){ 100, 200, 100, 200 });
        DrawText("[1] Modo Infinito", 210, 260, 20, RAYWHITE);
        DrawText("[2] Modo Aventura", 210, 310, 20, RAYWHITE);
        DrawText("[3] Ver Ranking de Pontuacoes", 210, 360, 20, RAYWHITE);
        DrawText("Pressione o numero correspondente para jogar", 205, 420, 14, LIGHTGRAY);
        return;
    }

    if (jogo->estado == ESTADO_RANKING) {
        DrawText("RANKING DE PONTUACOES", 220, 80, 30, DARKGREEN);
        for (int i = 0; i < jogo->numScores && i < 8; i++) {
            char buffer[50];
            snprintf(buffer, sizeof(buffer), "%d. %d pontos", i + 1, jogo->scores[i]);
            DrawText(buffer, 320, 150 + (i * 35), 20, DARKGRAY);
        }
        DrawText("Pressione ENTER para voltar ao Menu", 230, 500, 18, GRAY);
        return;
    }

    DrawRectangleGradientV(0, 0, 800, 600, 
                          (Color){ 100, 180, 240, 255 }, 
                          (Color){ 210, 235, 250, 255 });

    for (int l = 0; l < GRID_LINHAS; l++) {
        for (int c = 0; c < GRID_COLUNAS; c++) {
            if (jogo->bgGrid[l][c] == 1) {
                DrawRectangle(c * 80 - (int)(jogo->camX * 0.2f) % 80, l * 60, 80, 60, (Color){ 255, 255, 255, 10 });
            }
        }
    }

    float solY = 180.0f - jogo->camY * 0.05f;
    DrawCircle(680 - (int)(jogo->camX * 0.1f), (int)solY, 55, (Color){ 255, 250, 200, 180 });
    DrawCircle(680 - (int)(jogo->camX * 0.1f), (int)solY, 42, (Color){ 255, 255, 230, 230 });

    float tempo = (float)GetTime();
    
    float nuvem1X = (int)(tempo * 15.0f - jogo->camX * 0.2f) % 950 - 100;
    float nuvem1Y = 120.0f - jogo->camY * 0.1f;
    DrawCircle((int)nuvem1X, (int)nuvem1Y, 25, (Color){ 255, 255, 255, 200 });
    DrawCircle((int)nuvem1X + 20, (int)nuvem1Y - 10, 30, (Color){ 255, 255, 255, 200 });
    DrawCircle((int)nuvem1X + 45, (int)nuvem1Y, 22, (Color){ 255, 255, 255, 200 });

    float nuvem2X = (int)(tempo * 10.0f + 400 - jogo->camX * 0.3f) % 1000 - 150;
    float nuvem2Y = 200.0f - jogo->camY * 0.12f;
    DrawCircle((int)nuvem2X, (int)nuvem2Y, 35, (Color){ 255, 255, 255, 170 });
    DrawCircle((int)nuvem2X + 30, (int)nuvem2Y - 15, 45, (Color){ 255, 255, 255, 170 });
    DrawCircle((int)nuvem2X + 65, (int)nuvem2Y, 30, (Color){ 255, 255, 255, 170 });

    float montanha1Y = 480.0f - jogo->camY * 0.15f;
    DrawCircle(100 - (int)(jogo->camX * 0.15f), (int)montanha1Y + 20, 260, (Color){ 70, 130, 130, 255 });
    DrawCircle(500 - (int)(jogo->camX * 0.15f), (int)montanha1Y + 40, 320, (Color){ 60, 120, 125, 255 });

    float montanha2Y = 510.0f - jogo->camY * 0.3f;
    DrawCircle(-20 - (int)(jogo->camX * 0.25f), (int)montanha2Y, 180, (Color){ 35, 110, 65, 255 });
    DrawCircle(320 - (int)(jogo->camX * 0.25f), (int)montanha2Y + 20, 220, (Color){ 45, 125, 75, 255 });
    DrawCircle(750 - (int)(jogo->camX * 0.25f), (int)montanha2Y - 10, 200, (Color){ 30, 100, 55, 255 });

    float lagoaY = 510.0f - jogo->camY;
    if (lagoaY < 650) {
        DrawRectangleGradientV(0, (int)lagoaY, 800, 600, 
                              (Color){ 35, 135, 175, 255 }, 
                              (Color){ 15, 65, 110, 255 });

        DrawRectangle(0, (int)lagoaY - 6, 800, 8, (Color){ 195, 160, 105, 255 });

        float onda = (float)sin(tempo * 2.0) * 10.0f;
        DrawRectangle(60 + (int)onda, (int)lagoaY + 15, 120, 3, (Color){ 255, 255, 255, 120 });
        DrawRectangle(380 - (int)onda, (int)lagoaY + 28, 180, 3, (Color){ 255, 255, 255, 100 });
        DrawRectangle(200 + (int)onda, (int)lagoaY + 50, 90, 3, (Color){ 255, 255, 255, 80 });

        DrawEllipse(140, (int)lagoaY + 35, 38, 12, (Color){ 40, 140, 60, 255 });
        DrawCircle(155, (int)lagoaY + 33, 4, (Color){ 255, 220, 100, 255 });

        DrawEllipse(620, (int)lagoaY + 50, 48, 14, (Color){ 40, 140, 60, 255 });
        DrawCircle(600, (int)lagoaY + 48, 5, (Color){ 240, 150, 200, 255 });
    }

    for (int i = 0; i < jogo->numPlataformas; i++) {
        Rectangle rectDestino = jogo->plataformas[i].rect;
        rectDestino.y -= jogo->camY;
        rectDestino.x -= jogo->camX;

        if (i == 0 && jogo->estado == ESTADO_VERTICAL) {
            DrawRectangleRec(rectDestino, (Color){ 45, 150, 65, 255 });
            DrawRectangle(rectDestino.x, rectDestino.y + 12, rectDestino.width, rectDestino.height - 12, (Color){ 110, 70, 45, 255 });
            DrawRectangle(rectDestino.x, rectDestino.y + 10, rectDestino.width, 3, (Color){ 30, 110, 45, 255 });
        } else {
            DrawRectangleRec(rectDestino, jogo->plataformas[i].cor);
            DrawRectangle(rectDestino.x, rectDestino.y, rectDestino.width, 4, (Color){ 180, 120, 70, 255 });
            DrawRectangle(rectDestino.x, rectDestino.y + rectDestino.height - 3, rectDestino.width, 3, (Color){ 60, 30, 15, 255 });
        }
    }

    if (jogo->itemObjetivo.ativo && jogo->estado == ESTADO_HORIZONTAL) {
        float ix = jogo->itemObjetivo.pos.x - jogo->camX;
        float iy = jogo->itemObjetivo.pos.y - jogo->camY + sinf(tempo * 4.0f) * 6.0f;
        float pulso = sinf(tempo * 6.0f) * 4.0f;

        DrawCircle((int)ix, (int)iy, jogo->itemObjetivo.raio + 8.0f + pulso, (Color){ 120, 230, 255, 90 });
        DrawPoly((Vector2){ ix, iy }, 6, jogo->itemObjetivo.raio, tempo * 45.0f, SKYBLUE);
        DrawPolyLinesEx((Vector2){ ix, iy }, 6, jogo->itemObjetivo.raio, tempo * 45.0f, 3.0f, WHITE);
        DrawCircle((int)(ix - 5.0f), (int)(iy - 5.0f), 4.0f, (Color){ 255, 255, 255, 210 });
    }

    if (jogo->estado == ESTADO_HORIZONTAL) {
        for (int i = 0; i < jogo->numJatos; i++) {
            if (jogo->jatos[i].ativa) {
                float jx = jogo->jatos[i].pos.x - jogo->camX;
                float jy = jogo->jatos[i].pos.y - jogo->camY;
                float r = jogo->jatos[i].raio;

                DrawCircle((int)jx, (int)jy, r + 3.0f, (Color){ 80, 190, 255, 130 });
                DrawCircle((int)jx, (int)jy, r, (Color){ 30, 144, 255, 230 });
                DrawCircle((int)(jx - r * 0.3f), (int)(jy - r * 0.3f), r * 0.35f, (Color){ 210, 245, 255, 220 });
            }
        }
    }

    for (int i = 0; i < jogo->numMoscas; i++) {
        if (jogo->moscas[i].ativa) {
            Rectangle rectDestino = { 
                jogo->moscas[i].pos.x + 15.0f - jogo->camX, 
                (jogo->moscas[i].pos.y - jogo->camY) + 15.0f, 
                30, 30 
            };
            
            Texture2D texturaAtual = jogo->texMosca[jogo->moscas[i].frameAtual];
            Rectangle rectOrigem = { 0, 0, (float)texturaAtual.width, (float)texturaAtual.height };
            
            if (jogo->moscas[i].vel.x > 0) rectOrigem.width = -rectOrigem.width;

            DrawTexturePro(texturaAtual, rectOrigem, rectDestino, (Vector2){ 15.0f, 15.0f }, 0.0f, WHITE);
        }
    }

    for (int i = 0; i < jogo->numAbelhas; i++) {
        if (jogo->abelhas[i].ativa) {
            Rectangle rectDestino = {
                jogo->abelhas[i].pos.x + 25.0f - jogo->camX,
                (jogo->abelhas[i].pos.y - jogo->camY) + 25.0f,
                50, 50
            };

            Texture2D texturaAtual = jogo->texAbelha[jogo->abelhas[i].frameAtual];
            Rectangle rectOrigem = { 0, 0, (float)texturaAtual.width, (float)texturaAtual.height };

            if (jogo->abelhas[i].direcao == DIR_DIREITA) rectOrigem.width = -rectOrigem.width;

            DrawTexturePro(texturaAtual, rectOrigem, rectDestino, (Vector2){ 25.0f, 25.0f }, 0.0f, WHITE);
        }
    }

    Texture2D texAtualSapo;
    float renderSapoX = jogo->sapo.pos.x;
    float renderSapoY = jogo->sapo.pos.y;

    if (jogo->estado == ESTADO_GAMEOVER) {
        texAtualSapo = jogo->texSapoMorto;
        if (jogo->morreuPorAbelha) {
            renderSapoX = jogo->posMorteX;
            renderSapoY = jogo->posMorteY;
        } else {
            renderSapoY = jogo->camY + 550.0f;
        }
    } else {
        if (jogo->sapo.animState == SAPO_PULANDO) {
            texAtualSapo = jogo->texSapoPuloInicial;
        } else if (jogo->sapo.animState == SAPO_NO_AR) {
            texAtualSapo = jogo->texSapoNoAr;
        } else {
            texAtualSapo = jogo->texSapoBase;
        }
    }

    Rectangle rectDestinoSapo = { 
        renderSapoX + 25.0f - jogo->camX, 
        (renderSapoY - jogo->camY) + 25.0f, 
        50, 50 
    };
    Rectangle rectOrigemSapo = { 0, 0, (float)texAtualSapo.width, (float)texAtualSapo.height };

    if (jogo->sapo.direcao == DIR_DIREITA) rectOrigemSapo.width = -rectOrigemSapo.width;

    DrawTexturePro(texAtualSapo, rectOrigemSapo, rectDestinoSapo, (Vector2){ 25.0f, 25.0f }, 0.0f, WHITE);

    if (jogo->estado == ESTADO_GAMEOVER) {
        DrawText("GAME OVER!", 280, 220, 40, RED);
        if (jogo->tempoGameover >= 3.0f) {
            DrawText("Pressione 'R' para reiniciar ou 'M' para o Menu", 180, 300, 20, DARKGRAY);
        }
    }

    if (jogo->estado == ESTADO_VITORIA) {
        DrawRectangle(0, 0, 800, 600, (Color){ 0, 0, 0, 120 });
        DrawText("VITORIA!", 310, 200, 44, GOLD);
        char bufPts[60];
        snprintf(bufPts, sizeof(bufPts), "Pontuacao Final: %d", jogo->sapo.pontos);
        DrawText(bufPts, 285, 260, 24, RAYWHITE);
        if (jogo->tempoVitoria >= 1.5f) {
            DrawText("Pressione 'R' para jogar de novo ou 'M' para o Menu", 165, 320, 20, LIGHTGRAY);
        }
    }

    DrawRectangle(10, 10, 280, 55, (Color){ 0, 0, 0, 120 });
    DrawRectangleLines(10, 10, 280, 55, (Color){ 255, 255, 255, 80 });

    DrawText(jogo->msgStatus, 20, 16, 18, WHITE);
    
    char txtInfo[60];
    if (jogo->estado == ESTADO_VERTICAL) {
        snprintf(txtInfo, sizeof(txtInfo), "Altura: %.0fm", (400.0f - jogo->altMax) / 10.0f);
    } else {
        snprintf(txtInfo, sizeof(txtInfo), "Pontos: %d | Dist: %.0fm", jogo->sapo.pontos, jogo->sapo.pos.x / 10.0f);
    }
    DrawText(txtInfo, 20, 38, 16, GREEN);

    if (jogo->estado == ESTADO_HORIZONTAL) {
        DrawText("A/D ou Setas: Mover | Espaco/W: Pular | Clique Esq: Jato de Agua", 12, 578, 15, WHITE);
    } else {
        DrawText("Controles: A/D ou Setas (Mover), Segurar Espaco/W (Pular continuo)", 12, 578, 15, WHITE);
    }
}

void DestruirJogo(Jogo *jogo) {
    if (jogo == NULL) return;

    LimparPilha(&jogo->historico);

    UnloadTexture(jogo->texSapoBase);
    UnloadTexture(jogo->texSapoPuloInicial);
    UnloadTexture(jogo->texSapoNoAr);
    UnloadTexture(jogo->texSapoMorto);
    
    for (int i = 0; i < 5; i++) {
        UnloadTexture(jogo->texMosca[i]);
    }

    for (int i = 0; i < 2; i++) {
        UnloadTexture(jogo->texAbelha[i]);
    }

    UnloadMusicStream(jogo->musicaMenu);
    UnloadMusicStream(jogo->musicaJogo);
    UnloadMusicStream(jogo->musicaGameover);

    if (jogo->plataformas != NULL) free(jogo->plataformas);
    if (jogo->moscas != NULL) free(jogo->moscas);
    if (jogo->abelhas != NULL) free(jogo->abelhas);
    if (jogo->jatos != NULL) free(jogo->jatos);

    free(jogo);
}