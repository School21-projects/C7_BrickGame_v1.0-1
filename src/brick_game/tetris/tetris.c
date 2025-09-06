#include "../../s21_brick_game.h"

void mem_work(GameInfo_t *obj, int mode) {
  if (mode == 1) {
    obj->field = (int **)calloc(FIELD_HEIGHT, sizeof(int *));
    obj->next = (int **)calloc(2, sizeof(int *));
    for (int i = 0; i < FIELD_HEIGHT; i++) {
      obj->field[i] = (int *)calloc(FIELD_WIDTH, sizeof(int));
    }
    obj->next[0] = (int *)calloc(5, sizeof(int));
    obj->next[1] = (int *)calloc(5, sizeof(int));
  } else if (mode == 2) {
    for (int i = 0; i < FIELD_HEIGHT; i++) {
      free(obj->field[i]);
    }
    free(obj->next[0]);
    free(obj->next[1]);
    free(obj->field);
    free(obj->next);
  }
}

int check_game_over(GameInfo_t *obj) {
  int res = 0;
  for (int i = 0; i < 2; i++) {
    if (!(i == 1 && obj->next[0][4] == 1)) {
      for (int j = 2; j < 7; j++) {
        if (obj->field[i][j] == STOP_CELL) {
          obj->action = Game_Over;
          res = 1;
          break;
        }
      }
    }
    if (res) {
      break;
    }
  }
  return res;
}

void switch_to_next_figure(GameInfo_t *obj) {
  if (!check_game_over(obj)) {
    for (int i = 0; i < 2; i++) {
      for (int j = 1; j < 5; j++) {
        if (obj->next[i][j] == FIGURE_CELL) {
          obj->field[i][j + 2] = FIGURE_CELL;
        }
        obj->next[i][j] = EMPTY_CELL;
      }
    }
    generate_random_figure(obj);
  }
}

void stop_figure(GameInfo_t *obj) {
  for (int i = 0; i < FIELD_HEIGHT; i++) {
    for (int j = 0; j < FIELD_WIDTH; j++) {
      if (obj->field[i][j] == 1) {
        obj->field[i][j] = 2;
      }
    }
  }
}

int is_bottom_collision(GameInfo_t *obj) {
  for (int i = FIELD_HEIGHT - 1; i >= 0; i--) {
    for (int j = 0; j < FIELD_WIDTH; j++) {
      if (obj->field[i][j] == FIGURE_CELL) {
        if (i == FIELD_HEIGHT - 1 || obj->field[i + 1][j] == STOP_CELL) {
          return 1;
        }
      }
    }
  }
  return 0;
}

void bottom_shifting(GameInfo_t *obj) {
  for (int i = FIELD_HEIGHT - 2; i >= 0; i--) {
    for (int j = 0; j < FIELD_WIDTH; j++) {
      if (obj->field[i][j] == FIGURE_CELL) {
        obj->field[i][j] = EMPTY_CELL;
        obj->field[i + 1][j] = FIGURE_CELL;
      }
    }
  }
}

void refresh_field(GameInfo_t *obj) {
  if (is_bottom_collision(obj)) {
    stop_figure(obj);
    switch_to_next_figure(obj);
    show_next_figure(obj);
  } else {
    bottom_shifting(obj);
  }
}

int is_left_side_collision(GameInfo_t *obj) {
  for (int i = 0; i < FIELD_HEIGHT; i++) {
    for (int j = 0; j < FIELD_WIDTH; j++) {
      if (obj->field[i][j] == FIGURE_CELL) {
        if (j == 0 || obj->field[i][j - 1] == STOP_CELL) {
          return 1;
        }
      }
    }
  }
  return 0;
}

int is_right_side_collision(GameInfo_t *obj) {
  for (int i = 0; i < FIELD_HEIGHT; i++) {
    for (int j = FIELD_WIDTH - 1; j >= 0; j--) {
      if (obj->field[i][j] == FIGURE_CELL) {
        if (j == FIELD_WIDTH - 1 || obj->field[i][j + 1] == STOP_CELL) {
          return 1;
        }
      }
    }
  }
  return 0;
}

