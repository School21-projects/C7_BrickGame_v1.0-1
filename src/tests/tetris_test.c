#include <check.h>

#include "../s21_brick_game.h"

START_TEST(test_update_action) {
  GameInfo_t obj;

  obj.action = Start;
  ck_assert_int_eq(obj.action, Start);

  obj.action = Pause;
  ck_assert_int_eq(obj.action, Pause);

  obj.action = Terminate;
  ck_assert_int_eq(obj.action, Terminate);

  obj.action = Game_Over;
  ck_assert_int_eq(obj.action, Game_Over);
}
END_TEST

START_TEST(test_mem_work) {
  GameInfo_t obj;
  mem_work(&obj, 1);

  for (int i = 0; i < FIELD_HEIGHT; i++) {
    for (int j = 0; j < FIELD_WIDTH; j++) {
      ck_assert_int_eq(obj.field[i][j], EMPTY_CELL);
    }
  }
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 5; j++) {
      ck_assert_int_eq(obj.next[i][j], EMPTY_CELL);
    }
  }

  mem_work(&obj, 2);
}
END_TEST

START_TEST(test_init_game) {
  GameInfo_t obj;

  mem_work(&obj, 1);
  init_game(&obj);

  ck_assert_int_eq(obj.action, Start);
  ck_assert_int_eq(obj.level, 1);
  ck_assert_int_eq(obj.speed, 1000000);
  ck_assert_int_eq(obj.score, 0);

  mem_work(&obj, 2);
  endwin();
}
END_TEST

START_TEST(test_update_score) {
  GameInfo_t obj;
  mem_work(&obj, 1);
  init_game(&obj);

  update_score(&obj, 1);
  ck_assert_int_eq(obj.score, 100);
  obj.score = 0;

  update_score(&obj, 2);
  ck_assert_int_eq(obj.score, 300);
  obj.score = 0;

  update_score(&obj, 3);
  ck_assert_int_eq(obj.score, 700);
  obj.score = 0;

  update_score(&obj, 4);
  ck_assert_int_eq(obj.score, 1500);

  mem_work(&obj, 2);
  endwin();
}
END_TEST

START_TEST(test_game_over) {
  GameInfo_t obj;
  mem_work(&obj, 1);

  ck_assert_int_eq(check_game_over(&obj), 0);

  obj.field[0][5] = 2;
  ck_assert_int_eq(check_game_over(&obj), 1);

  mem_work(&obj, 2);
}
END_TEST

START_TEST(test_bottom_collision) {
  GameInfo_t obj;
  mem_work(&obj, 1);

  obj.field[10][5] = 1;
  ck_assert_int_eq(is_bottom_collision(&obj), 0);

  obj.field[11][5] = 2;
  ck_assert_int_eq(is_bottom_collision(&obj), 1);
  obj.field[11][5] = 0;
  obj.field[10][5] = 0;

  obj.field[19][5] = 1;
  ck_assert_int_eq(is_bottom_collision(&obj), 1);

  mem_work(&obj, 2);
}
END_TEST

START_TEST(test_right_collision) {
  GameInfo_t obj;
  mem_work(&obj, 1);

  obj.field[10][5] = 1;
  ck_assert_int_eq(is_right_side_collision(&obj), 0);

  obj.field[10][6] = 2;
  ck_assert_int_eq(is_right_side_collision(&obj), 1);
  obj.field[10][5] = 0;
  obj.field[10][6] = 0;

  obj.field[10][9] = 1;
  ck_assert_int_eq(is_right_side_collision(&obj), 1);

  mem_work(&obj, 2);
}
END_TEST

START_TEST(test_left_collision) {
  GameInfo_t obj;
  mem_work(&obj, 1);

  obj.field[10][5] = 1;
  ck_assert_int_eq(is_left_side_collision(&obj), 0);

  obj.field[10][4] = 2;
  ck_assert_int_eq(is_left_side_collision(&obj), 1);
  obj.field[10][5] = 0;
  obj.field[10][4] = 0;

  obj.field[10][0] = 1;
  ck_assert_int_eq(is_left_side_collision(&obj), 1);

  mem_work(&obj, 2);
}
END_TEST

