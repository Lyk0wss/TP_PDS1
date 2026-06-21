#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>  

#define ALIENS 15 //NÚMERO DE ALIENS NO JOGO
#define VEL_MAX_ALIEN_Y 5 //VELOCIDADE MÁXIMA DO ALIEN

const int ENTITIES = ALIENS + 1; //QUANTIDADE TOTAL DE OBJETOS NO JOGO (ALIENS + FOGUETE)

const int SCREEN_W = 1040; //LARGURA DA JANELA
const int SCREEN_H = 680;// ALTURA DA JANELA
const int BACKGROUNDS = 4;// QUANTIDADE DE BACKGROUNDS DISPONÍVEIS

const int NAVE_W = 50;
const int NAVE_H = 50;
const int NAVE_RADIUS = 23; //RAIO DE ALCANCE DA NAVE

const int ALIEN_RADIUS = 60; //RAIO MÁXIMO DE ALCANCE DE UM ALIEN

const float RADIUS = 65; // RAIO DO CAMPO DE FORÇA

const float BUTTON_W = 200; //LARGURA BOTÃO
const float BUTTON_H = 50; //ALTURA BOTÃO

const float BUTTON_BACK_W = 200; //LARGURA BOTÃO
const float BUTTON_BACK_H = 100; //ALTURA BOTÃO

const float FPS = 60; // FPS DO JOGO

typedef struct Nave{
    float x, y; //CENTRO DA NAVE
    int radius;
    float vel; //QUANTOS ṔIXELS A NAVE VAI DESLOCAR A CADA COMANDO
    int esq, dir; //DIREÇÃO DO MOVIMENTO
    int up, down; 
    ALLEGRO_COLOR cor;
} NAVE; 

typedef struct Alien{
    float x, y; //CENTRO DO ALIEN
    float vel_x, vel_y;
    int size_h, size_w, radius;
    int show; //PARA DETERMINAR SE O ALIEN FICARÁ VISÍVEL OU NÃO
    int collision_times; //PARA DETERMINAR SE JÁ HOUVE COLISÃO ENTRE O ALIEN E O CAMPO DE FORÇA
    ALLEGRO_COLOR cor;
} ALIEN;

typedef struct Force_Field{
    float x, y; //CENTRO DO CAMPO DE FORÇA
    float r;
    int is_active; //PARA DETERMINAR SE O CAMPO DE FORÇA ESTÁ ATIVADO
    int32_t activate_time; //PARA DETERMINAR QUANTO TEMPO DEPOIS DE ATIVADO ELE DEVE DESATIVAR
    ALLEGRO_COLOR cor;
} FORCE_FIELD;

typedef struct Show_Record{
    int show, show_times;
    int32_t time_init;
}  SHOW_RECORD;

typedef struct Button{
    int x, y;
    ALLEGRO_COLOR cor;
} BUTTON;

//FUNÇÃO PARA FAZER O CENÁRIO DO JOGO
void draw_scenario(ALLEGRO_BITMAP *background){
    int original_w = al_get_bitmap_width(background); 
    int original_h = al_get_bitmap_height(background);
    al_clear_to_color(al_map_rgb(0,0,0));
    al_draw_scaled_bitmap(background, 0, 0, original_w, original_h, 0, 0, SCREEN_W, SCREEN_H, 0); //REDIMENSIONAR IMAGEM
}

//FUNÇÃO PARA MOSTRAR CENÁRIOS NA SELEÇÃO
void draw_scenarios_buttons(BUTTON background_selector, int n){
    ALLEGRO_BITMAP *background;
    switch(n){
        case 0 : background = al_load_bitmap("planet_background/1 background/orig.png"); break;
        case 1 : background = al_load_bitmap("planet_background/2 background/orig.png"); break;
        case 2 : background = al_load_bitmap("planet_background/3 background/orig.png"); break;
        case 3 : background = al_load_bitmap("planet_background/4 background/orig.png"); break;
        default: break;
    }
    int original_w = al_get_bitmap_width(background);
    int original_h = al_get_bitmap_height(background);
    al_draw_scaled_bitmap(background, 0, 0, original_w, original_h, background_selector.x, background_selector.y, BUTTON_BACK_W, BUTTON_BACK_H, 0);
}