void side_shifting(GameInfo_t *obj, int direction) {
  for (int i = 0; i < FIELD_HEIGHT; i++) {
    if (direction == -1) {
      for (int j = 0; j < FIELD_WIDTH; j++) {
        if (obj->field[i][j] == FIGURE_CELL) {
          obj->field[i][j] = EMPTY_CELL;
          obj->field[i][j - 1] = FIGURE_CELL;
        }
      }
    } else {
      for (int j = FIELD_WIDTH - 1; j >= 0; j--) {
        if (obj->field[i][j] == FIGURE_CELL) {
          obj->field[i][j] = EMPTY_CELL;
          obj->field[i][j + 1] = FIGURE_CELL;
        }
      }
    }
  }
}

void horizontal_move(GameInfo_t *obj, int direction) {
  int res = 0;
  if (direction == -1) {
    res = is_left_side_collision(obj);
  } else if (direction == 1) {
    res = is_right_side_collision(obj);
  }
  if (res == 0) {
    side_shifting(obj, direction);
  }
}

int type_figure(GameInfo_t *obj, int i, int j) {
  int figure;
  if (i + 1 < FIELD_HEIGHT && j + 1 < FIELD_WIDTH &&
      obj->field[i][j + 1] == FIGURE_CELL &&
      obj->field[i + 1][j] == FIGURE_CELL &&
      obj->field[i + 1][j + 1] == FIGURE_CELL) {
    figure = 0;
  } else if (i + 3 < FIELD_HEIGHT && obj->field[i + 3][j] == FIGURE_CELL) {
    figure = 1;
  } else if (j + 3 < FIELD_WIDTH && obj->field[i][j + 3] == FIGURE_CELL) {
    figure = 2;
  } else if (i + 1 < FIELD_HEIGHT && j + 1 < FIELD_WIDTH && j - 1 >= 0 &&
             obj->field[i + 1][j - 1] == FIGURE_CELL &&
             obj->field[i][j + 1] == FIGURE_CELL) {
    figure = 3;
  } else if (i + 2 < FIELD_HEIGHT && j + 1 < FIELD_WIDTH &&
             obj->field[i + 1][j] == FIGURE_CELL &&
             obj->field[i + 2][j + 1] == FIGURE_CELL &&
             obj->field[i + 1][j + 1] == FIGURE_CELL) {
    figure = 4;
  } else if (i + 1 < FIELD_HEIGHT && j + 2 < FIELD_WIDTH &&
             obj->field[i][j + 1] == FIGURE_CELL &&
             obj->field[i + 1][j + 1] == FIGURE_CELL &&
             obj->field[i + 1][j + 2] == FIGURE_CELL) {
    figure = 5;
  } else if (i + 2 < FIELD_HEIGHT && j - 1 >= 0 &&
             obj->field[i + 1][j] == FIGURE_CELL &&
             obj->field[i + 1][j - 1] == FIGURE_CELL &&
             obj->field[i + 2][j - 1] == FIGURE_CELL) {
    figure = 6;
  } else if (i + 1 < FIELD_HEIGHT && j + 1 < FIELD_WIDTH && j - 1 >= 0 &&
             obj->field[i + 1][j - 1] == FIGURE_CELL &&
             obj->field[i + 1][j + 1] == FIGURE_CELL) {
    figure = 7;
  } else if (i + 2 < FIELD_HEIGHT && j + 1 < FIELD_WIDTH &&
             obj->field[i + 1][j + 1] == FIGURE_CELL &&
             obj->field[i + 2][j] == FIGURE_CELL) {
    figure = 8;
  } else if (i + 1 < FIELD_HEIGHT && j + 2 < FIELD_WIDTH &&
             obj->field[i + 1][j + 1] == FIGURE_CELL &&
             obj->field[i][j + 2] == FIGURE_CELL) {
    figure = 9;
  } else if (i + 2 < FIELD_HEIGHT && j - 1 >= 0 &&
             obj->field[i + 1][j - 1] == FIGURE_CELL &&
             obj->field[i + 2][j] == FIGURE_CELL) {
    figure = 10;
  } else if (i + 1 < FIELD_HEIGHT && j + 2 < FIELD_WIDTH &&
             obj->field[i + 1][j + 1] == FIGURE_CELL &&
             obj->field[i + 1][j + 2] == FIGURE_CELL) {
    figure = 11;
  } else if (i + 2 < FIELD_HEIGHT && j + 1 < FIELD_WIDTH &&
             obj->field[i][j + 1] == FIGURE_CELL &&
             obj->field[i + 2][j] == FIGURE_CELL) {
    figure = 12;
  } else if (i + 1 < FIELD_HEIGHT && j + 2 < FIELD_WIDTH &&
             obj->field[i][j + 2] == FIGURE_CELL &&
             obj->field[i + 1][j + 2] == FIGURE_CELL) {
    figure = 13;
  } else if (i + 2 < FIELD_HEIGHT && j - 1 >= 0 &&
             obj->field[i + 2][j - 1] == FIGURE_CELL) {
    figure = 14;
  } else if (i + 1 < FIELD_HEIGHT && j - 1 >= 0 &&
             obj->field[i + 1][j - 1] == FIGURE_CELL) {
    figure = 15;
  } else if (i + 2 < FIELD_HEIGHT && obj->field[i + 2][j] == FIGURE_CELL) {
    figure = 16;
  } else if (i + 1 < FIELD_HEIGHT && obj->field[i + 1][j] == FIGURE_CELL) {
    figure = 17;
  } else {
    figure = 18;
  }
  return figure;
}