START_TEST(test_side_shifting) {
  GameInfo_t obj;
  mem_work(&obj, 1);

  obj.field[10][5] = 1;
  obj.field[11][6] = 1;
  side_shifting(&obj, -1);
  ck_assert_int_eq(obj.field[10][5], 0);
  ck_assert_int_eq(obj.field[10][4], 1);
  ck_assert_int_eq(obj.field[11][6], 0);
  ck_assert_int_eq(obj.field[11][5], 1);
  obj.field[10][4] = 0;
  obj.field[11][5] = 0;

  obj.field[10][5] = 1;
  obj.field[11][6] = 1;
  side_shifting(&obj, 1);
  ck_assert_int_eq(obj.field[10][5], 0);
  ck_assert_int_eq(obj.field[10][6], 1);
  ck_assert_int_eq(obj.field[11][6], 0);
  ck_assert_int_eq(obj.field[11][7], 1);

  mem_work(&obj, 2);
}
END_TEST

START_TEST(test_stop_figure) {
  GameInfo_t obj;
  mem_work(&obj, 1);

  obj.field[10][5] = 1;
  obj.field[10][6] = 1;
  stop_figure(&obj);
  ck_assert_int_eq(obj.field[10][5], 2);
  ck_assert_int_eq(obj.field[10][6], 2);

  mem_work(&obj, 2);
}
END_TEST

START_TEST(test_bottom_shifting) {
  GameInfo_t obj;
  mem_work(&obj, 1);

  obj.field[9][6] = 1;
  obj.field[10][5] = 1;
  obj.field[10][6] = 1;
  obj.field[10][7] = 1;
  bottom_shifting(&obj);
  ck_assert_int_eq(obj.field[9][6], 0);
  ck_assert_int_eq(obj.field[10][5], 0);
  ck_assert_int_eq(obj.field[10][6], 1);
  ck_assert_int_eq(obj.field[10][7], 0);
  ck_assert_int_eq(obj.field[11][5], 1);
  ck_assert_int_eq(obj.field[11][6], 1);
  ck_assert_int_eq(obj.field[11][7], 1);

  mem_work(&obj, 2);
}
END_TEST

