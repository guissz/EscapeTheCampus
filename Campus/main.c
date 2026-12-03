#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>

#define LARGURA_TELA 1280
#define ALTURA_TELA 720
#define FPS 60.0

// Jogador
typedef struct {
	float x, y;
	float largura, altura;
	float velocidade_x, velocidade_y;
	int frame_atual;
	int direcao;
	float tamanho_frame;
	ALLEGRO_BITMAP *spritesheet;
} Jogador;

// HUD
typedef struct {
	int pontuacao;
	int segundos_restantes;
	int enigmas_resolvidos;
	int total_enigmas;
	int fase_atual;
} HUD;

// Enigma 1
typedef struct {
	int num1;
	int num2;
	int bits[8];
	int tentativa_atual;
	int tempo_erro;
	int tempo_acerto;
	bool resolvido;
	bool erro;
	bool acertou;
} EnigmaALU;

// Enigma 2
typedef struct {
	int valores_hex[4];
	int slots[4];
	int selecionado_origem;
	int tentativa_atual;
	int tempo_erro;
	int tempo_acerto;
	bool resolvido;
	bool erro;
	bool acertou;
} EnigmaRegistradores;

// Enigma 3
typedef struct {
	char codigo_linha1[64];
	char codigo_linha2[64];
	char codigo_linha3[64];
	char resposta_correta[32];
	char input_jogador[32];
	int tamanho_input;
	int tentativa_atual;
	int tempo_erro;
	int tempo_acerto;
	bool resolvido;
	bool erro;
	bool acertou;
} EnigmaAlgoritmo;

// Enigma 4
typedef struct {
	int codigos[3];                  
	char descricoes[3][64];          
	int conexoes[3];
	int id_esquerda[3];
	int id_direita[3];
	int selecionado_codigo;
	int tentativa_atual;
	int tempo_erro;
	int tempo_acerto;
	bool resolvido;
	bool erro;
	bool acertou;
} EnigmaWeb;

// Enigma 5
typedef struct {
	char tokens[8][32];
	int slots[8];
	int selecionado_origem;
	int tentativa_atual;
	int tempo_erro;
	int tempo_acerto;
	bool resolvido;
	bool erro;
	bool acertou;
} EnigmaBD;

// Enigma 6
typedef struct {
	int a;
	int b;
	int c;
	int x_vertice;
	int y_minimo; 
	int x_ponteiro; 
	int x_min; 
	int x_max; 
	int tentativa_atual;
	int tempo_erro;
	int tempo_acerto;
	bool resolvido;
	bool erro;
	bool acertou;
} EnigmaCalculo;

// Enigma 7
typedef struct {
	int x1, y1;
	int x2, y2;
	int m_correto;
	int m_dial;
	int m_min;
	int m_max;
	int tentativa_atual;
	int tempo_erro;
	int tempo_acerto;
	bool resolvido;
	bool erro;
	bool acertou;
} EnigmaGA;

// MÁQUINA DE ESTADO
typedef enum { 
	ESTADO_MENU,
	ESTADO_INTRO,
	ESTADO_FASE1,
	ESTADO_FASE2,
	ESTADO_ENIGMA1, 
	ESTADO_ENIGMA2, 
	ESTADO_ENIGMA3, 
	ESTADO_ENIGMA4,
	ESTADO_ENIGMA5,
	ESTADO_ENIGMA6,
	ESTADO_ENIGMA7,
	ESTADO_VITORIA,
	ESTADO_GAMEOVER,
	ESTADO_SAIR 
} Estado;

// FUNÇÕES
void gerar_numeros_alu(EnigmaALU *alu) {
	alu->num1 = (rand() % 15) + 1;
	alu->num2 = (rand() % 15) + 1;

	for (int i = 0; i < 8; i++) {
		alu->bits[i] = 0;
	}
	alu->tentativa_atual = 0;
	alu->resolvido = false;
	alu->erro = false;
	alu->tempo_erro = 0;
	alu->acertou = false;
	alu->tempo_acerto = 0;
}

void gerar_registradores(EnigmaRegistradores *reg) {
	int conjuntos[4][4] = {
		{ 0x7B, 0x28, 0x8B, 0x59 },
		{ 0xA7, 0x60, 0xBF, 0x7A }, 
		{ 0x41, 0x0D, 0xCA, 0x40 }, 
		{ 0x86, 0x15, 0xB2, 0x43 }  
	};

	int indice = rand() % 4;
	for (int i = 0; i < 4; i++) {
		reg->slots[i] = conjuntos[indice][i];
		reg->valores_hex[i] = conjuntos[indice][i];
	}

	reg->selecionado_origem = -1;
	reg->tentativa_atual = 0;
	reg->resolvido = false;
	reg->erro = false;
	reg->tempo_erro = 0;
	reg->acertou = false;
	reg->tempo_acerto = 0;
}

void gerar_algoritmo(EnigmaAlgoritmo *alg) {
	sprintf_s(alg->codigo_linha1, sizeof(alg->codigo_linha1), "int vetor[5] = {10, 20, 30, 40, 50};");
	sprintf_s(alg->codigo_linha2, sizeof(alg->codigo_linha2), "for(int i = 0; i < ___; i++) {");
	sprintf_s(alg->codigo_linha3, sizeof(alg->codigo_linha3), "    soma += vetor[i]; }");
	sprintf_s(alg->resposta_correta, sizeof(alg->resposta_correta), "5");

	memset(alg->input_jogador, 0, sizeof(alg->input_jogador));
	alg->tamanho_input = 0;
	
	alg->tentativa_atual = 0;
	alg->resolvido = false;
	alg->erro = false;
	alg->tempo_erro = 0;
	alg->acertou = false;
	alg->tempo_acerto = 0;
}

void gerar_enigma_web(EnigmaWeb *web) {
	int base_codigos[3] = { 200, 404, 500 };
	char *base_desc[3] = {
		"OK (Sucesso na requisicao)",
		"Not Found (Recurso nao encontrado)",
		"Internal Server Error (Erro no servidor)"
	};

	int indices_esq[3] = { 0, 1, 2 };
	int indices_dir[3] = { 0, 1, 2 };

	for (int i = 2; i > 0; i--) {
		int j = rand() % (i + 1);
		int temp = indices_esq[i];
		indices_esq[i] = indices_esq[j];
		indices_esq[j] = temp;
	}

	for (int i = 2; i > 0; i--) {
		int j = rand() % (i + 1);
		int temp = indices_dir[i];
		indices_dir[i] = indices_dir[j];
		indices_dir[j] = temp;
	}

	for (int i = 0; i < 3; i++) {
		web->codigos[i] = base_codigos[indices_esq[i]];
		web->id_esquerda[i] = indices_esq[i];
	}

	for (int j = 0; j < 3; j++) {
		sprintf_s(web->descricoes[j], sizeof(web->descricoes[j]), "%s", base_desc[indices_dir[j]]);
		web->id_direita[j] = indices_dir[j];
	}

	for (int i = 0; i < 3; i++) {
		web->conexoes[i] = -1;
	}

	web->selecionado_codigo = -1;
	web->tentativa_atual = 0;
	web->resolvido = false;
	web->erro = false;
	web->tempo_erro = 0;
	web->acertou = false;
	web->tempo_acerto = 0;
}

void gerar_banco_dados(EnigmaBD *bd) {
	char* originais[8] = { "SELECT", "*", "FROM", "users", "WHERE", "status", "=", "'ACTIVE'" };

	for (int i = 0; i < 8; i++) {
		sprintf_s(bd->tokens[i], sizeof(bd->tokens[i]), "%s", originais[i]);
		bd->slots[i] = i;
	}

	for (int i = 7; i > 0; i--) {
		int j = rand() % (i + 1);
		int temp = bd->slots[i];
		bd->slots[i] = bd->slots[j];
		bd->slots[j] = temp;
	}

	bd->selecionado_origem = -1;
	bd->tentativa_atual = 0;
	bd->resolvido = false;
	bd->erro = false;
	bd->tempo_erro = 0;
	bd->acertou = false;
	bd->tempo_acerto = 0;
}

int avaliar_enigma_calculo(const EnigmaCalculo *e, int x) {
	return e->a * (x * x) + e->b * x + e->c;
}

void gerar_enigma_calculo(EnigmaCalculo* e) {
	const int catalogo[][5] = {
		{ 1, -4,  5,  2, 1 },
		{ 1, -6, 11,  3, 2 },
		{ 1,  2,  3, -1, 2 },
		{ 2, -8,  9,  2, 1 },
		{ 1, -2,  4,  1, 3 }
	};

	int total_funcoes = (int)(sizeof(catalogo) / sizeof(catalogo[0]));
	int idx = rand() % total_funcoes;

	e->a = catalogo[idx][0];
	e->b = catalogo[idx][1];
	e->c = catalogo[idx][2];
	e->x_vertice = catalogo[idx][3];
	e->y_minimo = catalogo[idx][4];

	e->x_min = -5;
	e->x_max = 5;

	e->tentativa_atual = 0;
	e->tempo_erro = 0;
	e->tempo_acerto = 0;
	e->resolvido = false;
	e->erro = false;
	e->acertou = false;

	do {
		e->x_ponteiro = e->x_min + (rand() % (e->x_max - e->x_min + 1));
	} while (e->x_ponteiro == e->x_vertice);
}

void gerar_enigma_ga(EnigmaGA *ga) {
	const int catalogo[][5] = {
		{  1,  2,  3,  6,  2 },
		{  0,  1,  2,  5,  2 },
		{ -2, -1,  1,  5,  2 },
		{  1,  5,  4, -1, -2 }, 
		{  0,  3,  3,  3,  0 }  
	};

	int total = (int)(sizeof(catalogo) / sizeof(catalogo[0]));
	int idx = rand() % total;

	ga->x1 = catalogo[idx][0];
	ga->y1 = catalogo[idx][1];
	ga->x2 = catalogo[idx][2];
	ga->y2 = catalogo[idx][3];
	ga->m_correto = catalogo[idx][4];

	ga->m_min = -5;
	ga->m_max = 5;

	ga->tentativa_atual = 0;
	ga->tempo_erro = 0;
	ga->tempo_acerto = 0;
	ga->resolvido = false;
	ga->erro = false;
	ga->acertou = false;

	do {
		ga->m_dial = ga->m_min + (rand() % (ga->m_max - ga->m_min + 1));
	} while (ga->m_dial == ga->m_correto);
}

void reiniciar_jogo(Jogador *jogador, HUD *hud, EnigmaALU *alu, EnigmaRegistradores *reg,
	EnigmaAlgoritmo *alg, EnigmaWeb *web, EnigmaBD *bd, EnigmaCalculo *e, EnigmaGA *ga) {
	jogador->x = 150.0f;
	jogador->y = 300.0f;
	jogador->velocidade_x = 0.0f;
	jogador->velocidade_y = 0.0f;
	jogador->frame_atual = 0;
	jogador->direcao = 0;

	hud->pontuacao = 10000;
	hud->segundos_restantes = 600;
	hud->enigmas_resolvidos = 0;
	hud->fase_atual = 1;
	hud->total_enigmas = 3;

	gerar_numeros_alu(alu);
	gerar_registradores(reg);
	gerar_algoritmo(alg);
	gerar_enigma_web(web);
	gerar_banco_dados(bd);
	gerar_enigma_calculo(e);
	gerar_enigma_ga(ga);
}