int is_rotate(GameInfo_t *obj, int i, int j, int figure) {
  int res = 0;
  switch (figure) {
    case 1:
      if (i + 1 >= FIELD_HEIGHT || j - 1 < 0 || j + 2 >= FIELD_WIDTH ||
          obj->field[i + 1][j - 1] == STOP_CELL ||
          obj->field[i + 1][j + 1] == STOP_CELL ||
          obj->field[i + 1][j + 2] == STOP_CELL) {
        res = 1;
      }
      break;
    case 2:
      if (i - 1 < 0 || i + 2 >= FIELD_HEIGHT || j + 1 >= FIELD_WIDTH ||
          obj->field[i - 1][j + 1] == STOP_CELL ||
          obj->field[i + 1][j + 1] == STOP_CELL ||
          obj->field[i + 2][j + 1] == STOP_CELL) {
        res = 1;
      }
      break;
    case 3:
      if (i + 2 >= FIELD_HEIGHT || j - 1 < 0 ||
          obj->field[i][j - 1] == STOP_CELL ||
          obj->field[i + 2][j] == STOP_CELL) {
        res = 1;
      }
      break;
    case 4:
      if (j + 2 >= FIELD_WIDTH || obj->field[i][j + 1] == STOP_CELL ||
          obj->field[i][j + 2] == STOP_CELL) {
        res = 1;
      }
      break;
    case 5:
      if (i + 2 >= FIELD_HEIGHT || obj->field[i + 1][j] == STOP_CELL ||
          obj->field[i + 2][j] == STOP_CELL) {
        res = 1;
      }
      break;
    case 6:
      if (i + 1 >= FIELD_HEIGHT || j - 1 < 0 || j + 1 >= FIELD_WIDTH ||
          obj->field[i][j - 1] == STOP_CELL ||
          obj->field[i + 1][j + 1] == STOP_CELL) {
        res = 1;
      }
      break;
    case 7:
      if (i + 2 >= FIELD_HEIGHT || obj->field[i + 2][j] == STOP_CELL) {
        res = 1;
      }
      break;
    case 8:
      if (i + 1 >= FIELD_HEIGHT || j - 1 < 0 ||
          obj->field[i + 1][j - 1] == STOP_CELL) {
        res = 1;
      }
      break;
    case 9:
      if (i - 1 < 0 || j + 1 >= FIELD_WIDTH ||
          obj->field[i - 1][j + 1] == STOP_CELL) {
        res = 1;
      }
      break;
    case 10:
      if (i + 1 >= FIELD_HEIGHT || j + 1 >= FIELD_WIDTH ||
          obj->field[i + 1][j + 1] == STOP_CELL) {
        res = 1;
      }
      break;
    case 11:
      if (i + 2 >= FIELD_HEIGHT || j + 1 >= FIELD_WIDTH ||
          obj->field[i][j + 1] == STOP_CELL ||
          obj->field[i][j + 2] == STOP_CELL ||
          obj->field[i + 2][j + 1] == STOP_CELL) {
        res = 1;
      }
      break;
    case 12:
      if (i + 1 >= FIELD_HEIGHT || j - 1 < 0 || j + 1 >= FIELD_WIDTH ||
          obj->field[i][j - 1] == STOP_CELL ||
          obj->field[i + 1][j + 1] == STOP_CELL) {
        res = 1;
      }
      break;
    case 13:
      if (i + 2 >= FIELD_HEIGHT || j + 2 >= FIELD_WIDTH ||
          obj->field[i + 2][j + 1] == STOP_CELL ||
          obj->field[i + 2][j + 2] == STOP_CELL) {
        res = 1;
      }
      break;
    case 14:
      if (i + 1 >= FIELD_HEIGHT || j - 2 < 0 ||
          obj->field[i][j - 2] == STOP_CELL ||
          obj->field[i + 1][j - 2] == STOP_CELL ||
          obj->field[i + 1][j - 1] == STOP_CELL) {
        res = 1;
      }
      break;
    case 15:
      if (i + 2 < 0 || j - 2 < 0 || obj->field[i][j - 2] == STOP_CELL ||
          obj->field[i + 2][j - 2] == STOP_CELL ||
          obj->field[i + 2][j - 1] == STOP_CELL) {
        res = 1;
      }
      break;
    case 16:
      if (j + 2 >= FIELD_WIDTH || obj->field[i][j + 1] == STOP_CELL ||
          obj->field[i][j + 2] == STOP_CELL) {
        res = 1;
      }
      break;
    case 17:
      if (i + 2 >= FIELD_HEIGHT || j + 2 >= FIELD_WIDTH ||
          obj->field[i + 1][j + 2] == STOP_CELL ||
          obj->field[i + 2][j + 2] == STOP_CELL) {
        res = 1;
      }
      break;
    case 18:
      if (i + 1 >= FIELD_HEIGHT || j - 1 < 0 ||
          obj->field[i + 1][j - 1] == STOP_CELL ||
          obj->field[i + 1][j] == STOP_CELL) {
        res = 1;
      }
      break;
  }
  return res;
}