START_TEST(test_type_figure) {
  GameInfo_t obj;
  mem_work(&obj, 1);

  obj.field[9][6] = 1;
  obj.field[10][6] = 1;
  obj.field[11][6] = 1;
  obj.field[12][6] = 1;
  ck_assert_int_eq(type_figure(&obj, 9, 6), 1);
  obj.field[10][6] = 0;
  obj.field[11][6] = 0;
  obj.field[12][6] = 0;

  obj.field[9][7] = 1;
  obj.field[9][8] = 1;
  obj.field[9][9] = 1;
  ck_assert_int_eq(type_figure(&obj, 9, 6), 2);
  obj.field[9][8] = 0;
  obj.field[9][9] = 0;

  obj.field[10][6] = 1;
  obj.field[10][5] = 1;
  ck_assert_int_eq(type_figure(&obj, 9, 6), 3);
  obj.field[10][6] = 0;
  obj.field[10][5] = 0;

  obj.field[10][7] = 1;
  obj.field[10][8] = 1;
  ck_assert_int_eq(type_figure(&obj, 9, 6), 5);
  obj.field[9][6] = 0;
  obj.field[10][8] = 0;

  obj.field[10][8] = 1;
  obj.field[11][8] = 1;
  ck_assert_int_eq(type_figure(&obj, 9, 7), 4);
  obj.field[10][8] = 0;
  obj.field[11][8] = 0;

  obj.field[10][6] = 1;
  obj.field[11][6] = 1;
  ck_assert_int_eq(type_figure(&obj, 9, 7), 6);
  obj.field[11][6] = 0;

  obj.field[10][8] = 1;
  ck_assert_int_eq(type_figure(&obj, 9, 7), 7);
  obj.field[10][6] = 0;

  obj.field[11][7] = 1;
  ck_assert_int_eq(type_figure(&obj, 9, 7), 8);
  obj.field[9][7] = 0;

  obj.field[10][6] = 1;
  ck_assert_int_eq(type_figure(&obj, 10, 6), 9);
  obj.field[10][8] = 0;

  obj.field[9][7] = 1;
  ck_assert_int_eq(type_figure(&obj, 9, 7), 10);
  obj.field[10][6] = 0;

  obj.field[9][8] = 1;
  ck_assert_int_eq(type_figure(&obj, 9, 7), 12);
  obj.field[9][8] = 0;

  obj.field[9][6] = 1;
  ck_assert_int_eq(type_figure(&obj, 9, 6), 18);
  obj.field[9][6] = 0;

  obj.field[11][6] = 1;
  ck_assert_int_eq(type_figure(&obj, 9, 7), 14);
  obj.field[11][6] = 0;

  obj.field[11][8] = 1;
  ck_assert_int_eq(type_figure(&obj, 9, 7), 16);
  obj.field[9][7] = 0;
  obj.field[10][7] = 0;

  obj.field[11][9] = 1;
  obj.field[12][9] = 1;
  ck_assert_int_eq(type_figure(&obj, 11, 7), 13);
  obj.field[12][9] = 0;

  obj.field[10][9] = 1;
  ck_assert_int_eq(type_figure(&obj, 10, 9), 15);
  obj.field[10][9] = 0;

  obj.field[10][7] = 1;
  ck_assert_int_eq(type_figure(&obj, 10, 7), 11);
  obj.field[10][7] = 0;

  obj.field[12][7] = 1;
  ck_assert_int_eq(type_figure(&obj, 11, 7), 17);

  mem_work(&obj, 2);
}
END_TEST

START_TEST(test_is_rotate) {
  GameInfo_t obj;
  mem_work(&obj, 1);

  obj.field[9][6] = 1;
  obj.field[10][6] = 1;
  obj.field[11][6] = 1;
  obj.field[12][6] = 1;
  ck_assert_int_eq(is_rotate(&obj, 9, 6, 1), 0);
  obj.field[10][6] = 0;
  obj.field[11][6] = 0;
  obj.field[12][6] = 0;

  obj.field[9][7] = 1;
  obj.field[9][8] = 1;
  obj.field[9][9] = 1;
  ck_assert_int_eq(is_rotate(&obj, 9, 6, 2), 0);
  obj.field[9][8] = 0;
  obj.field[9][9] = 0;

  obj.field[10][6] = 1;
  obj.field[10][5] = 1;
  ck_assert_int_eq(is_rotate(&obj, 9, 6, 3), 0);
  obj.field[10][6] = 0;
  obj.field[10][5] = 0;

  obj.field[10][7] = 1;
  obj.field[10][8] = 1;
  ck_assert_int_eq(is_rotate(&obj, 9, 6, 5), 0);
  obj.field[9][6] = 0;
  obj.field[10][8] = 0;

  obj.field[10][8] = 1;
  obj.field[11][8] = 1;
  ck_assert_int_eq(is_rotate(&obj, 9, 7, 4), 0);
  obj.field[10][8] = 0;
  obj.field[11][8] = 0;

  obj.field[10][6] = 1;
  obj.field[11][6] = 1;
  ck_assert_int_eq(is_rotate(&obj, 9, 7, 6), 0);
  obj.field[11][6] = 0;

  obj.field[10][8] = 1;
  ck_assert_int_eq(is_rotate(&obj, 9, 7, 7), 0);
  obj.field[10][6] = 0;

  obj.field[11][7] = 1;
  ck_assert_int_eq(is_rotate(&obj, 9, 7, 8), 0);
  obj.field[9][7] = 0;

  obj.field[10][6] = 1;
  ck_assert_int_eq(is_rotate(&obj, 10, 6, 9), 0);
  obj.field[10][8] = 0;

  obj.field[9][7] = 1;
  ck_assert_int_eq(is_rotate(&obj, 9, 7, 10), 0);
  obj.field[10][6] = 0;

  obj.field[9][8] = 1;
  ck_assert_int_eq(is_rotate(&obj, 9, 7, 12), 0);
  obj.field[9][8] = 0;

  obj.field[9][6] = 1;
  ck_assert_int_eq(is_rotate(&obj, 9, 6, 18), 0);
  obj.field[9][6] = 0;

  obj.field[11][6] = 1;
  ck_assert_int_eq(is_rotate(&obj, 9, 7, 14), 0);
  obj.field[11][6] = 0;

  obj.field[11][8] = 1;
  ck_assert_int_eq(is_rotate(&obj, 9, 7, 16), 0);
  obj.field[9][7] = 0;
  obj.field[10][7] = 0;

  obj.field[11][9] = 1;
  obj.field[12][9] = 1;
  ck_assert_int_eq(is_rotate(&obj, 11, 7, 13), 0);
  obj.field[12][9] = 0;

  obj.field[10][9] = 1;
  ck_assert_int_eq(is_rotate(&obj, 10, 9, 15), 0);
  obj.field[10][9] = 0;

  obj.field[10][7] = 1;
  ck_assert_int_eq(is_rotate(&obj, 10, 7, 11), 0);
  obj.field[10][7] = 0;

  obj.field[12][7] = 1;
  ck_assert_int_eq(is_rotate(&obj, 11, 7, 17), 0);
  obj.field[12][7] = 0;

  mem_work(&obj, 2);
}
END_TEST

