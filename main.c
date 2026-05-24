#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>  

#define ALIENS 5
#define VEL_MAX_X 10

const int ENTITIES = ALIENS + 1;

const int SCREEN_W = 960;
const int SCREEN_H = 540;

const int GRASS_H = 60;

const int NAVE_W = 100;
const int NAVE_H = 50;

const int ALIEN_W = 50;
const int ALIEN_H = 40;
const int ALIEN_RADIUS = 50;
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
    int show;
    int collision_times;
    ALLEGRO_COLOR cor;
} ALIEN;

typedef struct Force_Field{
    float x, y;
    float r;
    int is_active;
    int32_t activate_time;
    ALLEGRO_COLOR cor;
} FORCE_FIELD;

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
    alien->show = 1;
    alien->collision_times = 0;
    alien->cor = al_map_rgb(rand()%256, rand()%256, rand()%256);
}

void draw_nave(NAVE *nave, ALLEGRO_BITMAP *player_sprite){

    float y_base = nave->y + NAVE_H;
    int original_w = al_get_bitmap_width(player_sprite);
    int original_h = al_get_bitmap_height(player_sprite);


    al_draw_scaled_bitmap(player_sprite, 0, 0,original_w, original_h, nave->x - NAVE_W/2, nave->y - NAVE_H/2 ,NAVE_W, NAVE_H, ALLEGRO_FLIP_HORIZONTAL);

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
    if(alien->x > SCREEN_W - ALIEN_W/2 || alien->x + alien->vel_x < 0){
        alien->y += alien->vel_y;
        alien->vel_x *= -1;
    } 
    alien->x += alien->vel_x;
}

int collision_alien_field(ALIEN alien, FORCE_FIELD field){
    float x_a_f = pow(alien.x - field.x, 2);
    float y_a_f = pow(alien.y - field.y, 2);
    float distance_field_alien = sqrt(x_a_f + y_a_f);
    if(distance_field_alien <= field.r){
        return 1;
    } else return 0;
}

void init_force_field_alien(FORCE_FIELD *force){
    for(int i = 0; i < ALIENS; i++){
        force[i].r = RADIUS;
        force[i].is_active = 0;
        force[i].cor = al_map_rgb(0, 255, 0);
    }
}

void init_force_field_nave(FORCE_FIELD *force){
    force->r = RADIUS;
    force->is_active = 0;
    force->cor = al_map_rgb(0, 255, 0);
}

void update_force_field_alien(FORCE_FIELD *force, ALIEN alien){
    force->x = alien.x;
    force->y = alien.y;
}

void update_force_field_nave(FORCE_FIELD *force, NAVE nave){
    force->x = nave.x;
    force->y = nave.y;
}

void draw_circle(FORCE_FIELD circle){
    al_draw_circle(circle.x, circle.y, circle.r, circle.cor, 2.0);
}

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

int main(){
    srand(time(NULL));
    ALLEGRO_DISPLAY *display = NULL;
	ALLEGRO_EVENT_QUEUE *event_queue = NULL;
    ALLEGRO_TIMER *timer = NULL;
    ALLEGRO_BITMAP *player_sprite = NULL;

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
    player_sprite = al_load_bitmap("Rocket.png");
    if(!player_sprite){
        fprintf(stderr, "failed to initialize bitmap!\n");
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

    FORCE_FIELD force_field[ENTITIES];
    init_force_field_alien(force_field);
    init_force_field_nave(&force_field[ENTITIES - 1]);

    ALIEN alien[ALIENS];
    for(int i = 0; i < ALIENS; i++){
        initAlien(&alien[i], i);
    }

    int playing = 1;
    int64_t activate_time = 0;
    al_start_timer(timer);
    while (playing)
    {

        ALLEGRO_EVENT ev;

        al_wait_for_event(event_queue, &ev);

        if(ev.type == ALLEGRO_EVENT_TIMER){

            draw_scenario();

            update_nave(&nave);

            
        
            for(int i = 0; i < ENTITIES; i++){
                if(force_field[i].is_active){
                    draw_circle(force_field[i]);
                    for(int j = 0; j < ALIENS; j++){
                        if(collision_alien_field(alien[j], force_field[i]) && alien[j].collision_times < 1){
                            alien[j].show = 0;
                            force_field[j].is_active = 1;
                            force_field[j].activate_time = al_get_timer_count(timer) + FPS*0.5;
                            alien[j].collision_times++;
                            update_force_field_alien(&force_field[j], alien[j]);
                        }
                        
                    }
                    
                if(al_get_timer_count(timer) >= force_field[i].activate_time){
                        force_field[i].is_active = 0;
                    }
                }
            }
            draw_nave(&nave, player_sprite);

            if(verify_alien_out_screen(alien)){
                for(int i = 0; i < ALIENS; i++){
                    initAlien(&alien[i], i);
                }
                init_force_field_alien(force_field);
            }

            for(int i = 0; i < ALIENS; i++){
                if(alien[i].show){
                    update_alien(&alien[i]);
                    draw_alien(alien[i]);
                }
            }

            al_flip_display();

           

            if(al_get_timer_count(timer)%(int)FPS == 0){
               // printf("\n%d segundos se passaram..", (int)(al_get_timer_count(timer)/FPS));
            }
        }else if(ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE){
            playing = 0;
        } else if (ev.type == ALLEGRO_EVENT_KEY_DOWN){
           // printf("\ncodigo tecla %d", ev.keyboard.keycode);

            switch(ev.keyboard.keycode){
                case ALLEGRO_KEY_A: nave.esq = 1; break;
                case ALLEGRO_KEY_D: nave.dir = 1; break;
                case ALLEGRO_KEY_W: nave.up  = 1; break;
                case ALLEGRO_KEY_S: nave.down= 1; break;
                case ALLEGRO_KEY_SPACE: if(!force_field[ENTITIES - 1].is_active){
                    force_field[ENTITIES - 1].is_active = 1;
                    force_field[ENTITIES - 1].activate_time = al_get_timer_count(timer) + FPS*0.5;
                    update_force_field_nave(&force_field[ENTITIES - 1], nave);
                }; break;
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