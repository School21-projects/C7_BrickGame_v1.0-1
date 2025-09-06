CC = gcc
CFLAGS = -std=c11 -Wall -Werror -Wextra
GCOV_FLAGS = -fprofile-arcs -ftest-coverage
CHECK_FLAGS = -lcheck -lm -lpthread -lrt -lsubunit

BUILD_DIR = ./build
SRC = ./brick_game/tetris/tetris.c ./gui/cli/tetris_interface.c
MAIN = ./main.c
HEADER = s21_brick_game.h
TEST = ./tests/tetris_test.c

all: install

install: $(BUILD_DIR)/tetris
	touch $(BUILD_DIR)/high_score.txt
	echo 0 > $(BUILD_DIR)/high_score.txt

$(BUILD_DIR)/tetris: $(SRC) $(MAIN) $(HEADER) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $(BUILD_DIR)/tetris $(MAIN) $(SRC) -lncurses

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

uninstall: clean
	rm -rf $(BUILD_DIR)

test: uninstall clean
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $(BUILD_DIR)/tetris_test --coverage $(SRC) $(TEST) $(CHECK_FLAGS) -lncurses
	./$(BUILD_DIR)/tetris_test

gcov_report: uninstall clean
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $(BUILD_DIR)/tetris_test --coverage $(SRC) $(TEST) $(CHECK_FLAGS) -lncurses
	./$(BUILD_DIR)/tetris_test
	lcov -t "tetris" -o $(BUILD_DIR)/tetris.info --no-external -c -d .
	genhtml -o report $(BUILD_DIR)/tetris.info
	open report/index.html

style:
	clang-format -n $(SRC) $(MAIN) $(TEST)

dvi:
	doxygen doxyfile/Doxyfile
	open doxygen/html/index.html

dist: install
	rm -rf dist.tar.gz
	tar -cvzf dist.tar.gz build/tetris

clean:
	rm -rf $(BUILD_DIR)
	rm -rf report
	rm -rf doxygen
	rm -rf *.gz

rebuild: clean all