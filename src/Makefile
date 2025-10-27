# Компилятор и флаги
CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -g
GCOV_FLAGS = -fprofile-arcs -ftest-coverage

# Платформозависимые флаги линковки
UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Linux)
	LDFLAGS = -lcheck -lm -lpthread -lrt -lsubunit
	OPEN_BROWSER = xdg-open gcov_report/index.html > /dev/null 2>&1 &
endif
ifeq ($(UNAME_S),Darwin)
	LDFLAGS = -lcheck
	OPEN_BROWSER = open gcov_report/index.html
endif

# Пути
SRC_DIR = def
TEST_DIR = tests
OBJ_DIR = build
GCOV_OBJ_DIR = build_gcov
BIN_TEST = s21_test
GCOV_BIN = s21_test_gcov
STATIC_LIB = s21_decimal.a

INCLUDES = -I.

# Исходники
SRC = $(shell find $(SRC_DIR) -name '*.c')
TEST_SRC = $(wildcard $(TEST_DIR)/*.c)

# Объекты
OBJ = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRC))
TEST_OBJ = $(TEST_SRC:$(TEST_DIR)/%.c=$(OBJ_DIR)/%.o)

GCOV_OBJ = $(patsubst $(SRC_DIR)/%.c,$(GCOV_OBJ_DIR)/%.o,$(SRC))
GCOV_TEST_OBJ = $(TEST_SRC:$(TEST_DIR)/%.c=$(GCOV_OBJ_DIR)/%.o)

# ==================== Цели ====================

.PHONY: rebuild all clean test gcov_report valgrind_test

rebuild: clean all

all: $(STATIC_LIB)

# Сборка статической библиотеки
$(STATIC_LIB): $(OBJ)
	ar rcs $@ $^

# ==================== Компиляция ====================

# Автоматическое создание директорий для объектов
define make-dir
@mkdir -p $(dir $@)
endef

# Компиляция .o из исходников
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(make-dir)
	$(CC) $(CFLAGS) -c $< -o $@ $(INCLUDES)

$(OBJ_DIR)/%.o: $(TEST_DIR)/%.c
	$(make-dir)
	$(CC) $(CFLAGS) -c $< -o $@ $(INCLUDES)

# Компиляция .o с флагами gcov
$(GCOV_OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(make-dir)
	$(CC) $(CFLAGS) $(GCOV_FLAGS) -c $< -o $@ $(INCLUDES)

$(GCOV_OBJ_DIR)/%.o: $(TEST_DIR)/%.c
	$(make-dir)
	$(CC) $(CFLAGS) $(GCOV_FLAGS) -c $< -o $@ $(INCLUDES)

# ==================== Тестирование ====================

$(BIN_TEST): $(STATIC_LIB) $(OBJ) $(TEST_OBJ)
	$(CC) $(CFLAGS) -o $(BIN_TEST) $(TEST_OBJ) $(OBJ) $(LDFLAGS)

test: $(BIN_TEST)
	./$(BIN_TEST)

valgrind_test: $(BIN_TEST)
	@echo "Running tests under Valgrind..."
	@valgrind --leak-check=full --error-exitcode=1 --quiet ./$(BIN_TEST)
	@echo "No memory leaks or errors detected by Valgrind."

# ==================== Покрытие ====================

gcov_report: $(GCOV_OBJ) $(GCOV_TEST_OBJ)
	$(CC) $(CFLAGS) $(GCOV_FLAGS) -o $(GCOV_BIN) $(GCOV_TEST_OBJ) $(GCOV_OBJ) $(LDFLAGS) --coverage
	./$(GCOV_BIN) || true  # Игнорируем ошибки при выполнении тестов
	lcov -t "$(PROJECT)" -o coverage.info -c -d .
	lcov --remove coverage.info '*/tests/*' -o coverage.info
	genhtml coverage.info -o gcov_report
	@echo "Coverage report generated in ./gcov_report/index.html"
	$(OPEN_BROWSER)

# ==================== Очистка ====================

clean:
	rm -rf $(OBJ_DIR) $(GCOV_OBJ_DIR) *.a *.gcno *.gcda *.gcov $(BIN_TEST) $(GCOV_BIN) coverage.info gcov_report

# ==================== Тестирование стиля ====================

docker_check:
	cd ../materials/build && sudo bash run.sh

style_check:
	clang-format -i -style=Google $(SRC)
	cppcheck --enable=all --suppress=missingIncludeSystem $(SRC) $(TEST_SRC)