void rotate_figure(GameInfo_t *obj, int i, int j, int figure) {
  switch (figure) {
    case 1:
      obj->field[i][j] = EMPTY_CELL;
      obj->field[i + 2][j] = EMPTY_CELL;
      obj->field[i + 3][j] = EMPTY_CELL;
      obj->field[i + 1][j - 1] = FIGURE_CELL;
      obj->field[i + 1][j + 1] = FIGURE_CELL;
      obj->field[i + 1][j + 2] = FIGURE_CELL;
      break;
    case 2:
      obj->field[i][j] = EMPTY_CELL;
      obj->field[i][j + 2] = EMPTY_CELL;
      obj->field[i][j + 3] = EMPTY_CELL;
      obj->field[i - 1][j + 1] = FIGURE_CELL;
      obj->field[i + 1][j + 1] = FIGURE_CELL;
      obj->field[i + 2][j + 1] = FIGURE_CELL;
      break;
    case 3:
      obj->field[i][j] = EMPTY_CELL;
      obj->field[i][j + 1] = EMPTY_CELL;
      obj->field[i][j - 1] = FIGURE_CELL;
      obj->field[i + 2][j] = FIGURE_CELL;
      break;
    case 4:
      obj->field[i][j] = EMPTY_CELL;
      obj->field[i + 2][j + 1] = EMPTY_CELL;
      obj->field[i][j + 1] = FIGURE_CELL;
      obj->field[i][j + 2] = FIGURE_CELL;
      break;
    case 5:
      obj->field[i][j] = EMPTY_CELL;
      obj->field[i + 1][j + 2] = EMPTY_CELL;
      obj->field[i + 1][j] = FIGURE_CELL;
      obj->field[i + 2][j] = FIGURE_CELL;
      break;
    case 6:
      obj->field[i + 1][j - 1] = EMPTY_CELL;
      obj->field[i + 2][j - 1] = EMPTY_CELL;
      obj->field[i][j - 1] = FIGURE_CELL;
      obj->field[i + 1][j + 1] = FIGURE_CELL;
      break;
    case 7:
      obj->field[i + 1][j - 1] = EMPTY_CELL;
      obj->field[i + 2][j] = FIGURE_CELL;
      break;
    case 8:
      obj->field[i][j] = EMPTY_CELL;
      obj->field[i + 1][j - 1] = FIGURE_CELL;
      break;
    case 9:
      obj->field[i][j + 2] = EMPTY_CELL;
      obj->field[i - 1][j + 1] = FIGURE_CELL;
      break;
    case 10:
      obj->field[i + 2][j] = EMPTY_CELL;
      obj->field[i + 1][j + 1] = FIGURE_CELL;
      break;
    case 11:
      obj->field[i][j] = EMPTY_CELL;
      obj->field[i + 1][j] = EMPTY_CELL;
      obj->field[i + 1][j + 2] = EMPTY_CELL;
      obj->field[i][j + 1] = FIGURE_CELL;
      obj->field[i][j + 2] = FIGURE_CELL;
      obj->field[i + 2][j + 1] = FIGURE_CELL;
      break;
    case 12:
      obj->field[i + 1][j] = EMPTY_CELL;
      obj->field[i + 2][j] = EMPTY_CELL;
      obj->field[i][j - 1] = FIGURE_CELL;
      obj->field[i + 1][j + 1] = FIGURE_CELL;
      break;
    case 13:
      obj->field[i][j] = EMPTY_CELL;
      obj->field[i][j + 1] = EMPTY_CELL;
      obj->field[i + 2][j + 1] = FIGURE_CELL;
      obj->field[i + 2][j + 2] = FIGURE_CELL;
      break;
    case 14:
      obj->field[i][j] = EMPTY_CELL;
      obj->field[i + 2][j] = EMPTY_CELL;
      obj->field[i + 2][j - 1] = EMPTY_CELL;
      obj->field[i][j - 2] = FIGURE_CELL;
      obj->field[i + 1][j - 1] = FIGURE_CELL;
      obj->field[i + 1][j - 2] = FIGURE_CELL;
      break;
    case 15:
      obj->field[i][j] = EMPTY_CELL;
      obj->field[i + 1][j] = EMPTY_CELL;
      obj->field[i + 1][j - 1] = EMPTY_CELL;
      obj->field[i][j - 2] = FIGURE_CELL;
      obj->field[i + 2][j - 2] = FIGURE_CELL;
      obj->field[i + 2][j - 1] = FIGURE_CELL;
      break;
    case 16:
      obj->field[i + 2][j] = EMPTY_CELL;
      obj->field[i + 2][j + 1] = EMPTY_CELL;
      obj->field[i][j + 1] = FIGURE_CELL;
      obj->field[i][j + 2] = FIGURE_CELL;
      break;
    case 17:
      obj->field[i][j] = EMPTY_CELL;
      obj->field[i + 1][j] = EMPTY_CELL;
      obj->field[i + 1][j + 2] = FIGURE_CELL;
      obj->field[i + 2][j + 2] = FIGURE_CELL;
      break;
    case 18:
      obj->field[i][j] = EMPTY_CELL;
      obj->field[i + 2][j + 1] = EMPTY_CELL;
      obj->field[i + 1][j] = FIGURE_CELL;
      obj->field[i + 1][j - 1] = FIGURE_CELL;
      break;
  }
}

