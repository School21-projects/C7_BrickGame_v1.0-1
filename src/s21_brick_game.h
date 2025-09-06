#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

#define FIELD_WIDTH 10
#define FIELD_HEIGHT 20
#define EMPTY_CELL 0
#define FIGURE_CELL 1
#define STOP_CELL 2
#define SCORE_FILE "build/high_score.txt"

typedef enum {
  Start,
  Pause,
  Terminate,
  Game_Over,
} UserAction_t;

typedef struct {
  int **field;
  int **next;
  int score;
  int high_score;
  int level;
  int speed;
  int pause;
  UserAction_t action;
} GameInfo_t;

// Экран приветствия
void start_screen();

// Инициализация игры
void init_game(GameInfo_t *obj);

// Выделение/освобождение памяти
void mem_work(GameInfo_t *obj, int mode);

// Отрисовка границ и игрового поля
void draw_borders();
void draw_field(int **field);

// Генерация случайной фигуры
int generate_random_figure(GameInfo_t *obj);

// Проверка, закончилась ли игра
int check_game_over(GameInfo_t *obj);

// Отрисовка следующей фигуры
void switch_to_next_figure(GameInfo_t *obj);

// Остановка фигуры
void stop_figure(GameInfo_t *obj);

// Работа с нижним сдвигом
int is_bottom_collision(GameInfo_t *obj);
void bottom_shifting(GameInfo_t *obj);

// Обновление игрового поля
void refresh_field(GameInfo_t *obj);

// Работа с боковым сдвигом
int is_left_side_collision(GameInfo_t *obj);
int is_right_side_collision(GameInfo_t *obj);
void side_shifting(GameInfo_t *obj, int direction);
void horizontal_move(GameInfo_t *obj, int direction);

// Работа с вращением фигуры
int type_figure(GameInfo_t *obj, int i, int j);
int is_rotate(GameInfo_t *obj, int i, int j, int figure);
void rotate_figure(GameInfo_t *obj, int i, int j, int figure);
void rotating(GameInfo_t *obj);

// Обработка нажатий
void key_process(GameInfo_t *obj, int *horizontal_move_flag);

// Работа с очисткой заполненных линий
int sum_of_line(GameInfo_t *obj, int i);
void clear_lines(GameInfo_t *obj);

// Проверка счёта
void update_score(GameInfo_t *obj, int count);
void check_score(GameInfo_t *obj);

// Показ следующей фигуры
void show_next_figure(GameInfo_t *obj);

// Показ счёта, рекорда, уровня
void draw_info(GameInfo_t *obj);

// Основной игровой цикл
void game_loop(GameInfo_t *obj);