//FUNÇÃO PARA CONTORNAR MAPA SELECIONADO
void draw_boundary(BUTTON background_selector){
    al_draw_rectangle(background_selector.x, background_selector.y, background_selector.x + BUTTON_BACK_W,
                         background_selector.y + BUTTON_BACK_H, al_map_rgb(255, 255, 255), 2);
}

void clear_boundaries(BUTTON *background_selector, int n){
    for(int i = 0; i < BACKGROUNDS; i++){
        if(i != n){
            al_draw_rectangle(background_selector[i].x, background_selector[i].y, background_selector[i].x + BUTTON_BACK_W,
                         background_selector[i].y + BUTTON_BACK_H, al_map_rgb(0, 0, 0), 2);
        }
    }
}

//FUNÇÃO PARA INICIAR A NAVE
void initNave(NAVE *nave){
    nave->x = SCREEN_W/2; //ONDE SERÁ SUA POSIÇÃO HORIZONTAL INICIAL
    nave->y = SCREEN_H - (60 + NAVE_H/2); //ONDE SERÁ SUA POSIÇAO VERTICAL INICIAL
    nave->radius = NAVE_RADIUS; //O RAIO DA NAVE
    nave->vel = 20; //VELOCIDADE DA NAVE
    nave->esq = 0; // PARA FAZER COM QUE ELA INICIE PARADA
    nave->dir = 0;
    nave->up = 0;
    nave->down = 0;
    nave->cor = al_map_rgb(0, 0, 255);
}

//FUNÇÃO PARA INICIAR OS ALIENS
void initAlien(ALIEN *alien, int times){
    alien->x = (rand() % SCREEN_W); //ESCOLHE UMA POSIÇÃO HORIZONTAL ALEATÓRIA PARA UM ALIEN
    alien->y = 0; //POSIÇÃO VERTICAL INICIAL
    alien->radius = 10 + (rand() % ALIEN_RADIUS); //ESCOLHE UM TAMANHO ALEATÓRIO PARA O ALIEN
    alien->vel_y  =  3 +  (rand() % VEL_MAX_ALIEN_Y); //ESCOLHE UMA VELOCIDADE ALEATÓRIA PARA O ALIEN
    alien->show = 1; //FAZ COM QUE O ALIEN INICALMENTE SEJA VISÍVEL
    alien->collision_times = 0; //FAZ COM QUE A QUANTIDADE INICIAL DE COLISÕES DO ALIEN SEJA NULA
    alien->cor = al_map_rgb(rand()%256, rand()%256, rand()%256);
}

//FUNÇÃO PARA DESENHAR A NAVE
void draw_nave(NAVE *nave, ALLEGRO_BITMAP *player_sprite){

    float y_base = nave->y + NAVE_H;
    int original_w = al_get_bitmap_width(player_sprite);
    int original_h = al_get_bitmap_height(player_sprite);


    al_draw_scaled_bitmap(player_sprite, 0, 0,original_w, original_h,
                          nave->x - NAVE_W/2, nave->y - NAVE_H/2 ,NAVE_W,
                          NAVE_H, ALLEGRO_FLIP_HORIZONTAL);

}

//FUNÇÃO PARA DESENHAR O ALIEN
void draw_alien(ALIEN alien, ALLEGRO_BITMAP *alien_sprite){

    int original_w = al_get_bitmap_width(alien_sprite);
    int original_h = al_get_bitmap_height(alien_sprite);

    al_draw_scaled_bitmap(alien_sprite, 0, 0, original_w, original_w,
                          alien.x - alien.radius, alien.y - 2*alien.radius/3,
                          2*alien.radius, 2*alien.radius,
                          ALLEGRO_FLIP_HORIZONTAL);
}