START_TEST(test_rotate_figure) {
  GameInfo_t obj;
  mem_work(&obj, 1);

  obj.field[9][6] = 1;
  obj.field[10][6] = 1;
  obj.field[11][6] = 1;
  obj.field[12][6] = 1;
  rotate_figure(&obj, 9, 6, 1);
  ck_assert_int_eq(obj.field[9][6], 0);
  ck_assert_int_eq(obj.field[11][6], 0);
  ck_assert_int_eq(obj.field[12][6], 0);
  ck_assert_int_eq(obj.field[10][5], 1);
  ck_assert_int_eq(obj.field[10][6], 1);
  ck_assert_int_eq(obj.field[10][7], 1);
  ck_assert_int_eq(obj.field[10][8], 1);

  rotate_figure(&obj, 10, 5, 2);
  ck_assert_int_eq(obj.field[10][5], 0);
  ck_assert_int_eq(obj.field[10][6], 1);
  ck_assert_int_eq(obj.field[10][7], 0);
  ck_assert_int_eq(obj.field[10][8], 0);
  ck_assert_int_eq(obj.field[9][6], 1);
  ck_assert_int_eq(obj.field[11][6], 1);
  ck_assert_int_eq(obj.field[12][6], 1);
  obj.field[9][6] = 0;
  obj.field[10][6] = 0;
  obj.field[11][6] = 0;
  obj.field[12][6] = 0;

  obj.field[0][1] = 1;
  obj.field[0][2] = 1;
  obj.field[1][0] = 1;
  obj.field[1][1] = 1;
  rotate_figure(&obj, 0, 1, 3);
  ck_assert_int_eq(obj.field[0][1], 0);
  ck_assert_int_eq(obj.field[0][2], 0);
  ck_assert_int_eq(obj.field[0][0], 1);
  ck_assert_int_eq(obj.field[1][0], 1);
  ck_assert_int_eq(obj.field[1][1], 1);
  ck_assert_int_eq(obj.field[2][1], 1);

  rotate_figure(&obj, 0, 0, 4);
  ck_assert_int_eq(obj.field[0][0], 0);
  ck_assert_int_eq(obj.field[2][1], 0);
  ck_assert_int_eq(obj.field[0][1], 1);
  ck_assert_int_eq(obj.field[0][2], 1);
  ck_assert_int_eq(obj.field[1][0], 1);
  ck_assert_int_eq(obj.field[1][1], 1);
  obj.field[0][1] = 0;
  obj.field[0][2] = 0;
  obj.field[1][0] = 0;
  obj.field[1][1] = 0;

  obj.field[0][0] = 1;
  obj.field[0][1] = 1;
  obj.field[1][1] = 1;
  obj.field[1][2] = 1;
  rotate_figure(&obj, 0, 0, 5);
  ck_assert_int_eq(obj.field[0][0], 0);
  ck_assert_int_eq(obj.field[1][2], 0);
  ck_assert_int_eq(obj.field[0][1], 1);
  ck_assert_int_eq(obj.field[1][0], 1);
  ck_assert_int_eq(obj.field[1][1], 1);
  ck_assert_int_eq(obj.field[2][0], 1);

  rotate_figure(&obj, 0, 1, 6);
  ck_assert_int_eq(obj.field[1][0], 0);
  ck_assert_int_eq(obj.field[2][0], 0);
  ck_assert_int_eq(obj.field[0][0], 1);
  ck_assert_int_eq(obj.field[0][1], 1);
  ck_assert_int_eq(obj.field[1][1], 1);
  ck_assert_int_eq(obj.field[1][2], 1);
  obj.field[0][0] = 0;
  obj.field[0][1] = 0;
  obj.field[1][1] = 0;
  obj.field[1][2] = 0;

  obj.field[0][1] = 1;
  obj.field[1][0] = 1;
  obj.field[1][1] = 1;
  obj.field[1][2] = 1;
  rotate_figure(&obj, 0, 1, 7);
  ck_assert_int_eq(obj.field[1][0], 0);
  ck_assert_int_eq(obj.field[0][1], 1);
  ck_assert_int_eq(obj.field[1][1], 1);
  ck_assert_int_eq(obj.field[1][2], 1);
  ck_assert_int_eq(obj.field[2][1], 1);

  rotate_figure(&obj, 0, 1, 8);
  ck_assert_int_eq(obj.field[0][1], 0);
  ck_assert_int_eq(obj.field[1][0], 1);
  ck_assert_int_eq(obj.field[1][1], 1);
  ck_assert_int_eq(obj.field[1][2], 1);
  ck_assert_int_eq(obj.field[2][1], 1);

  rotate_figure(&obj, 1, 0, 9);
  ck_assert_int_eq(obj.field[1][2], 0);
  ck_assert_int_eq(obj.field[0][1], 1);
  ck_assert_int_eq(obj.field[1][1], 1);
  ck_assert_int_eq(obj.field[1][0], 1);
  ck_assert_int_eq(obj.field[2][1], 1);

  rotate_figure(&obj, 0, 1, 10);
  ck_assert_int_eq(obj.field[2][1], 0);
  ck_assert_int_eq(obj.field[1][0], 1);
  ck_assert_int_eq(obj.field[1][0], 1);
  ck_assert_int_eq(obj.field[1][1], 1);
  ck_assert_int_eq(obj.field[1][2], 1);
  obj.field[0][1] = 0;

  obj.field[0][0] = 1;
  rotate_figure(&obj, 0, 0, 11);
  ck_assert_int_eq(obj.field[0][0], 0);
  ck_assert_int_eq(obj.field[1][0], 0);
  ck_assert_int_eq(obj.field[1][2], 0);
  ck_assert_int_eq(obj.field[0][1], 1);
  ck_assert_int_eq(obj.field[0][2], 1);
  ck_assert_int_eq(obj.field[1][1], 1);
  ck_assert_int_eq(obj.field[2][1], 1);

  rotate_figure(&obj, 0, 1, 12);
  ck_assert_int_eq(obj.field[1][1], 0);
  ck_assert_int_eq(obj.field[2][1], 0);
  ck_assert_int_eq(obj.field[0][0], 1);
  ck_assert_int_eq(obj.field[0][1], 1);
  ck_assert_int_eq(obj.field[0][2], 1);
  ck_assert_int_eq(obj.field[1][2], 1);

  rotate_figure(&obj, 0, 0, 13);
  ck_assert_int_eq(obj.field[0][0], 0);
  ck_assert_int_eq(obj.field[0][1], 0);
  ck_assert_int_eq(obj.field[0][2], 1);
  ck_assert_int_eq(obj.field[1][2], 1);
  ck_assert_int_eq(obj.field[2][1], 1);
  ck_assert_int_eq(obj.field[2][2], 1);

  rotate_figure(&obj, 0, 2, 14);
  ck_assert_int_eq(obj.field[0][2], 0);
  ck_assert_int_eq(obj.field[2][1], 0);
  ck_assert_int_eq(obj.field[2][2], 0);
  ck_assert_int_eq(obj.field[0][0], 1);
  ck_assert_int_eq(obj.field[1][0], 1);
  ck_assert_int_eq(obj.field[1][1], 1);
  ck_assert_int_eq(obj.field[1][2], 1);
  obj.field[0][0] = 0;

  obj.field[0][2] = 1;
  rotate_figure(&obj, 0, 2, 15);
  ck_assert_int_eq(obj.field[0][2], 0);
  ck_assert_int_eq(obj.field[1][1], 0);
  ck_assert_int_eq(obj.field[1][2], 0);
  ck_assert_int_eq(obj.field[0][0], 1);
  ck_assert_int_eq(obj.field[1][0], 1);
  ck_assert_int_eq(obj.field[2][0], 1);
  ck_assert_int_eq(obj.field[2][1], 1);

  rotate_figure(&obj, 0, 0, 16);
  ck_assert_int_eq(obj.field[1][1], 0);
  ck_assert_int_eq(obj.field[2][1], 0);
  ck_assert_int_eq(obj.field[0][0], 1);
  ck_assert_int_eq(obj.field[0][1], 1);
  ck_assert_int_eq(obj.field[0][2], 1);
  ck_assert_int_eq(obj.field[1][0], 1);

  rotate_figure(&obj, 0, 0, 17);
  ck_assert_int_eq(obj.field[0][0], 0);
  ck_assert_int_eq(obj.field[1][0], 0);
  ck_assert_int_eq(obj.field[0][1], 1);
  ck_assert_int_eq(obj.field[0][2], 1);
  ck_assert_int_eq(obj.field[1][2], 1);
  ck_assert_int_eq(obj.field[2][2], 1);

  rotate_figure(&obj, 0, 1, 18);
  ck_assert_int_eq(obj.field[0][1], 0);
  ck_assert_int_eq(obj.field[2][2], 0);
  ck_assert_int_eq(obj.field[0][2], 1);
  ck_assert_int_eq(obj.field[1][0], 1);
  ck_assert_int_eq(obj.field[1][1], 1);
  ck_assert_int_eq(obj.field[1][2], 1);

  mem_work(&obj, 2);
}
END_TEST

