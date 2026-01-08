# ====================================================
# Makefile для лабораторної роботи №2
# Компілює обидві частини: фільтр чисел + менеджер процесів
# ====================================================

CC = gcc
CFLAGS = -Wall -Wextra -std=c99
DOCKER_IMAGE = lab2_os

# ---- Частина 1: Фільтр чисел ----
PART1_SOURCE = lab2_task1.c
PART1_TARGET = number_filter

# ---- Частина 2: Менеджер процесів (Linux) ----
PART2_SOURCE = process_manager.c
PART2_TARGET = process_manager

# ---- Демо-версія частини 1 (без повідомлень) ----
PART1_DEMO_SOURCE = lab2_task1_demo.c
PART1_DEMO_TARGET = number_filter_demo

# Всі цілі
ALL_TARGETS = $(PART1_TARGET) $(PART1_DEMO_TARGET) $(PART2_TARGET)

# ====================================================
# ОСНОВНІ ПРАВИЛА КОМПІЛЯЦІЇ
# ====================================================

all: $(ALL_TARGETS)

# Частина 1 - Основний фільтр
$(PART1_TARGET): $(PART1_SOURCE)
	@echo "[1/3] Компіляція фільтра чисел..."
	@$(CC) $(CFLAGS) -o $@ $<
	@echo "  ✓ Створено: $@"

# Частина 1 - Демо-версія (без повідомлень)
$(PART1_DEMO_TARGET): $(PART1_DEMO_SOURCE)
	@echo "[2/3] Компіляція демо-версії..."
	@$(CC) $(CFLAGS) -o $@ $<
	@echo "  ✓ Створено: $@"

# Частина 2 - Менеджер процесів
$(PART2_TARGET): $(PART2_SOURCE)
	@echo "[3/3] Компіляція менеджера процесів..."
	@$(CC) $(CFLAGS) -o $@ $<
	@echo "  ✓ Створено: $@"

# ====================================================
# ДОПОМІЖНІ ПРАВИЛА
# ====================================================

# Очищення всіх файлів
clean:
	@echo "🧹 Очищення проекту..."
	@rm -f $(ALL_TARGETS) *.o
	@rm -f process_groups.cfg
	@rm -f output.txt test_output.txt numbers.txt
	@echo "  ✓ Всі файли очищено"

# Створення тестових файлів
examples:
	@echo "📄 Створення тестових файлів..."
	@echo "Приклад даних: 100 -50.5 25.75" > input.txt
	@echo "Температури: +25.3, -10.5, 15.7" > test_data.txt
	@echo "test 123 -45.6 +3.14 0" > simple_test.txt
	@mkdir -p examples
	@echo "  ✓ Тестові файли створено"

# ====================================================
# ТЕСТУВАННЯ ЧАСТИНИ 1
# ====================================================

test1: $(PART1_DEMO_TARGET) examples
	@echo ""
	@echo "🧪 ТЕСТУВАННЯ ЧАСТИНИ 1 (ФІЛЬТР ЧИСЕЛ)"
	@echo "========================================"
	@echo ""
	@echo "1. 📊 Базовий тест:"
	@echo "   Вхід: 'test 123 -45.6'"
	@echo "test 123 -45.6" | ./$(PART1_DEMO_TARGET)
	@echo ""
	@echo "2. ➕ Тільки додатні числа:"
	@echo "   Вхід: '10 -20 30 -40'"
	@echo "10 -20 30 -40" | ./$(PART1_DEMO_TARGET) --positive-only
	@echo ""
	@echo "3. 🔗 Демонстрація pipe:"
	@echo "   Вхід: 'b 20 a 10 c 30' | sort -n"
	@echo "b 20 a 10 c 30" | ./$(PART1_DEMO_TARGET) | sort -n
	@echo ""
	@echo "4. 📁 Читання з файлу:"
	@echo "   Вхід: ./$(PART1_DEMO_TARGET) < input.txt"
	@./$(PART1_DEMO_TARGET) < input.txt
	@echo ""
	@echo "5. 💾 Запис у файл:"
	@echo "   Вхід: echo 'x 100 y -200' | ./$(PART1_DEMO_TARGET) > output.txt"
	@echo "x 100 y -200" | ./$(PART1_DEMO_TARGET) > output.txt
	@echo "   Вміст output.txt:"
	@cat output.txt
	@echo ""