//FUNÇÃO PARA MOVIMENTAR A NAVE
void update_nave(NAVE *nave){
    if(nave->esq){
        nave->x -= nave->vel; //SE O PARAMENTRO PARA A NAVE IR PARA A ESQUERDA FOR TRUE, ENTÃO ELA IRÁ PARA A ESQUERDA
    } else if(nave->dir){
        nave->x += nave->vel; //ANÁLOGO AO ANTEIOR
    }

    if(nave->up){
        nave->y -= nave->vel; //ANÁLOGO
    } else if(nave->down){
        nave->y += nave->vel; //ANÁLOGO
    }

    //SE A NAVE ULTRAPASSAR OS LIMITES HOTIZONTAIS DA TELA, ELA APARECE DO OUTRO LADO
    if(nave->x > SCREEN_W + NAVE_W/2){
        nave->x = 0;
    } else if(nave->x < 0){
        nave->x = SCREEN_W + NAVE_W/2;
    }
}

//MOVIMENTO DO ALIEN
void update_alien(ALIEN *alien){
    alien->y += alien->vel_y;
}

/*VERIFICA SE HOUVE COLISÃO ENTRE O CAMPO DE FORÇA E O ALIEN POR MEIO DE UM CÁLCULO DAS DISTÂNCIAS ENTRE OS CENTROS DO CAMPO
  E DO ALIEN, DE MODO QUE SE ESSA DISTÂNCIA FOR MENOR DO QUE A SOMA DOS RAIOS DE AMBOS ELA RETORNA 1 E, CASO CONTRÁRIO RETORNA 0*/
int collision_alien_field(ALIEN alien, FORCE_FIELD field){
    float x_a_f = pow(alien.x - field.x, 2);
    float y_a_f = pow(alien.y - field.y, 2);
    float distance_field_alien = sqrt(x_a_f + y_a_f);
    if(distance_field_alien <= field.r + alien.radius){
        return 1;
    } else return 0;
}
/*VERIFICA SE HOUVE A COLISÇÃO ENTRE A NAVE E O ALIEN, DE MODO ANÁLOGO À FUNÇÃO ANTERIOR*/
int collision_alien_nave(ALIEN alien, NAVE nave){
    float x_a_n = pow(alien.x - nave.x, 2);
    float y_a_n = pow(alien.y - nave.y, 2);
    float distance_nave_alien = sqrt(x_a_n + y_a_n);
    if(distance_nave_alien <= nave.radius + alien.radius && alien.show){
        return 1;
    } else return 0;
}

//FUNÇÃO PARA INICIAR OS CAMPOS DE FORÇA DOS ALIENS
void init_force_field_alien(FORCE_FIELD *force, ALIEN *alien){
    for(int i = 0; i < ALIENS; i++){
        force[i].r = alien[i].radius; //RAIO DO CAMPO DEVE SER IGUAL AO DO ALIEN
        force[i].is_active = 0; //INICIALMENTE DESATIVADO
        force[i].cor = al_map_rgb(rand() % 256, rand() % 256, rand() % 256); //DEVE TER UMA COR ALEATÓRIA
    }
}

//FUNÇÃO PARA INICIAR O CAMPO DE FORÇA GERADO PELA NAVE
void init_force_field_nave(FORCE_FIELD *force){
    force->r = RADIUS; //RAIO DO CAMPO DE FORÇA
    force->is_active = 0; //INICIALMENTE DESATIVADO
    force->cor = al_map_rgb(0, 255, 0); //POSSUI COR VERDE
}

//FUNÇÃO PARA FAZER COM QUE O CENTRO DO ALIEN SEJA O MESMO DO CAMPO DE FORÇA
void update_force_field_alien(FORCE_FIELD *force, ALIEN alien){
    force->x = alien.x;
    force->y = alien.y;
}

//FUNÇÃO PARA FAZER COM QUE O CENTRO DA NAVE SEJA O MESMO DO CAMPO DE FORÇA
void update_force_field_nave(FORCE_FIELD *force, NAVE nave){
    force->x = nave.x;
    force->y = nave.y;
}

//FUNÇÃO PARA DESENHAR O CAMPO DE FORÇA
void draw_circle(FORCE_FIELD circle){
    al_draw_circle(circle.x, circle.y, circle.r, circle.cor, 2.0);
}

