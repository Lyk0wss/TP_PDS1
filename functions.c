#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>  

#define ALIENS 15
#define VEL_MAX_X 5

const int ENTITIES = ALIENS + 1;

const int SCREEN_W = 960;
const int SCREEN_H = 540;

const int GRASS_H = 60;

const int NAVE_W = 50;
const int NAVE_H = 50;
const int NAVE_RADIUS = 23;

const int ALIEN_W = 50;
const int ALIEN_H = 40;
const int ALIEN_RADIUS = 60;
const int GAP = ALIEN_W + 10;

const float RADIUS = 50;

const float FPS = 60;

typedef struct Nave{
    float x, y;
    int radius;
    float vel;
    int esq, dir;
    int up, down;
    ALLEGRO_COLOR cor;
} NAVE;

typedef struct Alien{
    float x, y;
    float vel_x, vel_y;
    int size_h, size_w, radius;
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
    nave->radius = NAVE_RADIUS;
    nave->vel = 20;
    nave->esq = 0;
    nave->dir = 0;
    nave->up = 0;
    nave->down = 0;
    nave->cor = al_map_rgb(0, 0, 255);
}

void initAlien(ALIEN *alien, int times){
    alien->x = times*GAP + (rand() % SCREEN_W);
    alien->y = 0;
    alien->size_h = 20 + (rand() % ALIEN_H);
    alien->size_w = 30 + (rand() % ALIEN_W);
    alien->radius = 10 + (rand() % ALIEN_RADIUS);
    alien->vel_x  = 10 + (rand() % VEL_MAX_X);
    alien->vel_y  =  3 +  (rand() % VEL_MAX_X);
    alien->show = 1;
    alien->collision_times = 0;
    alien->cor = al_map_rgb(rand()%256, rand()%256, rand()%256);
}

void draw_nave(NAVE *nave, ALLEGRO_BITMAP *player_sprite){

    float y_base = nave->y + NAVE_H;
    int original_w = al_get_bitmap_width(player_sprite);
    int original_h = al_get_bitmap_height(player_sprite);


    al_draw_scaled_bitmap(player_sprite, 0, 0,original_w, original_h,
                          nave->x - NAVE_W/2, nave->y - NAVE_H/2 ,NAVE_W,
                          NAVE_H, ALLEGRO_FLIP_HORIZONTAL);

}

void draw_alien(ALIEN alien, ALLEGRO_BITMAP *alien_sprite){

    int original_w = al_get_bitmap_width(alien_sprite);
    int original_h = al_get_bitmap_height(alien_sprite);

    al_draw_scaled_bitmap(alien_sprite, 0, 0, original_w, original_w,
                          alien.x - alien.radius, alien.y - 2*alien.radius/3,
                          2*alien.radius, 2*alien.radius,
                          ALLEGRO_FLIP_HORIZONTAL);
    al_draw_circle(alien.x, alien.y, alien.radius, alien.cor, 2.0);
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
    alien->y += alien->vel_y;
}

int collision_alien_field(ALIEN alien, FORCE_FIELD field){
    float x_a_f = pow(alien.x - field.x, 2);
    float y_a_f = pow(alien.y - field.y, 2);
    float distance_field_alien = sqrt(x_a_f + y_a_f);
    if(distance_field_alien <= field.r + alien.radius){
        return 1;
    } else return 0;
}

int collision_alien_nave(ALIEN alien, NAVE nave){
    float x_a_n = pow(alien.x - nave.x, 2);
    float y_a_n = pow(alien.y - nave.y, 2);
    float distance_nave_alien = sqrt(x_a_n + y_a_n);
    if(distance_nave_alien <= nave.radius + alien.radius && alien.show){
        return 1;
    } else return 0;
}

void init_force_field_alien(FORCE_FIELD *force, ALIEN *alien){
    for(int i = 0; i < ALIENS; i++){
        force[i].r = alien[i].radius;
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