START_TEST(test_sum_of_line) {
  GameInfo_t obj;
  mem_work(&obj, 1);

  ck_assert_int_eq(sum_of_line(&obj, 0), 0);

  for (int j = 0; j < FIELD_WIDTH; j++) {
    obj.field[0][j] = 2;
  }

  ck_assert_int_eq(sum_of_line(&obj, 0), 20);

  mem_work(&obj, 2);
}
END_TEST

START_TEST(test_clear_lines) {
  GameInfo_t obj;
  mem_work(&obj, 1);
  obj.score = 0;

  for (int i = 16; i < FIELD_HEIGHT; i++) {
    for (int j = 0; j < FIELD_WIDTH; j++) {
      obj.field[i][j] = 2;
    }
  }
  clear_lines(&obj);
  for (int i = 16; i < FIELD_HEIGHT; i++) {
    for (int j = 0; j < FIELD_WIDTH; j++) {
      ck_assert_int_eq(obj.field[i][j], EMPTY_CELL);
    }
  }
  ck_assert_int_eq(obj.score, 1500);

  mem_work(&obj, 2);
}
END_TEST

START_TEST(test_rotating) {
  GameInfo_t obj;
  mem_work(&obj, 1);

  obj.field[9][6] = 1;
  obj.field[10][6] = 1;
  obj.field[11][6] = 1;
  obj.field[12][6] = 1;
  rotating(&obj);
  ck_assert_int_eq(obj.field[9][6], 0);
  ck_assert_int_eq(obj.field[11][6], 0);
  ck_assert_int_eq(obj.field[12][6], 0);
  ck_assert_int_eq(obj.field[10][5], 1);
  ck_assert_int_eq(obj.field[10][6], 1);
  ck_assert_int_eq(obj.field[10][7], 1);
  ck_assert_int_eq(obj.field[10][8], 1);

  mem_work(&obj, 2);
}
END_TEST