int main() {

	// INICIALIZAÇÃO DO ALLEGRO
	al_init();
	al_init_font_addon();
	al_init_ttf_addon();
	al_install_keyboard();
	al_install_mouse();
	al_init_primitives_addon();
	al_init_image_addon();

	ALLEGRO_DISPLAY *display = al_create_display(LARGURA_TELA, ALTURA_TELA);
	al_set_window_title(display, "Escape The Campus - Base");

	ALLEGRO_TIMER *timer = al_create_timer(1.0 / FPS);
	ALLEGRO_EVENT_QUEUE *fila_eventos = al_create_event_queue();
	ALLEGRO_FONT *fonte = al_create_builtin_font();
	ALLEGRO_BITMAP *mapa_fase1 = al_load_bitmap("mapa_fase1.jpg");
	ALLEGRO_BITMAP *mapa_fase2 = NULL;

	al_register_event_source(fila_eventos, al_get_display_event_source(display));
	al_register_event_source(fila_eventos, al_get_timer_event_source(timer));
	al_register_event_source(fila_eventos, al_get_keyboard_event_source());
	al_register_event_source(fila_eventos, al_get_mouse_event_source());

	Estado estado_atual = ESTADO_MENU;
	srand(time(NULL));

	bool rodando = true;
	bool redesenhar = false;

	// INICIALIZAÇÃO DO JOGADOR
	Jogador jogador;
	jogador.x = 150.0f;
	jogador.y = 300.0f;
	jogador.largura = 96.0f;
	jogador.altura = 96.0f;
	jogador.velocidade_x = 0.0f;
	jogador.velocidade_y = 0.0f;
	jogador.tamanho_frame = 48.0f;
	jogador.frame_atual = 0;
	jogador.direcao = 0;
	jogador.spritesheet = al_load_bitmap("player_spritesheet.png");

	// INICIALIZAÇÃO DA HUD
	HUD hud;
	hud.pontuacao = 10000;
	hud.segundos_restantes = 600;
	hud.enigmas_resolvidos = 0;
	hud.fase_atual = 1;
	hud.total_enigmas = 3;

	// INICIALIZAÇÃO DO ENIGMA 1 (ALU)
	EnigmaALU alu;
	gerar_numeros_alu(&alu);

	// INICIALIZAÇÃO DO ENIGMA 2 (REGISTRADORES)
	EnigmaRegistradores reg;
	gerar_registradores(&reg);

	// INICIALIZAÇÃO DO ENIGMA 3 (ALGORITMO)
	EnigmaAlgoritmo alg;
	gerar_algoritmo(&alg);

	// INICIALIZAÇÃO DO ENIGMA 4 (WEB)
	EnigmaWeb web;
	gerar_enigma_web(&web);

	// INICIALIZAÇÃO DO ENIGMA 5 (BANCO DE DADOS)
	EnigmaBD bd;
	gerar_banco_dados(&bd);

	// INICIALIZAÇÃO DO ENIGMA 6 (CÁLCULO)
	EnigmaCalculo e;
	gerar_enigma_calculo(&e);

	// INICIALIZAÇÃO DO ENIGMA 7 (GEOMETRIA ANALÍTICA)
	EnigmaGA ga;
	gerar_enigma_ga(&ga);

	// INICIALIZAÇÃO DO TEMPORIZADOR
	static int contador_tempo = 0;
	al_start_timer(timer);

	// Game Loop
	while (rodando) {
		ALLEGRO_EVENT evento;

		al_wait_for_event(fila_eventos, &evento);

		if (evento.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
			rodando = false;
		}

		// CONTROLE DE TECLAS
		else if (evento.type == ALLEGRO_EVENT_KEY_DOWN) {
			if (estado_atual == ESTADO_VITORIA || estado_atual == ESTADO_GAMEOVER) {
				if (evento.keyboard.keycode == ALLEGRO_KEY_ENTER || evento.keyboard.keycode == ALLEGRO_KEY_ESCAPE) {
					if (mapa_fase1 != NULL) {
						al_destroy_bitmap(mapa_fase1);
						mapa_fase1 = NULL;
					}
					if (mapa_fase2 != NULL) {
						al_destroy_bitmap(mapa_fase2);
						mapa_fase2 = NULL;
					}
					reiniciar_jogo(&jogador, &hud, &alu, &reg, &alg, &web, &bd, &e, &ga);
					contador_tempo = 0;
					estado_atual = ESTADO_MENU;
					redesenhar = true;
				}
			}
			else if (estado_atual == ESTADO_MENU) {
				if (evento.keyboard.keycode == ALLEGRO_KEY_ENTER) {
					estado_atual = ESTADO_INTRO;
					redesenhar = true;
				}
				else if (evento.keyboard.keycode == ALLEGRO_KEY_ESCAPE) {
					rodando = false;
				}
			}
			else if (evento.keyboard.keycode == ALLEGRO_KEY_ESCAPE) {
				if (estado_atual == ESTADO_ENIGMA1 || estado_atual == ESTADO_ENIGMA2 || estado_atual == ESTADO_ENIGMA3) {
					estado_atual = ESTADO_FASE1;
				}
				else if (estado_atual == ESTADO_ENIGMA4 || estado_atual == ESTADO_ENIGMA5 || estado_atual == ESTADO_ENIGMA6 || estado_atual == ESTADO_ENIGMA7) {
					estado_atual = ESTADO_FASE2;
				}
				else {
					rodando = false;
				}
			}

			// MOVIMENTAÇÃO
			if (estado_atual == ESTADO_FASE1 || estado_atual == ESTADO_FASE2) {
				if (evento.keyboard.keycode == ALLEGRO_KEY_W || evento.keyboard.keycode == ALLEGRO_KEY_UP) {
					jogador.velocidade_y = -4.0f;
					jogador.direcao = 1;
				}

				else if (evento.keyboard.keycode == ALLEGRO_KEY_S || evento.keyboard.keycode == ALLEGRO_KEY_DOWN) {
					jogador.velocidade_y = 4.0f;
					jogador.direcao = 0;
				}

				else if (evento.keyboard.keycode == ALLEGRO_KEY_A || evento.keyboard.keycode == ALLEGRO_KEY_LEFT) {
					jogador.velocidade_x = -4.0f;
					jogador.direcao = 2;
				}

				else if (evento.keyboard.keycode == ALLEGRO_KEY_D || evento.keyboard.keycode == ALLEGRO_KEY_RIGHT) {
					jogador.velocidade_x = 4.0f;
					jogador.direcao = 3;
				}

				// INTERAÇÕES FASE 1
				if (estado_atual == ESTADO_FASE1 && evento.keyboard.keycode == ALLEGRO_KEY_E) {
					// Interação com a ALU
					float margem = 20.0f;
					float meio_x = 400.0f - margem;
					float meio_y = 317.0f - margem;
					float meio_largura = 400.0f + (margem * 2);
					float meio_altura = 145.0f + (margem * 2);

					bool perto_da_alu = (jogador.x < meio_x + meio_largura && jogador.x + jogador.largura > meio_x &&
						jogador.y < meio_y + meio_altura && jogador.y + jogador.altura > meio_y);

					if (perto_da_alu && !alu.resolvido) {
						gerar_numeros_alu(&alu);
						estado_atual = ESTADO_ENIGMA1;
						redesenhar = true;
					}

					// Interação com os alocadores
					float alocador_x = 880.0f;
					float alocador_y = 200.0f;
					float alocador_largura = 200.0f;
					float alocador_altura = 150.0f;
					float margem_alocador = 30.0f;

					bool perto_do_alocador = (jogador.x < alocador_x + alocador_largura + margem_alocador &&
						jogador.x + jogador.largura > alocador_x - margem_alocador &&
						jogador.y < alocador_y + alocador_altura + margem_alocador &&
						jogador.y + jogador.altura > alocador_y - margem_alocador);

					if (perto_do_alocador && !reg.resolvido) {
						gerar_registradores(&reg);
						estado_atual = ESTADO_ENIGMA2;
						redesenhar = true;
					}

					float pc_x = 1000.0f;
					float pc_y = 455.0f;
					float pc_largura = 280.0f;
					float pc_altura = 120.0f;
					float margem_pc = 30.0f;

					bool perto_pc = (jogador.x < pc_x + pc_largura + margem_pc && jogador.x + jogador.largura > pc_x - margem_pc &&
						jogador.y < pc_y + pc_altura + margem_pc && jogador.y + jogador.altura > pc_y - margem_pc);

					if (perto_pc && !alg.resolvido) {
						gerar_algoritmo(&alg);
						estado_atual = ESTADO_ENIGMA3;
						redesenhar = true;
					}

					// Interação com a porta para a Fase 2
					bool perto_porta = (alu.resolvido && reg.resolvido && alg.resolvido) &&
						(jogador.x < 1180.0f + 100.0f + 25.0f && jogador.x + jogador.largura > 1180.0f - 25.0f &&
							jogador.y < 200.0f + 160.0f + 25.0f && jogador.y + jogador.altura > 200.0f - 25.0f);

					if (perto_porta) {
						if (mapa_fase1 != NULL) {
							al_destroy_bitmap(mapa_fase1);
							mapa_fase1 = NULL;
						}

						// Inicialização do mapa 2
						mapa_fase2 = al_load_bitmap("mapa_fase2.jpg");

						estado_atual = ESTADO_FASE2;
						jogador.x = 130.0f;
						jogador.y = 300.0f;
						hud.fase_atual = 2;
						hud.enigmas_resolvidos = 0;
						hud.total_enigmas = 4;
					}
				}

				// INTERAÇÕES FASE 2
				else if (estado_atual == ESTADO_FASE2 && evento.keyboard.keycode == ALLEGRO_KEY_E) {
					float margem = 50.0f;

					bool perto_web = !web.resolvido && (
						jogador.x < 245.0f + 90.0f + margem &&
						jogador.x + jogador.largura > 245.0f - margem &&
						jogador.y < 260.0f + 200.0f + margem &&
						jogador.y + jogador.altura > 260.0f - margem
						);

					if (perto_web) {
						gerar_enigma_web(&web);
						estado_atual = ESTADO_ENIGMA4;
						redesenhar = true;
					}

					bool perto_bd = !bd.resolvido && (
						jogador.x < 535.0f + 350.0f + margem &&
						jogador.x + jogador.largura > 535.0f - margem &&
						jogador.y < 300.0f + 110.0f + margem &&
						jogador.y + jogador.altura > 300.0f - margem
						);

					if (perto_bd) {
						gerar_banco_dados(&bd);
						estado_atual = ESTADO_ENIGMA5;
						redesenhar = true;
					}

					bool perto_calc = !e.resolvido && (
						jogador.x < 510.0f + 360.0f + margem &&
						jogador.x + jogador.largura > 510.0f - margem &&
						jogador.y < 570.0f + 80.0f + margem &&
						jogador.y + jogador.altura > 570.0f - margem
						);

					if (perto_calc) {
						gerar_enigma_calculo(&e);
						estado_atual = ESTADO_ENIGMA6;
						redesenhar = true;
					}

					bool perto_ga = !ga.resolvido && (
						jogador.x < 1125.0f + 100.0f + margem &&
						jogador.x + jogador.largura > 1125.0f - margem &&
						jogador.y < 143.0f + 335.0f + margem &&
						jogador.y + jogador.altura > 143.0f - margem
						);

					if (perto_ga) {
						gerar_enigma_ga(&ga);
						estado_atual = ESTADO_ENIGMA7;
						redesenhar = true;
					}

					bool perto_porta_saida = (web.resolvido && bd.resolvido && e.resolvido && ga.resolvido) &&
						(jogador.x < 600.0f + 100.0f + 25.0f && jogador.x + jogador.largura > 600.0f - 25.0f &&
							jogador.y < 30.0f + 120.0f + 25.0f && jogador.y + jogador.altura > 30.0f - 25.0f);

					if (perto_porta_saida) {
						if (mapa_fase2 != NULL) {
							al_destroy_bitmap(mapa_fase2);
							mapa_fase2 = NULL;
						}
						estado_atual = ESTADO_VITORIA;
						redesenhar = true;
					}
				}
			}

			if (estado_atual == ESTADO_ENIGMA6 && !e.resolvido && !e.acertou) {
				if (evento.keyboard.keycode == ALLEGRO_KEY_LEFT || evento.keyboard.keycode == ALLEGRO_KEY_A) {
					if (e.x_ponteiro > e.x_min) {
						e.x_ponteiro--;
						e.erro = false;
						redesenhar = true;
					}
				}
				else if (evento.keyboard.keycode == ALLEGRO_KEY_RIGHT || evento.keyboard.keycode == ALLEGRO_KEY_D) {
					if (e.x_ponteiro < e.x_max) {
						e.x_ponteiro++;
						e.erro = false;
						redesenhar = true;
					}
				}
				else if (evento.keyboard.keycode == ALLEGRO_KEY_ENTER || evento.keyboard.keycode == ALLEGRO_KEY_PAD_ENTER) {
					if (e.x_ponteiro == e.x_vertice) {
						hud.enigmas_resolvidos++;
						if (e.tentativa_atual == 0) {
							hud.pontuacao += 1000;
						}
						e.resolvido = true;
						e.acertou = true;
						e.tempo_acerto = 90;
					}
					else {
						hud.pontuacao -= 500;
						if (hud.pontuacao < 0) hud.pontuacao = 0;
						e.tentativa_atual = 1;
						e.erro = true;
						e.tempo_erro = 120;
					}
					redesenhar = true;
				}
			}

			if (estado_atual == ESTADO_ENIGMA7 && !ga.resolvido && !ga.acertou) {
				if (evento.keyboard.keycode == ALLEGRO_KEY_LEFT || evento.keyboard.keycode == ALLEGRO_KEY_A) {
					if (ga.m_dial > ga.m_min) {
						ga.m_dial--;
						ga.erro = false;
						redesenhar = true;
					}
				}
				else if (evento.keyboard.keycode == ALLEGRO_KEY_RIGHT || evento.keyboard.keycode == ALLEGRO_KEY_D) {
					if (ga.m_dial < ga.m_max) {
						ga.m_dial++;
						ga.erro = false;
						redesenhar = true;
					}
				}
				else if (evento.keyboard.keycode == ALLEGRO_KEY_ENTER || evento.keyboard.keycode == ALLEGRO_KEY_PAD_ENTER) {
					if (ga.m_dial == ga.m_correto) {
						hud.enigmas_resolvidos++;
						if (ga.tentativa_atual == 0) {
							hud.pontuacao += 1000;
						}
						ga.resolvido = true;
						ga.acertou = true;
						ga.tempo_acerto = 90;
					}
					else {
						hud.pontuacao -= 500;
						if (hud.pontuacao < 0) hud.pontuacao = 0;
						ga.tentativa_atual = 1;
						ga.erro = true;
						ga.tempo_erro = 120;
					}
					redesenhar = true;
				}
			}
		}

		else if (evento.type == ALLEGRO_EVENT_KEY_UP) {
			if (estado_atual == ESTADO_FASE1 || estado_atual == ESTADO_FASE2) {
				if (evento.keyboard.keycode == ALLEGRO_KEY_W || evento.keyboard.keycode == ALLEGRO_KEY_UP ||
					evento.keyboard.keycode == ALLEGRO_KEY_S || evento.keyboard.keycode == ALLEGRO_KEY_DOWN) {
					jogador.velocidade_y = 0.0f;
				}
				if (evento.keyboard.keycode == ALLEGRO_KEY_A || evento.keyboard.keycode == ALLEGRO_KEY_LEFT ||
					evento.keyboard.keycode == ALLEGRO_KEY_D || evento.keyboard.keycode == ALLEGRO_KEY_RIGHT) {
					jogador.velocidade_x = 0.0f;
				}
			}
		}

		// LÓGICA DOS ENIGMAS COM TECLADO
		else if (evento.type == ALLEGRO_EVENT_KEY_CHAR) {
			// Lógica enigma 3
			if (estado_atual == ESTADO_ENIGMA3) {
				if (evento.keyboard.keycode == ALLEGRO_KEY_BACKSPACE) {
					if (alg.tamanho_input > 0) {
						alg.tamanho_input--;
						alg.input_jogador[alg.tamanho_input] = '\0';
					}
				}
				else if (evento.keyboard.keycode == ALLEGRO_KEY_ENTER) {
					if (strcmp(alg.input_jogador, alg.resposta_correta) == 0) {
						hud.enigmas_resolvidos++;
						
						if (alg.tentativa_atual == 0) {
							hud.pontuacao += 1000;
						}

						alg.resolvido = true;
						alg.acertou = true;
						alg.tempo_acerto = 90;
					}
					else {
						hud.pontuacao -= 500;
						if (hud.pontuacao < 0) hud.pontuacao = 0;
						alg.tentativa_atual = 1;
						alg.erro = true;
						alg.tempo_erro = 120;
					}
				}
				else {
					int keycode = evento.keyboard.keycode;
					char c = '\0';

					if (keycode >= ALLEGRO_KEY_0 && keycode <= ALLEGRO_KEY_9) {
						c = '0' + (keycode - ALLEGRO_KEY_0);
					}
					else if (keycode >= ALLEGRO_KEY_PAD_0 && keycode <= ALLEGRO_KEY_PAD_9) {
						c = '0' + (keycode - ALLEGRO_KEY_PAD_0);
					}

					if (c != '\0' && alg.tamanho_input < 31) {
						alg.input_jogador[alg.tamanho_input] = c;
						alg.tamanho_input++;
						alg.input_jogador[alg.tamanho_input] = '\0';
					}
				}
				redesenhar = true;
			}


		}

		// LÓGICA DOS ENIGMAS COM MOUSE
		else if (evento.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
			float mouse_x = evento.mouse.x;
			float mouse_y = evento.mouse.y;

			// Lógica Enigma 1
			if (estado_atual == ESTADO_ENIGMA1) {
				float x_inicio = LARGURA_TELA / 2 - 220;
				float y_bits = 205;
				float largura_bit = 45;
				float altura_bit = 60;

				for (int i = 0; i < 8; i++) {
					float bit_x = x_inicio + (i * 55);

					if (mouse_x >= bit_x && mouse_x <= bit_x + largura_bit && mouse_y >= y_bits && mouse_y <= y_bits + altura_bit) {
						alu.bits[i] = 1 - alu.bits[i];
						alu.erro = false;
						redesenhar = true;
						break;
					}
				}

				float botao_x = LARGURA_TELA / 2 - 100;
				float botao_y = 350;
				float botao_largura = 200;
				float botao_altura = 50;

				if (mouse_x >= botao_x && mouse_x <= botao_x + botao_largura && mouse_y >= botao_y && mouse_y <= botao_y + botao_altura) {
					int resposta_jogador = 0;
					for (int i = 0; i < 8; i++) {
						resposta_jogador = (resposta_jogador * 2) + alu.bits[i];
					}

					int resposta_correta = alu.num1 + alu.num2;

					if (resposta_jogador == resposta_correta) {
						hud.enigmas_resolvidos++;

						if (alu.tentativa_atual == 0) {
							hud.pontuacao += 1000;
						}

						alu.resolvido = true;
						alu.acertou = true;
						alu.tempo_acerto = 90;

					}
					else {
						hud.pontuacao -= 500;
						if (hud.pontuacao < 0) hud.pontuacao = 0;
						alu.tentativa_atual = 1;
						alu.erro = true;
						alu.tempo_erro = 120;
					}
					redesenhar = true;
				}
			}

			// Lógica enigma 2
			else if (estado_atual == ESTADO_ENIGMA2) {
				float largura_slot = 100;
				float altura_slot = 60;
				float inicio_x = LARGURA_TELA / 2 - 230;
				float y_slots = 210;

				for (int i = 0; i < 4; i++) {
					float slot_x = inicio_x + (i * 120);

					if (mouse_x >= slot_x && mouse_x <= slot_x + largura_slot &&
						mouse_y >= y_slots && mouse_y <= y_slots + altura_slot) {

						if (reg.selecionado_origem == -1) {
							reg.selecionado_origem = i;
						}
						else {
							int temp = reg.slots[reg.selecionado_origem];
							reg.slots[reg.selecionado_origem] = reg.slots[i];
							reg.slots[i] = temp;
							reg.selecionado_origem = -1;
						}
						reg.erro = false;
						redesenhar = true;
						break;
					}
				}

				float botao_x = LARGURA_TELA / 2 - 100;
				float botao_y = 340;
				float botao_largura = 200;
				float botao_altura = 50;

				if (mouse_x >= botao_x && mouse_x <= botao_x + botao_largura &&
					mouse_y >= botao_y && mouse_y <= botao_y + botao_altura) {

					bool ordenado = true;
					for (int i = 0; i < 3; i++) {
						if (reg.slots[i] > reg.slots[i + 1]) {
							ordenado = false;
							break;
						}
					}

					if (ordenado) {
						hud.enigmas_resolvidos++;
						if (reg.tentativa_atual == 0) {
							hud.pontuacao += 1000;
						}
						reg.resolvido = true;
						reg.acertou = true;
						reg.tempo_acerto = 90;
					}
					else {
						hud.pontuacao -= 500;
						if (hud.pontuacao < 0) hud.pontuacao = 0;
						reg.tentativa_atual = 1;
						reg.erro = true;
						reg.tempo_erro = 120;
					}
					redesenhar = true;
				}
			}

			// Lógica Enigma 4
			else if (estado_atual == ESTADO_ENIGMA4) {
				float x_codigos = 200.0f;
				float y_codigos = 180.0f; 
				float largura_botao = 120.0f;
				float altura_botao = 60.0f;
				float espacamento = 90.0f;

				for (int i = 0; i < 3; i++) {
					float y_posicao = y_codigos + (i * espacamento);
					if (mouse_x >= x_codigos && mouse_x <= x_codigos + largura_botao && mouse_y >= y_posicao && mouse_y <= y_posicao + altura_botao) {
						web.selecionado_codigo = i;
						redesenhar = true;
						break;
					}
				}

				float x_descricao = 700.0f;
				float y_descricao = 180.0f; 
				float largura_descricao = 380.0f;

				for (int j = 0; j < 3; j++) {
					float y_pos = y_descricao + (j * espacamento);
					if (mouse_x >= x_descricao && mouse_x <= x_descricao + largura_descricao && mouse_y >= y_pos && mouse_y <= y_pos + altura_botao) {
						if (web.selecionado_codigo != -1) {
							web.conexoes[web.selecionado_codigo] = j;
							web.selecionado_codigo = -1;
							redesenhar = true;
						}
						break;
					}

				}

				float botao_x = LARGURA_TELA / 2 - 100;
				float botao_y = 500;
				float botao_largura = 200;
				float botao_altura = 50;

				if (mouse_x >= botao_x && mouse_x <= botao_x + botao_largura && mouse_y >= botao_y && mouse_y <= botao_y + botao_altura) {
					bool correto = true;
					for (int i = 0; i < 3; i++) {
						int destino = web.conexoes[i];
						if (destino == -1 || web.id_esquerda[i] != web.id_direita[destino]) {
							correto = false;
							break;
						}
					}

					if (correto) {
						hud.enigmas_resolvidos++;
						if (web.tentativa_atual == 0) {
							hud.pontuacao += 1000;
						}
						web.resolvido = true;
						web.acertou = true;
						web.tempo_acerto = 90;
					}
					else {
						hud.pontuacao -= 500;
						if (hud.pontuacao < 0) hud.pontuacao = 0;
						web.tentativa_atual = 1;
						web.erro = true;
						web.tempo_erro = 120;
					}
					redesenhar = true;
				}
			}

			// Lógica Enigma 5
			else if (estado_atual == ESTADO_ENIGMA5) {
				float largura_bloco = 130.0f;
				float altura_bloco = 55.0f;
				float inicio_x = LARGURA_TELA / 2 - 280.0f;
				float y_linha1 = 250.0f;
				float y_linha2 = 330.0f;

				for (int i = 0; i < 8; i++) {
					float bloco_x, bloco_y;
					if (i < 4) {
						bloco_x = inicio_x + (i * 145.0f);
						bloco_y = y_linha1;
					}
					else {
						bloco_x = inicio_x + ((i - 4) * 145.0f);
						bloco_y = y_linha2;
					}

					if (mouse_x >= bloco_x && mouse_x <= bloco_x + largura_bloco &&
						mouse_y >= bloco_y && mouse_y <= bloco_y + altura_bloco) {

						if (bd.selecionado_origem == -1) {
							bd.selecionado_origem = i;
						}
						else {
							int temp = bd.slots[bd.selecionado_origem];
							bd.slots[bd.selecionado_origem] = bd.slots[i];
							bd.slots[i] = temp;
							bd.selecionado_origem = -1;
						}
						bd.erro = false;
						redesenhar = true;
						break;
					}
				}

				float botao_x = LARGURA_TELA / 2 - 100.0f;
				float botao_y = 445.0f;
				float botao_largura = 200.0f;
				float botao_altura = 50.0f;

				if (mouse_x >= botao_x && mouse_x <= botao_x + botao_largura &&
					mouse_y >= botao_y && mouse_y <= botao_y + botao_altura) {

					bool correto = true;
					for (int i = 0; i < 8; i++) {
						if (bd.slots[i] != i) {
							correto = false;
							break;
						}
					}

					if (correto) {
						hud.enigmas_resolvidos++;
						if (bd.tentativa_atual == 0) {
							hud.pontuacao += 1000;
						}
						bd.resolvido = true;
						bd.acertou = true;
						bd.tempo_acerto = 90;
					}
					else {
						hud.pontuacao -= 500;
						if (hud.pontuacao < 0) hud.pontuacao = 0;
						bd.tentativa_atual = 1;
						bd.erro = true;
						bd.tempo_erro = 120;
					}
					redesenhar = true;
				}
			}

			// Botão COMEÇAR!
			else if (estado_atual == ESTADO_INTRO) {
				float btn_x = LARGURA_TELA / 2.0f - 120.0f;
				float btn_y = 605.0f;
				float btn_larg = 240.0f;
				float btn_alt = 50.0f;

				if (mouse_x >= btn_x && mouse_x <= btn_x + btn_larg &&
					mouse_y >= btn_y && mouse_y <= btn_y + btn_alt) {
					if (mapa_fase1 == NULL) {
						mapa_fase1 = al_load_bitmap("mapa_fase1.jpg");
					}
					estado_atual = ESTADO_FASE1;
					redesenhar = true;
				}
			}
		}

		else if (evento.type == ALLEGRO_EVENT_TIMER) {
			redesenhar = true;

			if (estado_atual != ESTADO_MENU && estado_atual != ESTADO_INTRO && estado_atual != ESTADO_VITORIA && estado_atual != ESTADO_GAMEOVER) {
				contador_tempo++;

				if (contador_tempo >= 60) {
					if (hud.segundos_restantes > 0) {
						hud.segundos_restantes--;

						if (hud.pontuacao >= 10) {
							hud.pontuacao -= 10;
						}
						else {
							hud.pontuacao = 0;
						}
					}

					if (hud.segundos_restantes <= 0 || hud.pontuacao <= 0) {
						if (mapa_fase1 != NULL) {
							al_destroy_bitmap(mapa_fase1);
							mapa_fase1 = NULL;
						}
						if (mapa_fase2 != NULL) {
							al_destroy_bitmap(mapa_fase2);
							mapa_fase2 = NULL;
						}
						estado_atual = ESTADO_GAMEOVER;
						redesenhar = true;
					}
					contador_tempo = 0;
				}
			}

			if (estado_atual == ESTADO_ENIGMA1 && alu.acertou) {
				alu.tempo_acerto--;
				if (alu.tempo_acerto <= 0) {
					alu.acertou = false;
					estado_atual = ESTADO_FASE1;
				}
			}

			if (estado_atual == ESTADO_ENIGMA2 && reg.acertou) {
				reg.tempo_acerto--;
				if (reg.tempo_acerto <= 0) {
					reg.acertou = false;
					estado_atual = ESTADO_FASE1;
				}
			}

			if (estado_atual == ESTADO_ENIGMA3 && alg.acertou) {
				alg.tempo_acerto--;
				if (alg.tempo_acerto <= 0) {
					alg.acertou = false;
					estado_atual = ESTADO_FASE1;
				}
			}

			if (estado_atual == ESTADO_ENIGMA1 && alu.erro) {
				alu.tempo_erro--;
				if (alu.tempo_erro <= 0) {
					alu.erro = false;
				}
			}

			if (estado_atual == ESTADO_ENIGMA2 && reg.erro) {
				reg.tempo_erro--;
				if (reg.tempo_erro <= 0) {
					reg.erro = false;
				}
			}

			if (estado_atual == ESTADO_ENIGMA3 && alg.erro) {
				alg.tempo_erro--;
				if (alg.tempo_erro <= 0) {
					alg.erro = false;
				}
			}

			if (estado_atual == ESTADO_ENIGMA4 && web.acertou) {
				web.tempo_acerto--;
				if (web.tempo_acerto <= 0) {
					web.acertou = false;
					estado_atual = ESTADO_FASE2;
				}
			}

			if (estado_atual == ESTADO_ENIGMA4 && web.erro) {
				web.tempo_erro--;
				if (web.tempo_erro <= 0) {
					web.erro = false;
				}
			}

			if (estado_atual == ESTADO_ENIGMA5 && bd.acertou) {
				bd.tempo_acerto--;
				if (bd.tempo_acerto <= 0) {
					bd.acertou = false;
					estado_atual = ESTADO_FASE2;
				}
			}

			if (estado_atual == ESTADO_ENIGMA5 && bd.erro) {
				bd.tempo_erro--;
				if (bd.tempo_erro <= 0) {
					bd.erro = false;
				}
			}

			if (estado_atual == ESTADO_ENIGMA6 && e.acertou) {
				e.tempo_acerto--;
				if (e.tempo_acerto <= 0) {
					e.acertou = false;
					estado_atual = ESTADO_FASE2;
				}
			}

			if (estado_atual == ESTADO_ENIGMA6 && e.erro) {
				e.tempo_erro--;
				if (e.tempo_erro <= 0) {
					e.erro = false;
				}
			}

			if (estado_atual == ESTADO_ENIGMA7 && ga.acertou) {
				ga.tempo_acerto--;
				if (ga.tempo_acerto <= 0) {
					ga.acertou = false;
					estado_atual = ESTADO_FASE2;
				}
			}

			if (estado_atual == ESTADO_ENIGMA7 && ga.erro) {
				ga.tempo_erro--;
				if (ga.tempo_erro <= 0) {
					ga.erro = false;
				}
			}

			// Fase 1
			if (estado_atual == ESTADO_FASE1) {
				jogador.x += jogador.velocidade_x;
				jogador.y += jogador.velocidade_y;

				bool colidiu = false;
				bool movendo = (jogador.velocidade_x != 0 || jogador.velocidade_y != 0);

				// Colisão bancadas
				if (jogador.x < 1280.0f && jogador.x + jogador.largura > 0.0f && jogador.y < 200.0f && jogador.y + jogador.altura > 0.0f) colidiu = true;
				if (jogador.x < 110.0f && jogador.x + jogador.largura > 0.0f && jogador.y < 720.0f && jogador.y + jogador.altura > 0.0f) colidiu = true;
				if (jogador.x < 1280.0f && jogador.x + jogador.largura > 0.0f && jogador.y < 720.0f && jogador.y + jogador.altura > 560.0f) colidiu = true;

				// Colisão ALU
				float meio_x = 400.0f;
				float meio_y = 317.0f;
				float meio_largura = 385.0f;
				float meio_altura = 146.0f;

				if (jogador.x < meio_x + meio_largura && jogador.x + jogador.largura > meio_x &&
					jogador.y < meio_y + meio_altura && jogador.y + jogador.altura > meio_y) {
					colidiu = true;
				}

				// Colisão Alocadores
				float alocador_x = 890.0f;
				float alocador_y = 200.0f;
				float alocador_largura = 210.0f;
				float alocador_altura = 120.0f;
				
				if (jogador.x < alocador_x + alocador_largura && jogador.x + jogador.largura > alocador_x &&
					jogador.y < alocador_y + alocador_altura && jogador.y + jogador.altura > alocador_y) {
					colidiu = true;
				}

				// Colisão PC
				float pc_x = 1000.0f;
				float pc_y = 460.0f;
				float pc_largura = 300.0f;
				float pc_altura = 115.0f;
				
				if (jogador.x < pc_x + pc_largura && jogador.x + jogador.largura > pc_x &&
					jogador.y < pc_y + pc_altura && jogador.y + jogador.altura > pc_y) {
					colidiu = true;
				}

				// Colisão borda direita
				if (jogador.x + jogador.largura > LARGURA_TELA) {
					jogador.x = LARGURA_TELA - jogador.largura;
				}

				// Colisão porta
				float porta_x = 1180.0f;
				float porta_y = 200.0f;
				float porta_largura = 100.0f;
				float porta_altura = 120.0f;

				if (jogador.x < porta_x + porta_largura && jogador.x + jogador.largura > porta_x &&
					jogador.y < porta_y + porta_altura && jogador.y + jogador.altura > porta_y) {
					colidiu = true;
				}

				if (colidiu) {
					jogador.x -= jogador.velocidade_x;
					jogador.y -= jogador.velocidade_y;
				}

				if (movendo) {
					static int contador_animacao = 0;
					contador_animacao++;
					if (contador_animacao >= 8) {
						jogador.frame_atual = (jogador.frame_atual + 1) % 7;
						contador_animacao = 0;
					}
				} else {
					jogador.frame_atual = 0;
				}
			}

			// FASE 2
			if (estado_atual == ESTADO_FASE2) {
				jogador.x += jogador.velocidade_x;
				jogador.y += jogador.velocidade_y;

				bool colidiu_f2 = false;
				bool movendo_f2 = (jogador.velocidade_x != 0 || jogador.velocidade_y != 0);

				if (jogador.x < 1280.0f && jogador.x + jogador.largura > 0.0f && jogador.y < 148.0f && jogador.y + jogador.altura > 0.0f) colidiu_f2 = true; // CIMA
				if (jogador.x < 55.0f && jogador.x + jogador.largura > 0.0f && jogador.y < 720.0f && jogador.y + jogador.altura > 0.0f) colidiu_f2 = true; // ESQURDA
				if (jogador.x < 1280.0f && jogador.x + jogador.largura > 0.0f && jogador.y < 720.0f && jogador.y + jogador.altura > 675.0f) colidiu_f2 = true; // BAIXO
				if (jogador.x < 1280.0f && jogador.x + jogador.largura > 1225.0f && jogador.y < 720.0f && jogador.y + jogador.altura > 498.0f) colidiu_f2 = true; // DIREITA

				if (jogador.x + jogador.largura > LARGURA_TELA) {
					jogador.x = LARGURA_TELA - jogador.largura;
				}

				// Colisão Web
				float web_x = 245.0f;
				float web_y = 260.0f;
				float web_largura = 90.0f;
				float web_altura = 200.0f;

				if (jogador.x < web_x + web_largura && jogador.x + jogador.largura > web_x &&
					jogador.y < web_y + web_altura && jogador.y + jogador.altura > web_y) {
					colidiu_f2 = true;
				}

				// Colisão Banco de Dados
				float bd_x = 535.0f;
				float bd_y = 300.0f;
				float bd_largura = 350.0f;
				float bd_altura = 110.0f;

				if (jogador.x < bd_x + bd_largura && jogador.x + jogador.largura > bd_x &&
					jogador.y < bd_y + bd_altura && jogador.y + jogador.altura > bd_y) {
					colidiu_f2 = true;
				}

				// Colisão G.A
				float ga_x = 1125.0f;
				float ga_y = 143.0f;
				float ga_largura = 100.0f;
				float ga_altura = 335.0f;

				if (jogador.x < ga_x + ga_largura && jogador.x + jogador.largura > ga_x &&
					jogador.y < ga_y + ga_altura && jogador.y + jogador.altura > ga_y) {
					colidiu_f2 = true;
				}

				// Colisão Pré-Cálculo
				float calc_x = 510.0f;
				float calc_y = 570.0f;
				float calc_largura = 360.0f;
				float calc_altura = 80.0f;

				if (jogador.x < calc_x + calc_largura && jogador.x + jogador.largura > calc_x &&
					jogador.y < calc_y + calc_altura && jogador.y + jogador.altura > calc_y) {
					colidiu_f2 = true;
				}

				if (colidiu_f2) {
					jogador.x -= jogador.velocidade_x;
					jogador.y -= jogador.velocidade_y;
				}

				if (movendo_f2) {
					static int contador_animacao_f2 = 0;
					contador_animacao_f2++;
					if (contador_animacao_f2 >= 8) {
						jogador.frame_atual = (jogador.frame_atual + 1) % 7;
						contador_animacao_f2 = 0;
					}
				}
				else {
					jogador.frame_atual = 0;
				}
			}
		}

		if (redesenhar && al_is_event_queue_empty(fila_eventos)) {
			redesenhar = false;

			al_clear_to_color(al_map_rgb(0, 0, 0));

			switch (estado_atual) {
			
			//MENU PRINCIPAL
			case ESTADO_MENU: {
				al_draw_text(fonte, al_map_rgb(255, 255, 255), LARGURA_TELA / 2, ALTURA_TELA / 2 - 10,
					ALLEGRO_ALIGN_CENTRE, "Escape The Campus");
				al_draw_text(fonte, al_map_rgb(0, 255, 200), LARGURA_TELA / 2, ALTURA_TELA / 2 + 10,
					ALLEGRO_ALIGN_CENTRE, "Pressione Enter para jogar");
				break;
			}
			
			// INTRODUÇÃO
			case ESTADO_INTRO: {
				al_clear_to_color(al_map_rgb(15, 20, 30));

				float box_x1 = 110.0f;
				float box_y1 = 65.0f;
				float box_x2 = LARGURA_TELA - 110.0f;
				float box_y2 = 575.0f;
				float margem_esq = box_x1 + 35.0f;

				al_draw_filled_rectangle(box_x1, box_y1, box_x2, box_y2, al_map_rgb(22, 28, 42));
				al_draw_rectangle(box_x1, box_y1, box_x2, box_y2, al_map_rgb(0, 200, 255), 2.0f);

				al_draw_text(fonte, al_map_rgb(255, 255, 255), margem_esq, 95.0f, 0, "Voce dormiu durante uma aula de Ciencia da Computacao e acordou no susto as 23h50. As");
				al_draw_text(fonte, al_map_rgb(255, 255, 255), margem_esq, 118.0f, 0, "luzes da sala ja estao apagadas, e voce tem apenas 10 minutos antes que o sistema do campus");
				al_draw_text(fonte, al_map_rgb(255, 255, 255), margem_esq, 141.0f, 0, "execute um hard-reset e tranque todas as saidas ate amanha.");
				al_draw_text(fonte, al_map_rgb(220, 230, 240), margem_esq, 185.0f, 0, "Para destravar a porta e escapar a tempo, voce precisa resolver 7 enigmas espalhados pelo");
				al_draw_text(fonte, al_map_rgb(220, 230, 240), margem_esq, 208.0f, 0, "ambiente, inspirados nas disciplinas do curso. Fique de olho no relogio e na sua pontuacao");
				al_draw_text(fonte, al_map_rgb(220, 230, 240), margem_esq, 231.0f, 0, "inicial de 10.000 pontos: se qualquer um dos dois zerar, voce fica preso.");

				al_draw_circle(margem_esq + 8.0f, 282.0f, 3.5f, al_map_rgb(0, 255, 140), 1.5f);
				al_draw_text(fonte, al_map_rgb(0, 255, 140), margem_esq + 24.0f, 276.0f, 0, "Acerto de primeira: +1.000 pontos");

				al_draw_circle(margem_esq + 8.0f, 314.0f, 3.5f, al_map_rgb(255, 90, 90), 1.5f);
				al_draw_text(fonte, al_map_rgb(255, 90, 90), margem_esq + 24.0f, 308.0f, 0, "Tentativa errada: -500 pontos");
				al_draw_text(fonte, al_map_rgb(255, 220, 90), margem_esq, 355.0f, 0, "Controles:");

				al_draw_circle(margem_esq + 8.0f, 392.0f, 3.5f, al_map_rgb(255, 255, 255), 1.5f);
				al_draw_text(fonte, al_map_rgb(255, 255, 255), margem_esq + 24.0f, 386.0f, 0, "Mover: Setas direcionais ou WASD");

				al_draw_circle(margem_esq + 8.0f, 424.0f, 3.5f, al_map_rgb(255, 255, 255), 1.5f);
				al_draw_text(fonte, al_map_rgb(255, 255, 255), margem_esq + 24.0f, 418.0f, 0, "Interagir: Tecla E");
				al_draw_text(fonte, al_map_rgb(180, 230, 255), margem_esq, 475.0f, 0, "O relogio ja esta rodando. Boa sorte!");

				float btn_x = LARGURA_TELA / 2.0f - 120.0f;
				float btn_y = 605.0f;
				float btn_larg = 240.0f;
				float btn_alt = 50.0f;

				al_draw_filled_rectangle(btn_x, btn_y, btn_x + btn_larg, btn_y + btn_alt, al_map_rgb(0, 160, 110));
				al_draw_rectangle(btn_x, btn_y, btn_x + btn_larg, btn_y + btn_alt, al_map_rgb(255, 255, 255), 2.0f);
				al_draw_text(fonte, al_map_rgb(255, 255, 255), LARGURA_TELA / 2.0f, btn_y + 21.0f, ALLEGRO_ALIGN_CENTRE, "COMECAR!");
				break;
			}
				
			// FASE 1
			case ESTADO_FASE1: {
				if (mapa_fase1 != NULL) {
					al_draw_bitmap(mapa_fase1, 0, 0, 0);
				}

				int minutos = hud.segundos_restantes / 60;
				int segundos = hud.segundos_restantes % 60;

				char texto_hud[128];
				sprintf_s(texto_hud, sizeof(texto_hud), "FASE: %d  |  TEMPO: %02d:%02d  |  PONTUACAO: %d  |  ENIGMAS: %d/%d", hud.fase_atual, minutos, segundos, hud.pontuacao, hud.enigmas_resolvidos, hud.total_enigmas);

				al_draw_text(fonte, al_map_rgb(255, 255, 255), LARGURA_TELA / 2, 20, ALLEGRO_ALIGN_CENTRE, texto_hud);

				float brilho = (float)(sin(al_get_time() * 6.0) + 1.0) * 0.5f;
				ALLEGRO_COLOR cor_alerta = al_map_rgb(255, (int)(255 * brilho), 0);

				// Se o Enigma 1 (ALU) não estiver resolvido
				if (!alu.resolvido) {
					al_draw_rectangle(400.0f, 317.0f, 400.0f + 410.0f, 317.0f + 146.0f, cor_alerta, 3.0f);
					al_draw_text(fonte, cor_alerta, 400.0f + (385.0f / 2.0f), 290.0f, ALLEGRO_ALIGN_CENTRE, "[ ALU ]");
				}

				// Se o Enigma 2 (Registradores) não estiver resolvido
				if (!reg.resolvido) {
					al_draw_rectangle(864.0f, 210.0f, 864.0f + 246.0f, 210.0f + 130.0f, cor_alerta, 3.0f);
					al_draw_text(fonte, cor_alerta, 890.0f + (210.0f / 2.0f), 172.0f, ALLEGRO_ALIGN_CENTRE, "[ REGISTRADORES ]");
				}

				// Se o Enigma 3 (Algoritmo) não estiver resolvido
				if (!alg.resolvido) {
					al_draw_rectangle(1000.0f, 480.0f, 1000.0f + 200.0f, 480.0f + 210.0f, cor_alerta, 3.0f);
					al_draw_text(fonte, cor_alerta, 1000.0f + (300.0f / 2.0f), 432.0f, ALLEGRO_ALIGN_CENTRE, "[ ALGORITMO ]");
				}

				// Se os 3 enigmas estiverem resolvidos
				if (alu.resolvido && reg.resolvido && alg.resolvido) {
					float brilho_porta = (float)(sin(al_get_time() * 6.0) + 1.0) * 0.5f;
					ALLEGRO_COLOR cor_porta = al_map_rgb(0, (int)(255 * brilho_porta), 255);
					al_draw_rectangle(1180.0f, 200.0f, 1180.0f + 100.0f, 200.0f + 160.0f, cor_porta, 3.0f);
					al_draw_text(fonte, cor_porta, 1180.0f + (100.0f / 2.0f), 172.0f, ALLEGRO_ALIGN_CENTRE, "[ FASE 2 ]");
				}

				float sx = jogador.frame_atual * jogador.tamanho_frame;
				float sy = jogador.direcao * jogador.tamanho_frame;
				al_draw_scaled_bitmap(jogador.spritesheet, sx, sy, jogador.tamanho_frame, jogador.tamanho_frame, jogador.x, jogador.y, jogador.largura, jogador.altura, 0);

				float margem = 25.0f;

				bool perto_alu = !alu.resolvido && (jogador.x < 400.0f + 385.0f + margem && jogador.x + jogador.largura > 400.0f - margem &&
					jogador.y < 317.0f + 146.0f + margem && jogador.y + jogador.altura > 317.0f - margem);

				bool perto_reg = !reg.resolvido && (jogador.x < 890.0f + 210.0f + margem && jogador.x + jogador.largura > 890.0f - margem &&
					jogador.y < 200.0f + 120.0f + margem && jogador.y + jogador.altura > 200.0f - margem);

				bool perto_alg = !alg.resolvido && (jogador.x < 1000.0f + 300.0f + margem && jogador.x + jogador.largura > 1000.0f - margem &&
					jogador.y < 460.0f + 115.0f + margem && jogador.y + jogador.altura > 460.0f - margem);

				bool perto_porta = (alu.resolvido && reg.resolvido && alg.resolvido) &&
					(jogador.x < 1180.0f + 100.0f + margem && jogador.x + jogador.largura > 1180.0f - margem &&
						jogador.y < 200.0f + 160.0f + margem && jogador.y + jogador.altura > 200.0f - margem);

				if (perto_alu || perto_reg || perto_alg) {
					al_draw_filled_rectangle(LARGURA_TELA / 2 - 220, 560, LARGURA_TELA / 2 + 220, 620, al_map_rgba(0, 0, 0, 200));
					al_draw_rectangle(LARGURA_TELA / 2 - 220, 560, LARGURA_TELA / 2 + 220, 620, al_map_rgb(0, 255, 255), 2.0f);
					al_draw_text(fonte, al_map_rgb(255, 255, 255), LARGURA_TELA / 2, 578, ALLEGRO_ALIGN_CENTRE, "Pressione [ E ] para interagir com o Enigma");
				}
				else if (perto_porta) {
					al_draw_filled_rectangle(LARGURA_TELA / 2 - 220, 560, LARGURA_TELA / 2 + 220, 620, al_map_rgba(0, 0, 0, 200));
					al_draw_rectangle(LARGURA_TELA / 2 - 220, 560, LARGURA_TELA / 2 + 220, 620, al_map_rgb(0, 255, 255), 2.0f);
					al_draw_text(fonte, al_map_rgb(255, 255, 255), LARGURA_TELA / 2, 578, ALLEGRO_ALIGN_CENTRE, "Pressione [ E ] para ir até a próxima fase!");
				}

				break;
			}
				
			// FASE 2
			case ESTADO_FASE2: {
				al_draw_bitmap(mapa_fase2, 0, 0, 0);

				int minutos_f2 = hud.segundos_restantes / 60;
				int segundos_f2 = hud.segundos_restantes % 60;

				char texto_hud_f2[128];
				sprintf_s(texto_hud_f2, sizeof(texto_hud_f2), "FASE: %d  |  TEMPO: %02d:%02d  |  PONTUACAO: %d  |  ENIGMAS: %d/%d", hud.fase_atual, minutos_f2, segundos_f2, hud.pontuacao, hud.enigmas_resolvidos, hud.total_enigmas);

				al_draw_text(fonte, al_map_rgb(255, 255, 255), LARGURA_TELA / 2, 20, ALLEGRO_ALIGN_CENTRE, texto_hud_f2);

				float brilho_f2 = (float)(sin(al_get_time() * 6.0) + 1.0) * 0.5f;
				ALLEGRO_COLOR cor_alerta_f2 = al_map_rgb(255, (int)(255 * brilho_f2), 0);

				// Se o Enigma 4 (Web) não estiver resolvido
				if (!web.resolvido) {
					al_draw_rectangle(230.0f, 260.0f, 230.0f + 125.0f, 260.0f + 200.0f, cor_alerta_f2, 3.0f);
					al_draw_text(fonte, cor_alerta_f2, 245.0f + (90.0f / 2.0f), 225.0f, ALLEGRO_ALIGN_CENTRE, "[ WEB ]");
				}

				// Se o Enigma 5 (Banco de Dados) não estiver resolvido
				if (!bd.resolvido) {
					al_draw_rectangle(510.0f, 300.0f, 510.0f + 400.0f, 300.0f + 110.0f, cor_alerta_f2, 3.0f);
					al_draw_text(fonte, cor_alerta_f2, 535.0f + (350.0f / 2.0f), 265.0f, ALLEGRO_ALIGN_CENTER, "[ BANCO DE DADOS ]");
				}

				// Se o Enigma 6 (Pré-Cálculo) não estiver resolvido
				if (!e.resolvido) {
					al_draw_rectangle(490.0f, 570.0f, 490.0f + 400.0f, 570.0f + 80.0f, cor_alerta_f2, 3.0f);
					al_draw_text(fonte, cor_alerta_f2, 510.0f + (360.0f / 2.0f), 542.0f, ALLEGRO_ALIGN_CENTER, "[ PRE-CALCULO ]");
				}

				// Se o Enigma 7 (Geometria Analítica) não estiver resolvido
				if (!ga.resolvido) {
					al_draw_rectangle(1115.0f, 200.0f, 1115.0f + 100.0f, 200.0f + 300.0f, cor_alerta_f2, 3.0f);
					al_draw_text(fonte, cor_alerta_f2, 1125.0f + (100.0f / 2.0f), 185.0f, ALLEGRO_ALIGN_CENTRE, "[ G.A ]");
				}

				if (web.resolvido && bd.resolvido && e.resolvido && ga.resolvido) {
					float brilho_saida = (float)(sin(al_get_time() * 6.0) + 1.0) * 0.5f;
					ALLEGRO_COLOR cor_saida = al_map_rgb(0, (int)(255 * brilho_saida), 255);
					al_draw_rectangle(600.0f, 70.0f, 600.0f + 100.0f, 70.0f + 120.0f, cor_saida, 3.0f);
					al_draw_text(fonte, cor_saida, 600.0f + (100.0f / 2.0f), 196.0f, ALLEGRO_ALIGN_CENTRE, "[ SAIDA ]");
				}

				float sx_f2 = jogador.frame_atual * jogador.tamanho_frame;
				float sy_f2 = jogador.direcao * jogador.tamanho_frame;
				al_draw_scaled_bitmap(jogador.spritesheet, sx_f2, sy_f2, jogador.tamanho_frame, jogador.tamanho_frame, jogador.x, jogador.y, jogador.largura, jogador.altura, 0);

				float margem = 25.0f;

				bool perto_web = !web.resolvido && (jogador.x < 245.0f + 90.0f + margem && jogador.x + jogador.largura > 245.0f - margem &&
					jogador.y < 260.0f + 200.0f + margem && jogador.y + jogador.altura > 260.0f - margem);

				bool perto_bd = !bd.resolvido && (jogador.x < 535.0f + 350.0f + margem && jogador.x + jogador.largura > 535.0f - margem &&
					jogador.y < 300.0f + 110.0f + margem && jogador.y + jogador.altura > 300.0f - margem);

				bool perto_calc = !e.resolvido && (jogador.x < 510.0f + 360.0f + margem && jogador.x + jogador.largura > 510.0f - margem &&
					jogador.y < 570.0f + 80.0f + margem && jogador.y + jogador.altura > 570.0f - margem);

				bool perto_ga = !ga.resolvido && (jogador.x < 1125.0f + 100.0f + margem && jogador.x + jogador.largura > 1125.0f - margem &&
					jogador.y < 143.0f + 335.0f + margem && jogador.y + jogador.altura > 143.0f - margem);

				bool perto_porta_saida = (web.resolvido && bd.resolvido && e.resolvido && ga.resolvido) &&
					(jogador.x < 600.0f + 100.0f + margem && jogador.x + jogador.largura > 600.0f - margem &&
						jogador.y < 30.0f + 120.0f + margem && jogador.y + jogador.altura > 30.0f - margem);

				if (perto_web || perto_bd || perto_calc || perto_ga) {
					al_draw_filled_rectangle(LARGURA_TELA / 2 - 220, 560, LARGURA_TELA / 2 + 220, 620, al_map_rgba(0, 0, 0, 200));
					al_draw_rectangle(LARGURA_TELA / 2 - 220, 560, LARGURA_TELA / 2 + 220, 620, al_map_rgb(0, 255, 255), 2.0f);
					al_draw_text(fonte, al_map_rgb(255, 255, 255), LARGURA_TELA / 2, 578, ALLEGRO_ALIGN_CENTRE, "Pressione [ E ] para interagir com o Enigma");
				}
				else if (perto_porta_saida) {
					al_draw_filled_rectangle(LARGURA_TELA / 2 - 220, 560, LARGURA_TELA / 2 + 220, 620, al_map_rgba(0, 0, 0, 200));
					al_draw_rectangle(LARGURA_TELA / 2 - 220, 560, LARGURA_TELA / 2 + 220, 620, al_map_rgb(0, 255, 255), 2.0f);
					al_draw_text(fonte, al_map_rgb(255, 255, 255), LARGURA_TELA / 2, 578, ALLEGRO_ALIGN_CENTRE, "Pressione [ E ] para abrir a porta e escapar!");
				}

				break;
			}
				
			// ENIGMA 1
			case ESTADO_ENIGMA1: {
				al_clear_to_color(al_map_rgb(20, 30, 40));
				al_draw_text(fonte, al_map_rgb(0, 255, 255), LARGURA_TELA / 2, 20, ALLEGRO_ALIGN_CENTRE, "DECODIFICADOR ALU - SOMA BINARIA");
				al_draw_text(fonte, al_map_rgb(255, 255, 255), LARGURA_TELA / 2, 48, ALLEGRO_ALIGN_CENTRE, "Objetivo: Representar em binario o valor exato da soma pedida na tela.");
				al_draw_text(fonte, al_map_rgb(210, 220, 230), LARGURA_TELA / 2, 72, ALLEGRO_ALIGN_CENTRE, "Instrucao: No sistema binario, cada chave so tem dois estados: ligada (1) ou desligada (0).");
				al_draw_text(fonte, al_map_rgb(210, 220, 230), LARGURA_TELA / 2, 90, ALLEGRO_ALIGN_CENTRE, "Olhe os valores abaixo de cada bloco (128 ate 1) e ligue os blocos necessarios para que");
				al_draw_text(fonte, al_map_rgb(210, 220, 230), LARGURA_TELA / 2, 108, ALLEGRO_ALIGN_CENTRE, "a soma deles de o resultado pedido. Depois, clique em CONFIRMAR.");
				al_draw_text(fonte, al_map_rgb(255, 220, 90), LARGURA_TELA / 2, 134, ALLEGRO_ALIGN_CENTRE, "Dica: Comece pelo maior valor abaixo da meta e va completando o que falta com os numeros menores.");

				char operacao[64];
				sprintf_s(operacao, sizeof(operacao), "RESOLVA A SOMA: %d + %d = %d", alu.num1, alu.num2, alu.num1 + alu.num2);
				al_draw_text(fonte, al_map_rgb(255, 255, 0), LARGURA_TELA / 2, 166, ALLEGRO_ALIGN_CENTRE, operacao);

				float x = LARGURA_TELA / 2 - 220;
				float y = 205;
				float largura_bit = 45;
				float altura_bit = 60;

				for (int i = 0; i < 8; i++) {
					float bit_x = x + (i * 55);

					ALLEGRO_COLOR cor_caixa = (alu.bits[i] == 1) ? al_map_rgb(0, 200, 100) : al_map_rgb(80, 90, 100);
					al_draw_filled_rectangle(bit_x, y, bit_x + largura_bit, y + altura_bit, cor_caixa);
					al_draw_rectangle(bit_x, y, bit_x + largura_bit, y + altura_bit, al_map_rgb(255, 255, 255), 2.0f);

					char bit[4];
					sprintf_s(bit, sizeof(bit), "%d", alu.bits[i]);
					al_draw_text(fonte, al_map_rgb(255, 255, 255), bit_x + (largura_bit / 2), y + 26, ALLEGRO_ALIGN_CENTRE, bit);

					int valor_pos = 128 >> i;
					char valor_str[8];
					sprintf_s(valor_str, sizeof(valor_str), "%d", valor_pos);
					al_draw_text(fonte, al_map_rgb(255, 165, 0), bit_x + (largura_bit / 2), y + 72, ALLEGRO_ALIGN_CENTRE, valor_str);
				}

				if (alu.erro) {
					al_draw_text(fonte, al_map_rgb(255, 60, 60), LARGURA_TELA / 2, 315, ALLEGRO_ALIGN_CENTRE, "RESPOSTA INCORRETA! Tente novamente (-500 pontos)");
				}
				if (alu.acertou) {
					if (alu.tentativa_atual == 0) {
						al_draw_text(fonte, al_map_rgb(0, 255, 100), LARGURA_TELA / 2, 315, ALLEGRO_ALIGN_CENTRE, "CORRETO! +1000 pontos de primeira!");
					}
					else {
						al_draw_text(fonte, al_map_rgb(0, 255, 100), LARGURA_TELA / 2, 315, ALLEGRO_ALIGN_CENTRE, "CORRETO!");
					}
				}

				float botao_x = LARGURA_TELA / 2 - 100;
				float botao_y = 350;
				float botao_largura = 200;
				float botao_altura = 50;

				al_draw_filled_rectangle(botao_x, botao_y, botao_x + botao_largura, botao_y + botao_altura, al_map_rgb(0, 120, 200));
				al_draw_rectangle(botao_x, botao_y, botao_x + botao_largura, botao_y + botao_altura, al_map_rgb(255, 255, 255), 2.0f);
				al_draw_text(fonte, al_map_rgb(255, 255, 255), LARGURA_TELA / 2, botao_y + 21, ALLEGRO_ALIGN_CENTRE, "CONFIRMAR");
				al_draw_text(fonte, al_map_rgb(180, 180, 180), LARGURA_TELA / 2, 430, ALLEGRO_ALIGN_CENTRE, "[ESC] Voltar para Fase 1");

				break;
			}
				
			// ENIGMA 2
			case ESTADO_ENIGMA2: {
				al_clear_to_color(al_map_rgb(30, 20, 40));
				al_draw_text(fonte, al_map_rgb(255, 150, 0), LARGURA_TELA / 2, 20, ALLEGRO_ALIGN_CENTRE, "ALOCACAO DE REGISTRADORES - HEXADECIMAL");
				al_draw_text(fonte, al_map_rgb(255, 255, 255), LARGURA_TELA / 2, 48, ALLEGRO_ALIGN_CENTRE, "Objetivo: Organizar os 4 registradores em ordem crescente (do menor para o maior).");
				al_draw_text(fonte, al_map_rgb(210, 220, 230), LARGURA_TELA / 2, 72, ALLEGRO_ALIGN_CENTRE, "Instrucao: Hexadecimal usa base 16: alem dos numeros de 0 a 9, as letras de A a F");
				al_draw_text(fonte, al_map_rgb(210, 220, 230), LARGURA_TELA / 2, 90, ALLEGRO_ALIGN_CENTRE, "valem de 10 a 15 (A=10, B=11, C=12, D=13, E=14, F=15). Ignore o 0x e");
				al_draw_text(fonte, al_map_rgb(210, 220, 230), LARGURA_TELA / 2, 108, ALLEGRO_ALIGN_CENTRE, "compare os caracteres da esquerda para a direita. Clique em um bloco para selecionar e");
				al_draw_text(fonte, al_map_rgb(210, 220, 230), LARGURA_TELA / 2, 126, ALLEGRO_ALIGN_CENTRE, "em outro para trocar de lugar, depois clique em CONFIRMAR.");
				al_draw_text(fonte, al_map_rgb(255, 220, 90), LARGURA_TELA / 2, 152, ALLEGRO_ALIGN_CENTRE, "Dica: Compare primeiro o digito da esquerda de cada bloco - ele pesa mais no valor total.");
				al_draw_text(fonte, al_map_rgb(255, 255, 0), LARGURA_TELA / 2, 180, ALLEGRO_ALIGN_CENTRE, "ORGANIZE OS REGISTRADORES ABAIXO:");

				float largura_slot = 100;
				float altura_slot = 60;
				float inicio_x = LARGURA_TELA / 2 - 230;
				float y_slots = 210;

				for (int i = 0; i < 4; i++) {
					float slot_x = inicio_x + (i * 120);

					ALLEGRO_COLOR cor_slot = (reg.selecionado_origem == i) ? al_map_rgb(255, 200, 0) : al_map_rgb(60, 70, 90);
					al_draw_filled_rectangle(slot_x, y_slots, slot_x + largura_slot, y_slots + altura_slot, cor_slot);
					al_draw_rectangle(slot_x, y_slots, slot_x + largura_slot, y_slots + altura_slot, al_map_rgb(255, 255, 255), 2.0f);

					char texto_hex[16];
					sprintf_s(texto_hex, sizeof(texto_hex), "0x%02X", reg.slots[i]);
					al_draw_text(fonte, al_map_rgb(255, 255, 255), slot_x + (largura_slot / 2), y_slots + 26, ALLEGRO_ALIGN_CENTRE, texto_hex);
				}

				if (reg.erro) {
					al_draw_text(fonte, al_map_rgb(255, 60, 60), LARGURA_TELA / 2, 300, ALLEGRO_ALIGN_CENTRE, "RESPOSTA INCORRETA! Tente novamente (-500 pontos)");
				}
				if (reg.acertou) {
					if (reg.tentativa_atual == 0) {
						al_draw_text(fonte, al_map_rgb(0, 255, 100), LARGURA_TELA / 2, 300, ALLEGRO_ALIGN_CENTRE, "CORRETO! +1000 pontos de primeira!");
					}
					else {
						al_draw_text(fonte, al_map_rgb(0, 255, 100), LARGURA_TELA / 2, 300, ALLEGRO_ALIGN_CENTRE, "CORRETO!");
					}
				}

				float b_x = LARGURA_TELA / 2 - 100;
				float b_y = 340;
				float b_largura = 200;
				float b_altura = 50;

				al_draw_filled_rectangle(b_x, b_y, b_x + b_largura, b_y + b_altura, al_map_rgb(0, 150, 100));
				al_draw_rectangle(b_x, b_y, b_x + b_largura, b_y + b_altura, al_map_rgb(255, 255, 255), 2.0f);
				al_draw_text(fonte, al_map_rgb(255, 255, 255), LARGURA_TELA / 2, b_y + 21, ALLEGRO_ALIGN_CENTRE, "CONFIRMAR");
				al_draw_text(fonte, al_map_rgb(180, 180, 180), LARGURA_TELA / 2, 420, ALLEGRO_ALIGN_CENTRE, "[ESC] Voltar para Fase 1");

				break;
			}

			// ENIGMA 3
			case ESTADO_ENIGMA3: {
				al_clear_to_color(al_map_rgb(20, 20, 35));
				al_draw_text(fonte, al_map_rgb(0, 200, 255), LARGURA_TELA / 2, 16, ALLEGRO_ALIGN_CENTRE, "ANALISE DE ALGORITMO - VETORES E LOOPS");
				al_draw_text(fonte, al_map_rgb(255, 255, 255), LARGURA_TELA / 2, 42, ALLEGRO_ALIGN_CENTRE, "Objetivo: Completar o limite do laco for para percorrer todos os elementos do vetor sem errar.");
				al_draw_text(fonte, al_map_rgb(210, 220, 230), LARGURA_TELA / 2, 66, ALLEGRO_ALIGN_CENTRE, "Instrucao: Um vetor em C comeca a contar no indice 0. O laco for repete o bloco");
				al_draw_text(fonte, al_map_rgb(210, 220, 230), LARGURA_TELA / 2, 84, ALLEGRO_ALIGN_CENTRE, "enquanto a condicao for verdadeira (i < ___). Preencha o espaco em branco com o");
				al_draw_text(fonte, al_map_rgb(210, 220, 230), LARGURA_TELA / 2, 102, ALLEGRO_ALIGN_CENTRE, "numero correto de voltas/posicoes e aperte ENTER.");
				al_draw_text(fonte, al_map_rgb(255, 220, 90), LARGURA_TELA / 2, 128, ALLEGRO_ALIGN_CENTRE, "Dica: Conte quantos elementos existem dentro das chaves {} do vetor - esse e o limite");
				al_draw_text(fonte, al_map_rgb(255, 220, 90), LARGURA_TELA / 2, 146, ALLEGRO_ALIGN_CENTRE, "exato que o i nao deve ultrapassar.");
				al_draw_text(fonte, al_map_rgb(100, 255, 100), LARGURA_TELA / 2, 178, ALLEGRO_ALIGN_CENTRE, alg.codigo_linha1);
				al_draw_text(fonte, al_map_rgb(100, 255, 100), LARGURA_TELA / 2, 198, ALLEGRO_ALIGN_CENTRE, alg.codigo_linha2);
				al_draw_text(fonte, al_map_rgb(100, 255, 100), LARGURA_TELA / 2, 218, ALLEGRO_ALIGN_CENTRE, alg.codigo_linha3);

				float caixa_x = LARGURA_TELA / 2 - 100;
				float caixa_y = 248;
				float caixa_largura = 200;
				float caixa_altura = 45;

				al_draw_filled_rectangle(caixa_x, caixa_y, caixa_x + caixa_largura, caixa_y + caixa_altura, al_map_rgb(50, 60, 80));
				al_draw_rectangle(caixa_x, caixa_y, caixa_x + caixa_largura, caixa_y + caixa_altura, al_map_rgb(255, 255, 255), 2.0f);

				char buffer_input[64];
				sprintf_s(buffer_input, sizeof(buffer_input), "%s", alg.input_jogador);
				al_draw_text(fonte, al_map_rgb(255, 255, 255), LARGURA_TELA / 2, caixa_y + 18, ALLEGRO_ALIGN_CENTRE, buffer_input);

				if (alg.erro) {
					al_draw_text(fonte, al_map_rgb(255, 60, 60), LARGURA_TELA / 2, 310, ALLEGRO_ALIGN_CENTRE, "RESPOSTA INCORRETA! Tente novamente (-500 pontos)");
				}
				if (alg.acertou) {
					if (alg.tentativa_atual == 0) {
						al_draw_text(fonte, al_map_rgb(0, 255, 100), LARGURA_TELA / 2, 310, ALLEGRO_ALIGN_CENTRE, "CORRETO! +1000 pontos de primeira!");
					}
					else {
						al_draw_text(fonte, al_map_rgb(0, 255, 100), LARGURA_TELA / 2, 310, ALLEGRO_ALIGN_CENTRE, "CORRETO!");
					}
				}

				al_draw_text(fonte, al_map_rgb(180, 180, 180), LARGURA_TELA / 2, 345, ALLEGRO_ALIGN_CENTRE, "[ENTER] Confirmar resposta   |   [ESC] Voltar para Fase 1");
				break;
			}
			
			// ENIGMA 4
			case ESTADO_ENIGMA4: {
				al_clear_to_color(al_map_rgb(20, 20, 35));
				al_draw_text(fonte, al_map_rgb(0, 255, 255), LARGURA_TELA / 2, 16, ALLEGRO_ALIGN_CENTER, "INSPECAO HTTP - LIGUE OS CODIGOS AOS SEUS SIGNIFICADOS");
				al_draw_text(fonte, al_map_rgb(255, 255, 255), LARGURA_TELA / 2, 42, ALLEGRO_ALIGN_CENTER, "Objetivo: Associar cada codigo de status HTTP a sua descricao correta.");
				al_draw_text(fonte, al_map_rgb(210, 220, 230), LARGURA_TELA / 2, 66, ALLEGRO_ALIGN_CENTER, "Instrucao: Quando um servidor web responde a uma requisicao, ele envia um codigo que indica");
				al_draw_text(fonte, al_map_rgb(210, 220, 230), LARGURA_TELA / 2, 84, ALLEGRO_ALIGN_CENTER, "o resultado: 2xx para sucesso, 4xx para erro do cliente e 5xx para erro no servidor. Clique");
				al_draw_text(fonte, al_map_rgb(210, 220, 230), LARGURA_TELA / 2, 102, ALLEGRO_ALIGN_CENTER, "primeiro no codigo a esquerda, depois na descricao correspondente a direita e finalize em CONFIRMAR.");
				al_draw_text(fonte, al_map_rgb(255, 220, 90), LARGURA_TELA / 2, 128, ALLEGRO_ALIGN_CENTER, "Dica: Olhe o primeiro digito do codigo (2, 4 ou 5) para identificar logo o tipo geral da resposta.");
				al_draw_text(fonte, al_map_rgb(255, 255, 0), LARGURA_TELA / 2, 154, ALLEGRO_ALIGN_CENTER, "Clique no codigo a esquerda e depois na descricao correspondente.");

				for (int i = 0; i < 3; i++) {
					float y_pos = 180.0f + (i * 90.0f);
					ALLEGRO_COLOR cor_caixa = (web.selecionado_codigo == i) ? al_map_rgb(0, 255, 255) : al_map_rgb(50, 50, 80);

					al_draw_filled_rectangle(200.0f, y_pos, 320.0f, y_pos + 60.0f, cor_caixa);
					al_draw_rectangle(200.0f, y_pos, 320.0f, y_pos + 60.0f, al_map_rgb(255, 255, 255), 2.0f);

					char texto_codigo[16];
					sprintf_s(texto_codigo, sizeof(texto_codigo), "%d", web.codigos[i]);
					al_draw_text(fonte, al_map_rgb(255, 255, 255), 260.0f, y_pos + 26.0f, ALLEGRO_ALIGN_CENTER, texto_codigo);
				}

				for (int j = 0; j < 3; j++) {
					float y_pos = 180.0f + (j * 90.0f);
					al_draw_filled_rectangle(700.0f, y_pos, 1080.0f, y_pos + 60.0f, al_map_rgb(50, 50, 80));
					al_draw_rectangle(700.0f, y_pos, 1080.0f, y_pos + 60.0f, al_map_rgb(255, 255, 255), 2.0f);

					al_draw_text(fonte, al_map_rgb(255, 255, 255), 710.0f, y_pos + 26.0f, 0, web.descricoes[j]);
				}

				for (int i = 0; i < 3; i++) {
					if (web.conexoes[i] != -1) {
						float y_origem = 180.0f + (i * 90.0f) + 30.0f;
						float y_destino = 180.0f + (web.conexoes[i] * 90.0f) + 30.0f;
						al_draw_line(320.0f, y_origem, 700.0f, y_destino, al_map_rgb(0, 255, 0), 4.0f);
					}
				}

				al_draw_filled_rectangle(LARGURA_TELA / 2 - 100, 500, LARGURA_TELA / 2 + 100, 550, al_map_rgb(0, 150, 100));
				al_draw_rectangle(LARGURA_TELA / 2 - 100, 500, LARGURA_TELA / 2 + 100, 550, al_map_rgb(255, 255, 255), 2.0f);
				al_draw_text(fonte, al_map_rgb(255, 255, 255), LARGURA_TELA / 2, 521, ALLEGRO_ALIGN_CENTER, "CONFIRMAR");

				if (web.erro) {
					al_draw_text(fonte, al_map_rgb(255, 0, 0), LARGURA_TELA / 2, 580, ALLEGRO_ALIGN_CENTER, "RESPOSTA INCORRETA! Tente novamente (-500 pontos)");
				}
				if (web.acertou) {
					if (web.tentativa_atual == 0) {
						al_draw_text(fonte, al_map_rgb(0, 255, 100), LARGURA_TELA / 2, 580, ALLEGRO_ALIGN_CENTER, "CORRETO! +1000 pontos de primeira!");
					}
					else {
						al_draw_text(fonte, al_map_rgb(0, 255, 100), LARGURA_TELA / 2, 580, ALLEGRO_ALIGN_CENTER, "CORRETO!");
					}
				}

				al_draw_text(fonte, al_map_rgb(180, 180, 180), LARGURA_TELA / 2, 620, ALLEGRO_ALIGN_CENTER, "[ESC] Voltar para Fase 2");
				break;
			}
			
			// ENIGMA 5
			case ESTADO_ENIGMA5: {
				al_clear_to_color(al_map_rgb(25, 20, 35));
				al_draw_text(fonte, al_map_rgb(0, 255, 255), LARGURA_TELA / 2, 18, ALLEGRO_ALIGN_CENTER, "CONSULTA SQL VISUAL - BANCO DE DADOS");
				al_draw_text(fonte, al_map_rgb(255, 255, 255), LARGURA_TELA / 2, 44, ALLEGRO_ALIGN_CENTER, "Objetivo: Montar uma consulta de selecao (SELECT) filtrada para buscar todos os registros");
				al_draw_text(fonte, al_map_rgb(255, 255, 0), LARGURA_TELA / 2, 62, ALLEGRO_ALIGN_CENTER, "da tabela 'users' cujo 'status' tenha o valor exato 'ACTIVE'.");
				al_draw_text(fonte, al_map_rgb(210, 220, 230), LARGURA_TELA / 2, 88, ALLEGRO_ALIGN_CENTER, "Instrucao: Clique em um bloco para selecionar e em outro para trocar de lugar ate montar a sequencia correta.");
				al_draw_text(fonte, al_map_rgb(200, 210, 220), LARGURA_TELA / 2, 108, ALLEGRO_ALIGN_CENTER, "- SELECT: define quais colunas/dados voce quer buscar");
				al_draw_text(fonte, al_map_rgb(200, 210, 220), LARGURA_TELA / 2, 126, ALLEGRO_ALIGN_CENTER, "- FROM: indica de qual tabela esses dados vem");
				al_draw_text(fonte, al_map_rgb(200, 210, 220), LARGURA_TELA / 2, 144, ALLEGRO_ALIGN_CENTER, "- WHERE: aplica a condicao/filtro para pegar apenas os registros desejados");
				al_draw_text(fonte, al_map_rgb(210, 220, 230), LARGURA_TELA / 2, 164, ALLEGRO_ALIGN_CENTER, "Ao terminar, clique em CONFIRMAR.");
				al_draw_text(fonte, al_map_rgb(255, 220, 90), LARGURA_TELA / 2, 190, ALLEGRO_ALIGN_CENTER, "Dica: Monte primeiro a parte que define o que pegar e de onde vem; em seguida, encaixe a condicao de filtro.");

				float largura_bloco = 130.0f;
				float altura_bloco = 55.0f;
				float inicio_x = LARGURA_TELA / 2 - 280.0f;
				float y_linha1 = 250.0f;
				float y_linha2 = 330.0f;

				for (int i = 0; i < 8; i++) {
					float bloco_x, bloco_y;
					if (i < 4) {
						bloco_x = inicio_x + (i * 145.0f);
						bloco_y = y_linha1;
					}
					else {
						bloco_x = inicio_x + ((i - 4) * 145.0f);
						bloco_y = y_linha2;
					}

					ALLEGRO_COLOR cor_bloco = (bd.selecionado_origem == i) ? al_map_rgb(255, 200, 0) : al_map_rgb(50, 70, 90);
					al_draw_filled_rectangle(bloco_x, bloco_y, bloco_x + largura_bloco, bloco_y + altura_bloco, cor_bloco);
					al_draw_rectangle(bloco_x, bloco_y, bloco_x + largura_bloco, bloco_y + altura_bloco, al_map_rgb(255, 255, 255), 2.0f);

					int token_idx = bd.slots[i];
					al_draw_text(fonte, al_map_rgb(255, 255, 255), bloco_x + (largura_bloco / 2.0f), bloco_y + 24.0f, ALLEGRO_ALIGN_CENTER, bd.tokens[token_idx]);
				}

				float botao_x = LARGURA_TELA / 2 - 100.0f;
				float botao_y = 445.0f;
				float botao_largura = 200.0f;
				float botao_altura = 50.0f;

				al_draw_filled_rectangle(botao_x, botao_y, botao_x + botao_largura, botao_y + botao_altura, al_map_rgb(0, 150, 100));
				al_draw_rectangle(botao_x, botao_y, botao_x + botao_largura, botao_y + botao_altura, al_map_rgb(255, 255, 255), 2.0f);
				al_draw_text(fonte, al_map_rgb(255, 255, 255), LARGURA_TELA / 2.0f, botao_y + 21.0f, ALLEGRO_ALIGN_CENTER, "CONFIRMAR");

				if (bd.erro) {
					al_draw_text(fonte, al_map_rgb(255, 60, 60), LARGURA_TELA / 2.0f, 520.0f, ALLEGRO_ALIGN_CENTER, "RESPOSTA INCORRETA! Tente novamente (-500 pontos)");
				}
				if (bd.acertou) {
					if (bd.tentativa_atual == 0) {
						al_draw_text(fonte, al_map_rgb(0, 255, 100), LARGURA_TELA / 2.0f, 520.0f, ALLEGRO_ALIGN_CENTER, "CORRETO! +1000 pontos de primeira!");
					}
					else {
						al_draw_text(fonte, al_map_rgb(0, 255, 100), LARGURA_TELA / 2.0f, 520.0f, ALLEGRO_ALIGN_CENTER, "CORRETO!");
					}
				}

				al_draw_text(fonte, al_map_rgb(180, 180, 180), LARGURA_TELA / 2.0f, 560.0f, ALLEGRO_ALIGN_CENTER, "[ESC] Voltar para Fase 2");
				break;
			}

			// ENIGMA 6
			case ESTADO_ENIGMA6: {
				al_clear_to_color(al_map_rgb(20, 25, 38));
				al_draw_text(fonte, al_map_rgb(0, 255, 255), LARGURA_TELA / 2.0f, 16.0f, ALLEGRO_ALIGN_CENTER, "OTIMIZACAO DE SINAL - PRE-CALCULO E CALCULO 1");
				al_draw_text(fonte, al_map_rgb(255, 255, 255), LARGURA_TELA / 2.0f, 42.0f, ALLEGRO_ALIGN_CENTER, "Objetivo: Posicionar o ponteiro no ponto minimo (vertice) da funcao quadratica.");
				al_draw_text(fonte, al_map_rgb(210, 220, 230), LARGURA_TELA / 2.0f, 64.0f, ALLEGRO_ALIGN_CENTER, "Instrucao: Em uma parabola com abertura para cima (a > 0), o valor de f(x) cai ate atingir um");
				al_draw_text(fonte, al_map_rgb(210, 220, 230), LARGURA_TELA / 2.0f, 82.0f, ALLEGRO_ALIGN_CENTER, "fundo e depois volta a subir. Esse ponto mais baixo e o vertice, encontrado por x = -b / (2a) ou");
				al_draw_text(fonte, al_map_rgb(210, 220, 230), LARGURA_TELA / 2.0f, 100.0f, ALLEGRO_ALIGN_CENTER, "onde a inclinacao zera. Mova o ponteiro com Setas / A-D e aperte ENTER para confirmar.");
				al_draw_text(fonte, al_map_rgb(255, 220, 90), LARGURA_TELA / 2.0f, 124.0f, ALLEGRO_ALIGN_CENTER, "Dica: Acompanhe o valor de f(x) enquanto move o ponteiro: o minimo esta no menor valor antes de voltar a crescer.");

				char texto_funcao[128];
				sprintf_s(texto_funcao, sizeof(texto_funcao), "FUNCAO: f(x) = %dx^2 %c %dx %c %d",
					e.a,
					(e.b >= 0) ? '+' : '-',
					abs(e.b),
					(e.c >= 0) ? '+' : '-',
					abs(e.c));
				al_draw_text(fonte, al_map_rgb(100, 255, 150), LARGURA_TELA / 2.0f, 154.0f, ALLEGRO_ALIGN_CENTER, texto_funcao);

				int fx_atual = avaliar_enigma_calculo(&e, e.x_ponteiro);
				char texto_estado[128];
				sprintf_s(texto_estado, sizeof(texto_estado), "PONTEIRO: x = %d   |   SINAL: f(%d) = %d", e.x_ponteiro, e.x_ponteiro, fx_atual);
				al_draw_text(fonte, al_map_rgb(255, 255, 255), LARGURA_TELA / 2.0f, 180.0f, ALLEGRO_ALIGN_CENTER, texto_estado);

				float painel_x1 = 220.0f;
				float painel_y1 = 215.0f;
				float painel_x2 = LARGURA_TELA - 220.0f;
				float painel_y2 = 395.0f;

				al_draw_filled_rectangle(painel_x1, painel_y1, painel_x2, painel_y2, al_map_rgb(12, 16, 26));
				al_draw_rectangle(painel_x1, painel_y1, painel_x2, painel_y2, al_map_rgb(120, 140, 170), 2.0f);

				float linha_y = (painel_y1 + painel_y2) / 2.0f + 15.0f;
				al_draw_line(painel_x1 + 40.0f, linha_y, painel_x2 - 40.0f, linha_y, al_map_rgb(90, 105, 130), 2.0f);

				int qtd_passos = e.x_max - e.x_min;
				float largura_util = (painel_x2 - painel_x1) - 80.0f;
				float espaco_x = (qtd_passos > 0) ? (largura_util / qtd_passos) : 0.0f;

				for (int x_val = e.x_min; x_val <= e.x_max; x_val++) {
					float pos_x = (painel_x1 + 40.0f) + ((x_val - e.x_min) * espaco_x);
					bool eh_ponteiro = (x_val == e.x_ponteiro);

					ALLEGRO_COLOR cor_marcador = eh_ponteiro ? al_map_rgb(255, 200, 0) : al_map_rgb(150, 170, 200);
					float raio = eh_ponteiro ? 10.0f : 5.0f;

					al_draw_line(pos_x, linha_y - 8.0f, pos_x, linha_y + 8.0f, cor_marcador, eh_ponteiro ? 3.0f : 1.5f);
					al_draw_filled_circle(pos_x, linha_y, raio, cor_marcador);

					if (eh_ponteiro) {
						al_draw_line(pos_x, painel_y1 + 20.0f, pos_x, linha_y - 12.0f, al_map_rgb(255, 200, 0), 2.0f);
					}

					char label_x[8];
					sprintf_s(label_x, sizeof(label_x), "%d", x_val);
					al_draw_text(fonte, cor_marcador, pos_x, linha_y + 18.0f, ALLEGRO_ALIGN_CENTER, label_x);
				}

				if (e.erro) {
					al_draw_text(fonte, al_map_rgb(255, 60, 60), LARGURA_TELA / 2.0f, 430.0f, ALLEGRO_ALIGN_CENTER, "RESPOSTA INCORRETA! Tente novamente (-500 pontos)");
				}
				if (e.acertou) {
					if (e.tentativa_atual == 0) {
						al_draw_text(fonte, al_map_rgb(0, 255, 100), LARGURA_TELA / 2.0f, 430.0f, ALLEGRO_ALIGN_CENTER, "CORRETO! +1000 pontos de primeira!");
					}
					else {
						al_draw_text(fonte, al_map_rgb(0, 255, 100), LARGURA_TELA / 2.0f, 430.0f, ALLEGRO_ALIGN_CENTER, "CORRETO!");
					}
				}

				al_draw_text(fonte, al_map_rgb(180, 180, 180), LARGURA_TELA / 2.0f, 475.0f, ALLEGRO_ALIGN_CENTER, "[SETAS / A-D] Mover ponteiro   |   [ENTER] Confirmar   |   [ESC] Voltar para Fase 2");
				break;
			}

			// ENIGMA 7
			case ESTADO_ENIGMA7: {
				al_clear_to_color(al_map_rgb(20, 22, 36));
				al_draw_text(fonte, al_map_rgb(0, 255, 255), LARGURA_TELA / 2.0f, 16.0f, ALLEGRO_ALIGN_CENTRE, "LASER DA PORTA - GEOMETRIA ANALITICA");
				al_draw_text(fonte, al_map_rgb(255, 255, 255), LARGURA_TELA / 2.0f, 42.0f, ALLEGRO_ALIGN_CENTER, "Objetivo: Ajustar o coeficiente angular (m) para alinhar o laser entre os dois pontos dados.");
				al_draw_text(fonte, al_map_rgb(210, 220, 230), LARGURA_TELA / 2.0f, 64.0f, ALLEGRO_ALIGN_CENTER, "Instrucao: O coeficiente angular (m) mede a inclinacao da reta entre dois pontos A(x1, y1) e");
				al_draw_text(fonte, al_map_rgb(210, 220, 230), LARGURA_TELA / 2.0f, 82.0f, ALLEGRO_ALIGN_CENTER, "B(x2, y2) pela formula m = (y2 - y1) / (x2 - x1). Ajuste o valor de m com Setas / A-D");
				al_draw_text(fonte, al_map_rgb(210, 220, 230), LARGURA_TELA / 2.0f, 100.0f, ALLEGRO_ALIGN_CENTER, "e aperte ENTER para disparar.");
				al_draw_text(fonte, al_map_rgb(255, 220, 90), LARGURA_TELA / 2.0f, 124.0f, ALLEGRO_ALIGN_CENTER, "Dica: Subtraia sempre na mesma ordem - segundo ponto menos o primeiro - tanto no y quanto no x.");

				char texto_pontos[128];
				sprintf_s(texto_pontos, sizeof(texto_pontos), "PONTOS: A(%d, %d)   e   B(%d, %d)",
					ga.x1, ga.y1, ga.x2, ga.y2);
				al_draw_text(fonte, al_map_rgb(100, 255, 150), LARGURA_TELA / 2.0f, 154.0f, ALLEGRO_ALIGN_CENTER, texto_pontos);

				char texto_dial[128];
				sprintf_s(texto_dial, sizeof(texto_dial), "DIAL DO LASER: m = %d", ga.m_dial);
				al_draw_text(fonte, al_map_rgb(255, 255, 255), LARGURA_TELA / 2.0f, 178.0f, ALLEGRO_ALIGN_CENTER, texto_dial);

				float px1 = 220.0f;
				float py1 = 210.0f;
				float px2 = LARGURA_TELA - 220.0f;
				float py2 = 395.0f;

				al_draw_filled_rectangle(px1, py1, px2, py2, al_map_rgb(12, 14, 24));
				al_draw_rectangle(px1, py1, px2, py2, al_map_rgb(120, 140, 170), 2.0f);

				float emissor_x = px1 + 70.0f;
				float emissor_y = (py1 + py2) / 2.0f;
				float alvo_x = px2 - 70.0f;
				float alvo_y_correto = emissor_y - (ga.m_correto * 18.0f);
				float alvo_y_atual = emissor_y - (ga.m_dial * 18.0f);

				if (alvo_y_correto < py1 + 25.0f) alvo_y_correto = py1 + 25.0f;
				if (alvo_y_correto > py2 - 25.0f) alvo_y_correto = py2 - 25.0f;
				if (alvo_y_atual < py1 + 15.0f) alvo_y_atual = py1 + 15.0f;
				if (alvo_y_atual > py2 - 15.0f) alvo_y_atual = py2 - 15.0f;

				al_draw_filled_rectangle(alvo_x - 8.0f, alvo_y_correto - 16.0f, alvo_x + 8.0f, alvo_y_correto + 16.0f, al_map_rgb(0, 220, 255));
				ALLEGRO_COLOR cor_laser = (ga.m_dial == ga.m_correto) ? al_map_rgb(0, 255, 100) : al_map_rgb(255, 80, 80);
				al_draw_line(emissor_x, emissor_y, alvo_x, alvo_y_atual, cor_laser, 3.0f);
				al_draw_filled_circle(emissor_x, emissor_y, 10.0f, al_map_rgb(255, 200, 0));

				if (ga.erro) {
					al_draw_text(fonte, al_map_rgb(255, 60, 60), LARGURA_TELA / 2.0f, 430.0f, ALLEGRO_ALIGN_CENTER, "FEIXE DESALINHADO! Tente novamente (-500 pontos)");
				}
				if (ga.acertou) {
					if (ga.tentativa_atual == 0) {
						al_draw_text(fonte, al_map_rgb(0, 255, 100), LARGURA_TELA / 2.0f, 430.0f, ALLEGRO_ALIGN_CENTER, "CORRETO! +1000 pontos de primeira!");
					}
					else {
						al_draw_text(fonte, al_map_rgb(0, 255, 100), LARGURA_TELA / 2.0f, 430.0f, ALLEGRO_ALIGN_CENTER, "CORRETO!");
					}
				}

				al_draw_text(fonte, al_map_rgb(180, 180, 180), LARGURA_TELA / 2.0f, 475.0f, ALLEGRO_ALIGN_CENTER, "[SETAS / A-D] Ajustar dial m   |   [ENTER] Disparar laser   |   [ESC] Voltar para Fase 2");
				break;
			}

			// TELA DE VITÓRIA
			case ESTADO_VITORIA: {
				al_clear_to_color(al_map_rgb(15, 32, 28));

				int minutos_rest = hud.segundos_restantes / 60;
				int segs_rest = hud.segundos_restantes % 60;

				char resumo_pontos[128];
				sprintf_s(resumo_pontos, sizeof(resumo_pontos), "PONTUACAO FINAL: %d", hud.pontuacao);

				char resumo_tempo[128];
				sprintf_s(resumo_tempo, sizeof(resumo_tempo), "TEMPO RESTANTE: %02d:%02d", minutos_rest, segs_rest);

				al_draw_rectangle(240.0f, 160.0f, LARGURA_TELA - 240.0f, ALTURA_TELA - 160.0f, al_map_rgb(0, 255, 140), 3.0f);
				al_draw_text(fonte, al_map_rgb(0, 255, 140), LARGURA_TELA / 2.0f, 220.0f, ALLEGRO_ALIGN_CENTRE, "VOCE ESCAPOU DO CAMPUS!");
				al_draw_text(fonte, al_map_rgb(255, 255, 255), LARGURA_TELA / 2.0f, 280.0f, ALLEGRO_ALIGN_CENTRE, "Todos os desafios da Fase 1 e Fase 2 foram concluidos.");
				al_draw_text(fonte, al_map_rgb(255, 255, 0), LARGURA_TELA / 2.0f, 340.0f, ALLEGRO_ALIGN_CENTRE, resumo_pontos);
				al_draw_text(fonte, al_map_rgb(180, 230, 255), LARGURA_TELA / 2.0f, 375.0f, ALLEGRO_ALIGN_CENTRE, resumo_tempo);
				al_draw_text(fonte, al_map_rgb(200, 200, 200), LARGURA_TELA / 2.0f, 455.0f, ALLEGRO_ALIGN_CENTRE, "Pressione [ ENTER ] para voltar ao Menu");
				break;
			}

			// TELA DE GAME OVER
			case ESTADO_GAMEOVER: {
				al_clear_to_color(al_map_rgb(35, 15, 20));

				const char* motivo_go = (hud.segundos_restantes <= 0)
					? "GAME OVER - O TEMPO ESGOTOU"
					: "GAME OVER - PONTUACAO ZERADA";

				char resumo_go[128];
				sprintf_s(resumo_go, sizeof(resumo_go), "PONTUACAO FINAL: %d  |  FASE ALCANCADA: %d",hud.pontuacao, hud.fase_atual);

				al_draw_rectangle(240.0f, 160.0f, LARGURA_TELA - 240.0f, ALTURA_TELA - 160.0f, al_map_rgb(255, 70, 70), 3.0f);
				al_draw_text(fonte, al_map_rgb(255, 70, 70), LARGURA_TELA / 2.0f, 220.0f, ALLEGRO_ALIGN_CENTRE,
					motivo_go);
				al_draw_text(fonte, al_map_rgb(255, 255, 255), LARGURA_TELA / 2.0f, 280.0f, ALLEGRO_ALIGN_CENTRE, "O sistema de seguranca bloqueou a saida antes da conclusao.");
				al_draw_text(fonte, al_map_rgb(255, 220, 100), LARGURA_TELA / 2.0f, 345.0f, ALLEGRO_ALIGN_CENTRE, resumo_go);
				al_draw_text(fonte, al_map_rgb(200, 200, 200), LARGURA_TELA / 2.0f, 455.0f, ALLEGRO_ALIGN_CENTRE, "Pressione [ ENTER ] para voltar ao Menu");
				break;
			}

			default:
				break;
			}

			al_flip_display();
		}
	}

	if (mapa_fase1 != NULL) al_destroy_bitmap(mapa_fase1);
	if (mapa_fase2 != NULL) al_destroy_bitmap(mapa_fase2);
	al_destroy_bitmap(jogador.spritesheet);
	al_destroy_font(fonte);
	al_destroy_event_queue(fila_eventos);
	al_destroy_timer(timer);
	al_destroy_display(display);

	return 0;
}