//FUNÇÃO PARA VERIFICAR SE TODOS OS ALIENS JÁ SAIRAM DE TELA OU FORAM ELIMINADOS
int verify_alien_out_screen(ALIEN *alien){
    int count = 0;
    for(int i = 0; i < ALIENS; i++){
        if(alien[i].x < 0 || alien[i].x > SCREEN_W || alien[i].y < 0 || alien[i].y > SCREEN_H){
            alien[i].show = 0;
        }
        if(!alien[i].show){
            count++;
        }
    }
    if(count == ALIENS){
        return 1;
    } else return 0;
}

//FUNÇÃO PARA INICIAR O "MOSTRAR RECORD"
void init_show_record(SHOW_RECORD *Show_Record){
    Show_Record->show = 0;
    Show_Record->show_times = 0;
}

void init_button(BUTTON *button){
    button->x = (2*SCREEN_W)/5;
    button->y = SCREEN_H/2;
    button->cor = al_map_rgb(255, 255, 255);
}

void init_second_button(BUTTON *button){
    button->x = (2*SCREEN_W)/5;
    button->y = 9*SCREEN_H/10;
    button->cor = al_map_rgb(255, 255, 255);
}

void draw_button(BUTTON button){
    al_draw_filled_rectangle(button.x, button.y, button.x + BUTTON_W, button.y + BUTTON_H, button.cor);
}

void init_buttons_array(BUTTON *Button){
    for(int i = 0; i < BACKGROUNDS; i++){
        Button[i].x = 80 + (i*1.2*BUTTON_BACK_W);
        Button[i].y = SCREEN_H/2 - BUTTON_BACK_H/2;
        Button[i].cor = al_map_rgb(255, 255, 255);
    }
}

void draw_button_background(BUTTON button){
    al_draw_filled_rectangle(button.x, button.y, button.x + BUTTON_BACK_W, button.y + BUTTON_H, button.cor);
}

int click_verify(ALLEGRO_EVENT evento, BUTTON background_selector){
    if(evento.mouse.x >= background_selector.x && evento.mouse.x <= (background_selector.x + BUTTON_BACK_W) &&
        evento.mouse.y >= background_selector.y && evento.mouse.y <= (background_selector.y + BUTTON_BACK_H)){
        return 1;
    }
    return 0;
}

