#include <stdio.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>
#include <stdlib.h>
#include <time.h>  

#define ALIENS 4
#define VEL_MAX_X 10

const int SCREEN_W = 960;
const int SCREEN_H = 540;

const int GRASS_H = 60;

const int NAVE_W = 100;
const int NAVE_H = 50;

const int ALIEN_W = 50;
const int ALIEN_H = 40;
const int GAP = ALIEN_W + 10;

const float RADIUS = 50;

const float FPS = 60;

typedef struct Nave{
    float x, y;
    float vel;
    int esq, dir;
    int up, down;
    ALLEGRO_COLOR cor;
} NAVE;

typedef struct Alien{
    float x, y;
    float vel_x, vel_y;
    int size_h, size_w;
    ALLEGRO_COLOR cor;
} ALIEN;

typedef struct Circle{
    float x, y;
    float r;
    ALLEGRO_COLOR cor;
} CIRCLE;

void draw_scenario(){
    al_clear_to_color(al_map_rgb(0,0,0));

    al_draw_filled_rectangle(0, SCREEN_H - GRASS_H, SCREEN_W, SCREEN_H,
                             al_map_rgb(0, 255, 0));
}

void initNave(NAVE *nave){
    nave->x = SCREEN_W/2;
    nave->y = SCREEN_H - (GRASS_H + NAVE_H/2);
    nave->vel = 20;
    nave->esq = 0;
    nave->dir = 0;
    nave->up = 0;
    nave->down = 0;
    nave->cor = al_map_rgb(0, 0, 255);
}

void initAlien(ALIEN *alien, int times){
    alien->x = times*GAP;
    alien->y = 0;
    alien->size_h = 20 + (rand() % ALIEN_H);
    alien->size_w = 30 + (rand() % ALIEN_W);
    alien->vel_x =  10 + (rand() % VEL_MAX_X);
    alien->vel_y = alien->size_h;
    alien->cor = al_map_rgb(rand()%256, rand()%256, rand()%256);
}

void draw_nave(NAVE *nave){

    float y_base = nave->y + NAVE_H;

    al_draw_filled_triangle(nave->x, nave->y, 
                            (nave->x) - (NAVE_W/2), y_base, (nave->x) + (NAVE_W/2),
                            y_base, nave->cor);
}

void draw_alien(ALIEN alien){

    float y_base = SCREEN_H - (GRASS_H - NAVE_H/2);

    al_draw_filled_rectangle(alien.x, alien.y, alien.x + alien.size_w,
                                 alien.y + alien.size_h, alien.cor);
}

void update_nave(NAVE *nave){
    if(nave->esq){
        nave->x -= nave->vel;
    } else if(nave->dir){
        nave->x += nave->vel;
    }

    if(nave->up){
        nave->y -= nave->vel;
    } else if(nave->down){
        nave->y += nave->vel;
    }

    if(nave->x > SCREEN_W + NAVE_W/2){
        nave->x = 0;
    } else if(nave->x < 0){
        nave->x = SCREEN_W + NAVE_W/2;
    }
}

void update_alien(ALIEN *alien){
    if(alien->x > SCREEN_W - ALIEN_W/2 || alien->x < 0){
        alien->y += alien->vel_y;
        alien->vel_x *= -1;
    } 
    alien->x += alien->vel_x;
}

int colisao_alien_solo(ALIEN alien){
    if(alien.y + ALIEN_H > SCREEN_H - GRASS_H){
        return 1;
    } else return 0;
}

int init_circle(CIRCLE *circle, NAVE nave){
    circle->x = nave.x;
    circle->y = nave.y;
    circle->r = RADIUS;
    circle->cor = al_map_rgb(0, 255, 0);
    return 1;
}

void draw_circle(CIRCLE circle){
    al_draw_circle(circle.x, circle.y, circle.r, circle.cor, 2.0);
}


int main(){
    srand(time(NULL));
    ALLEGRO_DISPLAY *display = NULL;
	ALLEGRO_EVENT_QUEUE *event_queue = NULL;
    ALLEGRO_TIMER *timer = NULL;

    //inicializa o Allegro
	if(!al_init()) {
		fprintf(stderr, "failed to initialize allegro!\n");
		return -1;
	}

    

    display = al_create_display(SCREEN_W, SCREEN_H);
	if(!display) {
		fprintf(stderr, "failed to create display!\n");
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

    
	//registra na fila os eventos de tempo: quando o tempo altera de t para t+1
	al_register_event_source(event_queue, al_get_timer_event_source(timer));

    //registra na fila os eventos de tela (ex: clicar no X na janela)
    al_register_event_source(event_queue, al_get_display_event_source(display));
    
	//registra na fila os eventos de teclado (ex: pressionar uma tecla)
	al_register_event_source(event_queue, al_get_keyboard_event_source());
    
    //registra na fila os eventos de teclado (ex: pressionar uma tecla)
    al_register_event_source(event_queue, al_get_mouse_event_source());
    

    al_clear_to_color(al_map_rgb(0,0,255));
    //atualiza a tela quando tiver algo para mostrar
    al_flip_display();

    NAVE nave;
    initNave(&nave);

    CIRCLE circle;
    init_circle(&circle, nave);

    ALIEN alien[ALIENS];
    for(int i = 0; i < ALIENS; i++){
        initAlien(&alien[i], i);
    }

    int playing = 1;
    int show_circle = 0;
    al_start_timer(timer);
    while (playing)
    {

        ALLEGRO_EVENT ev;

        al_wait_for_event(event_queue, &ev);

        if(ev.type == ALLEGRO_EVENT_TIMER){

            draw_scenario();

            update_nave(&nave);

            if(show_circle){
                draw_circle(circle);
            }
            draw_nave(&nave);

            for(int i = 0; i < ALIENS; i++){
                update_alien(&alien[i]);
                draw_alien(alien[i]);
            }

            al_flip_display();

            for(int i = 0; i < ALIENS; i++){
                if(colisao_alien_solo(alien[i])){
                    playing = 0;
                }
            }

            if(al_get_timer_count(timer)%(int)FPS == 0){
                printf("\n%d segundos se passaram..", (int)(al_get_timer_count(timer)/FPS));
            }
        }else if(ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE){
            playing = 0;
        } else if (ev.type == ALLEGRO_EVENT_KEY_DOWN){
            printf("\ncodigo tecla %d", ev.keyboard.keycode);

            switch(ev.keyboard.keycode){
                case ALLEGRO_KEY_A: nave.esq = 1; break;
                case ALLEGRO_KEY_D: nave.dir = 1; break;
                case ALLEGRO_KEY_W: nave.up  = 1; break;
                case ALLEGRO_KEY_S: nave.down= 1; break;
                case ALLEGRO_KEY_SPACE: show_circle = init_circle(&circle, nave); break;
                default: break;
            }
        } else if (ev.type == ALLEGRO_EVENT_KEY_UP){

            switch(ev.keyboard.keycode){
                case ALLEGRO_KEY_A: nave.esq = 0; break;
                case ALLEGRO_KEY_D: nave.dir = 0; break;
                case ALLEGRO_KEY_W: nave.up  = 0; break;
                case ALLEGRO_KEY_S: nave.down= 0; break; 
                default: break;
            }
        }
    
    }
    return 0;
}