void rotating(GameInfo_t *obj) {
  for (int i = 0; i < FIELD_HEIGHT; i++) {
    for (int j = 0; j < FIELD_WIDTH; j++) {
      if (obj->field[i][j] == FIGURE_CELL) {
        int figure = type_figure(obj, i, j);
        if (!is_rotate(obj, i, j, figure)) {
          rotate_figure(obj, i, j, figure);
        }
        return;
      }
    }
  }
}

void key_process(GameInfo_t *obj, int *horizontal_move_flag) {
  int ch = getch();
  *horizontal_move_flag = 0;

  switch (ch) {
    case KEY_LEFT:
      horizontal_move(obj, -1);
      *horizontal_move_flag = 1;
      break;
    case KEY_RIGHT:
      horizontal_move(obj, 1);
      *horizontal_move_flag = 1;
      break;
    case KEY_DOWN:
      if (!is_bottom_collision(obj)) {
        bottom_shifting(obj);
      }
      break;
    case KEY_UP:
      rotating(obj);
      break;
    case 'q':
      obj->action = Terminate;
      break;
    case 'p':
      obj->action = Pause;
      break;
    case 's':
      while (!is_bottom_collision(obj)) {
        bottom_shifting(obj);
      }
      break;
  }
}

int sum_of_line(GameInfo_t *obj, int i) {
  int sum = 0;
  for (int j = 0; j < FIELD_WIDTH; j++) {
    sum += obj->field[i][j];
  }
  return sum;
}

