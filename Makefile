# Папка, где лежит CMakeLists.txt для тестов
TEST_DIR = test
BUILD_DIR = $(TEST_DIR)/build
TARGET = repository_tests

# По умолчанию — сборка
all: build

# Конфигурация и сборка
build:
	cmake -B $(BUILD_DIR) -S $(TEST_DIR)
	cmake --build $(BUILD_DIR) -j

# Запуск тестов
run: build
	./$(BUILD_DIR)/$(TARGET)

# Очистка
clean:
	rm -rf $(BUILD_DIR)