# ====================================================
# ТЕСТУВАННЯ ЧАСТИНИ 2
# ====================================================

test2: $(PART2_TARGET)
	@echo ""
	@echo "🧪 ТЕСТУВАННЯ ЧАСТИНИ 2 (МЕНЕДЖЕР ПРОЦЕСІВ)"
	@echo "============================================"
	@echo ""
	@echo "🚀 Запустіть програму: ./$(PART2_TARGET)"
	@echo ""
	@echo "📋 Приклад роботи:"
	@echo "   help                     # Показати довідку"
	@echo "   list                     # Показати всі процеси"
	@echo "   create test_group        # Створити групу"
	@echo "   run                      # Створити тестовий процес"
	@echo "   add <PID> test_group     # Додати процес до групи"
	@echo "   groups                   # Показати групи"
	@echo "   kill test_group          # Зупинити групу"
	@echo "   exit                     # Вихід"
	@echo ""

# Всі тести
test: test1 test2
	@echo "✅ Всі тести завершено!"
	@echo ""

# ====================================================
# DOCKER КОМАНДИ
# ====================================================

docker-build:
	@echo "🐳 Створення Docker образу..."
	@docker build -t $(DOCKER_IMAGE) .
	@echo "  ✓ Образ $(DOCKER_IMAGE) створено"

docker-run:
	@echo "🐳 Запуск Docker контейнера..."
	@echo "   Файли проекту будуть доступні в /workspace"
	@echo "   Для виходу введіть 'exit'"
	@docker run -it --rm -v $(PWD):/workspace $(DOCKER_IMAGE)

docker-clean:
	@echo "🐳 Очищення Docker..."
	@docker system prune -f
	@echo "  ✓ Docker очищено"

# ====================================================
# КОМАНДИ ДЛЯ ЛАБОРАТОРНОЇ
# ====================================================

# Запустити всі демонстрації
demo: all
	@echo ""
	@echo "🎬 ДЕМОНСТРАЦІЯ ЛАБОРАТОРНОЇ РОБОТИ №2"
	@echo "========================================"
	@echo ""
	@echo "Частина 1 - Фільтр чисел:"
	@echo "echo 'test 123 -45.6' | ./$(PART1_DEMO_TARGET)"
	@echo "test 123 -45.6" | ./$(PART1_DEMO_TARGET)
	@echo ""
	@echo "Частина 2 - Менеджер процесів:"
	@echo "./$(PART2_TARGET) --help"
	@./$(PART2_TARGET) 2>&1 | head -20

# Показати довідку
help:
	@echo ""
	@echo "📖 ДОВІДКА ПО MAKE КОМАНДАМ"
	@echo "============================"
	@echo ""
	@echo "🏗️  КОМПІЛЯЦІЯ:"
	@echo "  make all          - Скомпілювати всі програми"
	@echo "  make clean        - Очистити всі файли"
	@echo ""
	@echo "🧪 ТЕСТУВАННЯ:"
	@echo "  make test         - Запустити всі тести"
	@echo "  make test1        - Тестувати частину 1 (фільтр)"
	@echo "  make test2        - Тестувати частину 2 (менеджер)"
	@echo "  make demo         - Демонстрація роботи"
	@echo ""
	@echo "🐳 DOCKER:"
	@echo "  make docker-build - Зібрати Docker образ"
	@echo "  make docker-run   - Запустити Docker контейнер"
	@echo "  make docker-clean - Очистити Docker"
	@echo ""
	@echo "📄 ІНШЕ:"
	@echo "  make examples     - Створити тестові файли"
	@echo "  make help         - Показати цю довідку"
	@echo ""
	@echo "🎯 ЦІЛІ ПРОГРАМИ:"
	@echo "  ./number_filter      - Частина 1 (з повідомленнями)"
	@echo "  ./number_filter_demo - Частина 1 (без повідомлень)"
	@echo "  ./process_manager    - Частина 2 (менеджер процесів)"
	@echo ""

# ====================================================
# ФІКСОВАНІ ЦІЛІ
# ====================================================

.PHONY: all clean examples test test1 test2 demo docker-build docker-run docker-clean help