START_TEST(test_horizontal_move) {
  GameInfo_t obj;
  mem_work(&obj, 1);

  obj.field[19][4] = 1;
  obj.field[19][5] = 1;
  obj.field[19][6] = 1;
  obj.field[19][7] = 1;

  horizontal_move(&obj, 1);
  ck_assert_int_eq(obj.field[19][4], 0);
  ck_assert_int_eq(obj.field[19][5], 1);
  ck_assert_int_eq(obj.field[19][6], 1);
  ck_assert_int_eq(obj.field[19][7], 1);
  ck_assert_int_eq(obj.field[19][8], 1);

  horizontal_move(&obj, -1);
  ck_assert_int_eq(obj.field[19][4], 1);
  ck_assert_int_eq(obj.field[19][5], 1);
  ck_assert_int_eq(obj.field[19][6], 1);
  ck_assert_int_eq(obj.field[19][7], 1);
  ck_assert_int_eq(obj.field[19][8], 0);

  mem_work(&obj, 2);
}
END_TEST

START_TEST(test_huyna) {
  GameInfo_t obj;
  mem_work(&obj, 1);
  draw_borders();
  draw_field(obj.field);
  draw_info(&obj);
  for (int i = 0; i < 50; i++) {
    generate_random_figure(&obj);
  }
  mem_work(&obj, 2);
}
END_TEST

