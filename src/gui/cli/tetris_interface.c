#include "../../s21_brick_game.h"

void start_screen() {
  initscr();
  cbreak();
  noecho();
  curs_set(FALSE);
  mvprintw(5, 5, "WELCOME TO TETRIS!");
  mvprintw(6, 5, "Press s to start");
  while (getch() != 's') {
    refresh();
  }
  endwin();
}

void init_game(GameInfo_t *obj) {
  srand(time(NULL));

  initscr();
  cbreak();
  noecho();
  curs_set(FALSE);
  keypad(stdscr, TRUE);
  nodelay(stdscr, TRUE);
  start_color();
  init_pair(1, COLOR_RED, COLOR_BLACK);

  obj->action = Start;
  obj->level = 1;
  obj->speed = 1000000;
  obj->score = 0;

  FILE *file = fopen(SCORE_FILE, "r");
  if (file) {
    fscanf(file, "%d", &obj->high_score);
    fclose(file);
  }

  generate_random_figure(obj);
  switch_to_next_figure(obj);
  show_next_figure(obj);
}

void draw_borders() {
  for (int i = 0; i < FIELD_HEIGHT + 2; i++) {
    for (int j = 0; j < FIELD_WIDTH + 2; j++) {
      if (i == 0 || i == FIELD_HEIGHT + 1 || j == 0 || j == FIELD_WIDTH + 1) {
        mvprintw(i, j * 2, "[]");
      }
    }
  }
}

void draw_field(int **field) {
  for (int i = 0; i < FIELD_HEIGHT; i++) {
    for (int j = 0; j < FIELD_WIDTH; j++) {
      if (field[i][j] == 1 || field[i][j] == 2) {
        attron(COLOR_PAIR(1));
        mvprintw(i + 1, (j + 1) * 2, "[]");
        attroff(COLOR_PAIR(1));
      } else {
        mvprintw(i + 1, (j + 1) * 2, "  ");
      }
    }
  }
}

int generate_random_figure(GameInfo_t *obj) {
  int rand_numb = rand() % 7 + 1;
  switch (rand_numb) {
    case 1:
      obj->next[0][1] = 1;
      obj->next[0][2] = 1;
      obj->next[0][3] = 1;
      obj->next[0][4] = 1;
      break;
    case 2:
      obj->next[0][1] = 1;
      obj->next[1][1] = 1;
      obj->next[1][2] = 1;
      obj->next[1][3] = 1;
      break;
    case 3:
      obj->next[0][3] = 1;
      obj->next[1][1] = 1;
      obj->next[1][2] = 1;
      obj->next[1][3] = 1;
      break;
    case 4:
      obj->next[0][1] = 1;
      obj->next[0][2] = 1;
      obj->next[1][1] = 1;
      obj->next[1][2] = 1;
      break;
    case 5:
      obj->next[0][2] = 1;
      obj->next[0][3] = 1;
      obj->next[1][1] = 1;
      obj->next[1][2] = 1;
      break;
    case 6:
      obj->next[0][1] = 1;
      obj->next[0][2] = 1;
      obj->next[1][2] = 1;
      obj->next[1][3] = 1;
      break;
    case 7:
      obj->next[0][2] = 1;
      obj->next[1][1] = 1;
      obj->next[1][2] = 1;
      obj->next[1][3] = 1;
      break;
  }
  return rand_numb;
}

void show_next_figure(GameInfo_t *obj) {
  attron(COLOR_PAIR(1));
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 5; j++) {
      if (obj->next[i][j] == FIGURE_CELL) {
        mvprintw(4 + i, FIELD_WIDTH * 2 + 4 + (j * 2), "[]");
      } else {
        mvprintw(4 + i, FIELD_WIDTH * 2 + 4 + (j * 2), "  ");
      }
    }
  }
  attroff(COLOR_PAIR(1));
}

void draw_info(GameInfo_t *obj) {
  mvprintw(0, FIELD_WIDTH * 2 + 4, "Level: %d", obj->level);
  mvprintw(1, FIELD_WIDTH * 2 + 4, "Score: %d", obj->score);
  mvprintw(2, FIELD_WIDTH * 2 + 4, "High Score: %d", obj->high_score);
  mvprintw(3, FIELD_WIDTH * 2 + 4, "Next figure:");
}