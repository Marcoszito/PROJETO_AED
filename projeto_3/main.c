//Integrantes do projeto: Marcos Vinicius Aires de Medeiros, José Bernardo da Silva
#include "jogo.h"

int main(void) {
    const int larguraTela = 800;
    const int alturaTela = 600;

    InitWindow(larguraTela, alturaTela, "Jornada de Peppo");
    InitAudioDevice(); 
    SetTargetFPS(60);

    Jogo *jogo = CriarJogo(larguraTela, alturaTela);

    while (!WindowShouldClose()) {
        AtualizarJogo(jogo);
        AtualizarMusicas(jogo);

        BeginDrawing();
        ClearBackground(RAYWHITE);
        DesenharJogo(jogo);
        EndDrawing();
    }

    DestruirJogo(jogo);
    CloseAudioDevice(); 
    CloseWindow();

    return 0;
}