Suite *tetris_suite() {
  Suite *s = suite_create("Tetris");

  TCase *tc_core = tcase_create("Core");
  tcase_add_test(tc_core, test_update_action);
  tcase_add_test(tc_core, test_mem_work);
  tcase_add_test(tc_core, test_init_game);
  tcase_add_test(tc_core, test_update_score);
  tcase_add_test(tc_core, test_game_over);
  tcase_add_test(tc_core, test_bottom_collision);
  tcase_add_test(tc_core, test_right_collision);
  tcase_add_test(tc_core, test_left_collision);
  tcase_add_test(tc_core, test_side_shifting);
  tcase_add_test(tc_core, test_bottom_shifting);
  tcase_add_test(tc_core, test_stop_figure);
  tcase_add_test(tc_core, test_type_figure);
  tcase_add_test(tc_core, test_is_rotate);
  tcase_add_test(tc_core, test_rotate_figure);
  tcase_add_test(tc_core, test_sum_of_line);
  tcase_add_test(tc_core, test_clear_lines);
  tcase_add_test(tc_core, test_rotating);
  tcase_add_test(tc_core, test_horizontal_move);
  tcase_add_test(tc_core, test_huyna);
  suite_add_tcase(s, tc_core);

  return s;
}

int main() {
  Suite *s = tetris_suite();
  SRunner *sr = srunner_create(s);
  srunner_set_fork_status(sr, CK_NOFORK);
  srunner_run_all(sr, CK_ENV);
  int number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);
  return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}