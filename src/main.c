#include "s21_brick_game.h"

int main() {
  GameInfo_t obj;

  start_screen();
  mem_work(&obj, 1);
  init_game(&obj);
  game_loop(&obj);
  mem_work(&obj, 2);
  endwin();

  return 0;
}