int main(){
    srand(time(NULL));
    FILE *arquivo_score = fopen("score_file.txt", "r+");//ABRE O ARQUIVO COM O REGISTRO DOS SCORES
    ALLEGRO_DISPLAY *display = NULL;
	ALLEGRO_EVENT_QUEUE *event_queue = NULL;
    ALLEGRO_TIMER *timer = NULL;
    ALLEGRO_BITMAP *player_sprite = NULL;
    ALLEGRO_BITMAP *alien_sprite = NULL;
    ALLEGRO_BITMAP *background = NULL;
    ALLEGRO_BITMAP *background_1 = NULL;

    //inicializa o Allegro
	if(!al_init()) {
		fprintf(stderr, "failed to initialize allegro!\n");
		return -1;
	}

    //Cria um display
    display = al_create_display(SCREEN_W, SCREEN_H);
	if(!display) {
		fprintf(stderr, "failed to create display!\n");
		return -1;
	}

    //inicializa o módulo de imagens do Allegro
    if(!al_init_image_addon()) {
        fprintf(stderr, "failed to initialize image addon!\n");
        return -1;
    }

    //inicializa o módulo de primitivas do Allegro
    if(!al_init_primitives_addon()){
		fprintf(stderr, "failed to initialize primitives!\n");
        return -1;
    }	

    //cria um temporizador que incrementa uma unidade a cada 1.0/FPS segundos
    timer = al_create_timer(1.0 / FPS);
    if(!timer) {
		fprintf(stderr, "failed to create timer!\n");
		return -1;
	}

    //cria a fila de eventos
	event_queue = al_create_event_queue();
	if(!event_queue) {
		fprintf(stderr, "failed to create event_queue!\n");
		al_destroy_display(display);
		return -1;
	}

    //instala o teclado
	if(!al_install_keyboard()) {
		fprintf(stderr, "failed to install keyboard!\n");
		return -1;
    }

    //instala o mouse
    if(!al_install_mouse()){
        fprintf(stderr, "failed to initialize mouse!\n");
        return -1;
    }

    //instala o sprite do foguete
    player_sprite = al_load_bitmap("sprites/Rocket.png");
    if(!player_sprite){
        fprintf(stderr, "failed to initialize bitmap!\n");
        return -1;
    }

    //instala o sprite do foguete
    alien_sprite = al_load_bitmap("sprites/Alien.png");
    if(!alien_sprite){
        fprintf(stderr, "failed to initialize bitmap!\n");
        return -1;
    }

    //Instala um dos backgrounds
    background = al_load_bitmap("wallpaper_menu.png");
    background_1 = al_load_bitmap("planet_background/1 background/orig.png");
    if(!background_1){
        fprintf(stderr, "failed to initialize bitmap!");
        return -1;
    }

    //inicializa fontes
    al_init_font_addon();
    al_init_ttf_addon();
    ALLEGRO_FONT *jandaManatee = al_load_font("JandaManateeSolid.ttf", 32, 1);
    ALLEGRO_FONT *hey_comic = al_load_font("Hey Comic.ttf", 32, 1);
    ALLEGRO_FONT *size_32 = al_load_font("arial.ttf", 32, 1); 
    if(jandaManatee == NULL || hey_comic == NULL || size_32 == NULL) {
		fprintf(stderr, "font file does not exist or cannot be accessed!\n");
	}


    
	//registra na fila os eventos de tempo: quando o tempo altera de t para t+1
	al_register_event_source(event_queue, al_get_timer_event_source(timer));

    //registra na fila os eventos de tela (ex: clicar no X na janela)
    al_register_event_source(event_queue, al_get_display_event_source(display));
    
	//registra na fila os eventos de teclado (ex: pressionar uma tecla)
	al_register_event_source(event_queue, al_get_keyboard_event_source());
    
    //registra na fila os eventos de teclado (ex: pressionar uma tecla)
    al_register_event_source(event_queue, al_get_mouse_event_source());
    
    BUTTON button;
    init_button(&button);

    draw_scenario(background);

    char play_button[10];
    strcpy(play_button, "PLAY!");
    draw_button(button);
    al_draw_text(jandaManatee, al_map_rgb(0, 30, 130), 4.5*SCREEN_W/10, SCREEN_H/2, 0, play_button);

    //atualiza a tela quando tiver algo para mostrar
    al_flip_display();

   

    //INICIA UM MENU INICIAL
    int finish = 0;
    int menu = 1;
    while(menu){
        ALLEGRO_EVENT ev;
        al_wait_for_event(event_queue, &ev);

        draw_button(button);

        int scenario = 0; //FAZ COM QUE O JOGO NÃO VÁ PARA A SELEÇÃO DE CENÁRIOS NO INICIO
        int playing = 0; //FAZ COM QUE A GAMEPLAY NÃO INICIE COM O INICIO DO JOGO

        if(ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE){
            menu = 0; //PARA FECHAR O DISPLAY
        } else if(ev.type == ALLEGRO_EVENT_KEY_DOWN){
            switch(ev.keyboard.keycode){
                case ALLEGRO_KEY_1: playing = 1; //SE APERTAR 1 INICIA O JOGO
            }
        } else if(ev.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN){
            int mx = ev.mouse.x;
            int my = ev.mouse.y;

            if(mx >= button.x && mx <= (button.x + BUTTON_W) &&
               my >= button.y && my <= (button.y + BUTTON_H))
               scenario = 1;
        }

        if(finish){
            draw_scenario(background);
            draw_button(button);
            al_draw_text(jandaManatee, al_map_rgb(0, 30, 130), 4.5*SCREEN_W/10, SCREEN_H/2, 0, play_button);
            al_flip_display();
            finish = 0;
        }

       
        if(scenario){
            al_clear_to_color(al_map_rgb(0, 0, 0));
            BUTTON background_selector[BACKGROUNDS];
            BUTTON second_button;
            init_buttons_array(background_selector);
            init_second_button(&second_button);
            for(int i = 0; i < BACKGROUNDS; i++){
                draw_scenarios_buttons(background_selector[i], i);
            }
            char init_button[] = "Play Game!";
            draw_button(second_button);
            al_draw_text(jandaManatee, al_map_rgb(0, 30, 130), 4.2*SCREEN_W/10, 9*SCREEN_H/10, 0, init_button);
            al_flip_display();
            while(scenario){
                ALLEGRO_EVENT evento;
                al_wait_for_event(event_queue, &evento);
                if(evento.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN){
                    if(click_verify(evento, background_selector[0])){
                        background_1 = al_load_bitmap("planet_background/1 background/orig.png");
                        draw_boundary(background_selector[0]);
                        clear_boundaries(background_selector, 0);
                    }else if(click_verify(evento, background_selector[1])){
                        background_1 = al_load_bitmap("planet_background/2 background/orig.png");
                        draw_boundary(background_selector[1]);
                        clear_boundaries(background_selector, 1);
                    }else if(click_verify(evento, background_selector[2])){
                        background_1 = al_load_bitmap("planet_background/3 background/orig.png");
                        draw_boundary(background_selector[2]);
                        clear_boundaries(background_selector, 2);
                    }else if(click_verify(evento, background_selector[3])){
                        background_1 = al_load_bitmap("planet_background/4 background/orig.png");
                        draw_boundary(background_selector[3]);
                        clear_boundaries(background_selector, 3);
                    }
                    al_flip_display();
                    if(evento.mouse.x >= second_button.x && evento.mouse.x <= (second_button.x + BUTTON_W) &&
                       evento.mouse.y >= second_button.y && evento.mouse.y <= (second_button.y + BUTTON_H)){
                        playing = 1;
                        scenario = 0;
                    }
                }
            }
            scenario = 0;
        }

        int64_t activate_time = 0; 
        float score = 0 /*VARIÁVEL PARA O SCORE ATUAL*/,
              previous_score/*VARIÁVEL PARA O SCORE LIDO NO ARQUIVO*/,
              record/*VARIÁVEL PARA O RECORD*/;
              
        char score_text[32],
             final_score[32],
             final_record[32],
             text_record_mid[32];

        if(playing){
            al_start_timer(timer);
            NAVE nave; //CRIA A NAVE
            initNave(&nave);

            FORCE_FIELD force_field[ENTITIES]; // CRIA UM VETOR DE CAMPOS DE FORÇA
            
            init_force_field_nave(&force_field[ENTITIES - 1]);//O campo de força da nave é o que ocupa a última posição do vetor de campos de força

            ALIEN alien[ALIENS]; //CRIA UM VETOR DE ALIENS
            //INICIA CADA UM DOS ALIENS
            for(int i = 0; i < ALIENS; i++){
                initAlien(&alien[i], i);
            }
            
            init_force_field_alien(force_field, alien);//INICIA OS CAMPOS DOS ALIENS

            SHOW_RECORD show_score; //CRIA A FUNCIONALIDADE DE MOSTRAR RECORD
            init_show_record(&show_score);

            //INICIA A GAMEPLAY
            while (playing) {

                ALLEGRO_EVENT ev;

                al_wait_for_event(event_queue, &ev);

                if(ev.type == ALLEGRO_EVENT_TIMER){

                    draw_scenario(background_1);//DESENHA O CENÁRIO

                    update_nave(&nave); //ATUALIZA POSIÇÃO DA NAVE

                    //A CADA DOIS SEGUNDOS O JOGADOR PERDE 0.3 PTS
                    if(al_get_timer_count(timer)%(int)FPS*2 == 0){
                        score -= 0.3; 
                    }

                
                
                    for(int i = 0; i < ENTITIES; i++){
                        if(force_field[i].is_active){
                            draw_circle(force_field[i]); //SE O CAMPO DE FORÇA DE ALGUMA ENTIDADE ESTIVER ATIVO ELE SERÁ DESENHADO
                            for(int j = 0; j < ALIENS; j++){
                                //SE HOUVER UMA COLISÃO ENTRE UM ALIEN UM CAMPO DE FORÇA E ELE AINDA NÃO TIVER COLIDIDO COM UM CAMPO DE FORÇA
                                if(collision_alien_field(alien[j], force_field[i]) && alien[j].collision_times < 1){
                                    alien[j].show = 0; //O ALIEN SOME
                                    force_field[j].is_active = 1; //SEU CAMPO É ATIVADO
                                    force_field[j].activate_time = al_get_timer_count(timer) + FPS*0.5; //DETERMINA O DESAPARECIMENTO DO CAMPO EM 0.5s
                                    alien[j].collision_times++; //CONTA QUANTAS VEZES O ALIEN COLIDIU
                                    score += 0.08*(float)(alien[i].radius % ALIEN_RADIUS); //DÁ AO JOGADOR UMA QUANTIDADE DE PONTOS PROPORCIONAL AO RAIO DO ALIEN
                                    update_force_field_alien(&force_field[j], alien[j]); //COLOCA O CAMPO NA POSIÇÃO DO ALIEN
                                }
                                
                            }
                        //SE O TEMPO DE ATIVAÇÃO DO CAMPO FOR ULTRAPASSADO ELE É DESATIVADO
                        if(al_get_timer_count(timer) >= force_field[i].activate_time){
                                force_field[i].is_active = 0;
                            }
                        }
                    }
                    //DESENHA A NAVE
                    draw_nave(&nave, player_sprite);

                    //SE TODOS OS ALIENS ESTIVEREM FORA DE TELA REINICIA O VETOR DE ALIENS E SEUS CAMPOS
                    if(verify_alien_out_screen(alien)){
                        for(int i = 0; i < ALIENS; i++){
                            initAlien(&alien[i], i);
                        }
                        init_force_field_alien(force_field, alien);
                    }

                    //SE O ALIEN EM QUESTÃO NÃO TIVER SIDO APAGADO ATUALIZA SUA POSIÇÃO E DESENHA
                    for(int i = 0; i < ALIENS; i++){
                        if(alien[i].show){
                            update_alien(&alien[i]);
                            draw_alien(alien[i], alien_sprite);
                        }
                    }

                    //SE HOUVER A COLISÃO DE ALGUM ALIEN COM A NAVE O JOGO ACABA
                    for(int i = 0; i < ALIENS; i++){
                        if(collision_alien_nave(alien[i], nave)){
                            playing = 0;
                        }
                    }

                    //COPIA UM TEXTO FORMATADO CONTENDO O SCORE PARA A STRING 'score_text'
                    sprintf(score_text, "Score: %.2f", score);
                    //ESCREVE NA TELA O SCORE, NO CANTO INFERIOR ESQUERDO
                    al_draw_text(size_32, al_map_rgb(220, 30, 0), 0, SCREEN_H - 50, 0, score_text);

                    rewind(arquivo_score);// VOLTA O PONTEIRO PARA O INÍCIO DO ARQUIVO
                    /*LÊ O SCORE NO ARQUIVO, E SE O SCORE ATUAL FOR MAIOR QUE ELE, MOSTRA UMA MENSAGEM FALANDO QUE O RECORD FOI ALCANÇADO*/
                    if(fscanf(arquivo_score, "%f", &record) != EOF){
                        if(score > record && show_score.show == 0 && show_score.show_times == 0){
                            
                            show_score.time_init = al_get_timer_count(timer) + 1.5*FPS; //TEMPO DE DURAÇÃO DO TEXTO
                            show_score.show = 1; //MOSTRAR TEXTO
                            show_score.show_times = 1; //QUANTAS VEZES O TEXTO FOI MOSTRADO
                        }
                        //SE O TEXTO PODE SER MOSTRADO, DESENHE-O
                        if(show_score.show){ 
                            strcpy(text_record_mid, "Você alcnaçou um novo record!");
                            al_draw_text(hey_comic, al_map_rgb(255, 222, 33), SCREEN_W/4, SCREEN_H/2, 0, text_record_mid);
                        }
                        //SE O TEPO DE DURAÇÃO DO TEXTO FOR ULTRAPASSADO E ELE FOR MOSTRADO UMA VEZ, APAGUE-O
                        if(show_score.time_init <= al_get_timer_count(timer) && show_score.show_times == 1){
                            show_score.show = 0;
                        }
                    }

                    //ATUALIZA O DISPLAY
                    al_flip_display();
                    
                    //SE UM ALIEN TIVER ENCOSTADO NA NAVE
                    if(!playing){
                        al_rest(3); //PAUSA O DISPLAY

                        al_clear_to_color(al_map_rgb(0,0,0)); //PINTA A TELA DE PRETO

                        //ESCREVE NA TELA O SCORE FINAL DO JOGADOR
                        sprintf(final_score, "Your final score was: %.2f", score);
                        al_draw_text(jandaManatee, al_map_rgb(220, 30, 0), SCREEN_W/3, SCREEN_H/2, 0, final_score);

                        //ESCREVE NA TELA SEU ÚLTIMO RECORD
                        sprintf(final_record, "Your record is: %.2f", record);
                        al_draw_text(jandaManatee, al_map_rgb(220, 30, 0), SCREEN_W/3, SCREEN_H/2 + 50, 0, final_record);
                        
                        //ATUALIZA A TELA
                        al_flip_display();

                        //ESPERA 5s
                        al_rest(5);

                        rewind(arquivo_score); //Coloca o ponteiro do aqruivo
                        //SE O ARQUIVO ESTIVER VAZIO, O RECORD ANTERIOR É 0 
                        if(fscanf(arquivo_score, "%f", &previous_score) != 1){
                            previous_score = 0.0f;
                        }
                        //ESCREVE O ATUAL RECORD, SE O ANTERIOR FOR ALCANÇADO
                        if(score > previous_score){
                            rewind(arquivo_score);
                            fprintf(arquivo_score, "%.2f", score);
                            fflush(arquivo_score); 
                        }

                        finish = 1;
                    }

                }else if(ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE){
                    playing = 0;
                } else if (ev.type == ALLEGRO_EVENT_KEY_DOWN){

                    switch(ev.keyboard.keycode){
                        case ALLEGRO_KEY_A: nave.esq = 1; break; //SE APERTAR A, VAI PARA A ESQUERDA
                        case ALLEGRO_KEY_D: nave.dir = 1; break; //SE APERDAR D, VAI PARA A DIREITA
                        case ALLEGRO_KEY_W: nave.up  = 1; break; //SE APERTAR W, VAI PARA CIMA
                        case ALLEGRO_KEY_S: nave.down= 1; break; //SE APERTAR S, VAI PARA BAIXO
                        case ALLEGRO_KEY_SPACE: if(!force_field[ENTITIES - 1].is_active){ //SE APERTAR ESPAÇO E O CAMPO DE FORÇA DA NAVE ESTIVER DASATIVADO ELE É ATIVADO
                            force_field[ENTITIES - 1].is_active = 1;
                            force_field[ENTITIES - 1].activate_time = al_get_timer_count(timer) + FPS*0.5;//DETERMINA SUA DURAÇÃO PARA 0.5s
                            update_force_field_nave(&force_field[ENTITIES - 1], nave); //FAZ COM QUE ELE ESTEJA NO MESMO PONTO DA NAVE NO MOMENTO EM QUE FOII ATIVADO
                        }; break;
                        default: break;
                    }
                } else if (ev.type == ALLEGRO_EVENT_KEY_UP){

                    switch(ev.keyboard.keycode){
                        //QUANDO SOLTA ALGUMA TECLA A NAVE PARA DE SE MOVER NAQUELA DIREÇÃO
                        case ALLEGRO_KEY_A: nave.esq = 0; break; 
                        case ALLEGRO_KEY_D: nave.dir = 0; break;
                        case ALLEGRO_KEY_W: nave.up  = 0; break;
                        case ALLEGRO_KEY_S: nave.down= 0; break; 
                        default: break;
                    }
                }
            
            }
        }
    }
    fclose(arquivo_score);// FECHA O ARQUIVO DO SCORE
    return 0;
}