void update_score(GameInfo_t *obj, int count) {
  switch (count) {
    case 0:
      break;
    case 1:
      obj->score += 100;
      break;
    case 2:
      obj->score += 300;
      break;
    case 3:
      obj->score += 700;
      break;
    default:
      obj->score += 1500;
      break;
  }
}

void clear_lines(GameInfo_t *obj) {
  int flag = 0, count = 0;
  for (int i = FIELD_HEIGHT - 1; i >= 0; i--) {
    for (int j = 0; j < FIELD_WIDTH; j++) {
      if (obj->field[i][j] != STOP_CELL) {
        flag = 1;
        break;
      }
    }
    if (!flag) {
      count++;
      for (int k = i; k > 0; k--) {
        for (int j = 0; j < FIELD_WIDTH; j++) {
          obj->field[k][j] = obj->field[k - 1][j];
        }
      }
      for (int j = 0; j < FIELD_WIDTH; j++) {
        obj->field[0][j] = EMPTY_CELL;
      }
      i++;
    }
    flag = 0;
  }
  update_score(obj, count);
}

void check_score(GameInfo_t *obj) {
  if (obj->score > obj->high_score) {
    obj->high_score = obj->score;
    FILE *file = fopen(SCORE_FILE, "w");
    if (file) {
      fprintf(file, "%d", obj->high_score);
      fclose(file);
    }
  }
  if (obj->score > obj->level * 600 && obj->level < 10) {
    obj->level++;
    obj->speed = obj->speed - (obj->speed / 5);
  }
}

void game_loop(GameInfo_t *obj) {
  int horizontal_move_flag = 0;
  struct timeval last_fall_time, current_time;
  gettimeofday(&last_fall_time, NULL);

  while (obj->action != Terminate && obj->action != Game_Over) {
    key_process(obj, &horizontal_move_flag);

    if (obj->action == Pause) {
      mvprintw(FIELD_HEIGHT / 2, FIELD_WIDTH - 1, "Pause");
      while (getch() != 'p');
      obj->action = Start;
      gettimeofday(&last_fall_time, NULL);
    }

    gettimeofday(&current_time, NULL);
    long elapsed = (current_time.tv_sec - last_fall_time.tv_sec) * 1000000L +
                   (current_time.tv_usec - last_fall_time.tv_usec);

    if (elapsed >= obj->speed) {
      if (!horizontal_move_flag) {
        refresh_field(obj);
      }
      gettimeofday(&last_fall_time, NULL);
    }
    if (obj->action != Game_Over) {
      clear_lines(obj);
      check_score(obj);
      draw_borders();
      draw_field(obj->field);
      draw_info(obj);
      refresh();
      napms(1);
    }
  }

  if (obj->action == Game_Over) {
    mvprintw(FIELD_HEIGHT / 2 - 1, FIELD_WIDTH - 3, "Game Over!");
    while (getch() != 'q');
  }
}