# Компилятор и флаги
CXX = g++
CXXFLAGS = -std=c++17 -Iinclude -Idomain -I/usr/include -I/usr/include/gtest

# Библиотеки ODB, PostgreSQL и GoogleTest
LIBS = -lodb-pgsql -lodb -lpq -lgtest -lgtest_main -lpthread

# Исходные файлы (ваш main.cpp для тестов + все репозитории + сгенерированные ODB файлы)
SRCS = tests/main.cpp \
       repository/Database.cpp \
       service/client_repository.cpp \
       service/trainer_repository.cpp \
       service/schedule_repository.cpp \
       service/dance_style_repository.cpp \
       service/booking_repository.cpp \
       service/trainerstyle_repository.cpp \
       domain/client-odb.cxx \
       domain/trainer-odb.cxx \
       domain/schedule-odb.cxx \
       domain/dance_style-odb.cxx \
       domain/booking-odb.cxx \
       domain/trainerstyles-odb.cxx

# Объектные файлы
OBJS = $(SRCS:.cpp=.o)
OBJS := $(OBJS:.cxx=.o)

# Имя исполняемого файла (тестовый бинарник)
TARGET = run_tests

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

%.o: %.cxx
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)