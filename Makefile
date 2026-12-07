# Компилятор и флаги
CXX = g++
CXXFLAGS = -std=c++17 -Iinclude -Iinclude/domain -I/usr/include

# Библиотеки ODB и PostgreSQL
LIBS = -lodb-pgsql -lodb -lpq

# Исходные файлы
SRCS = repository/Database.cpp \
       service/client_repository.cpp \
       service/trainer_repository.cpp \
       service/schedule_repository.cpp \
       service/dance_style_repository.cpp \
       service/booking_repository.cpp \
       service/trainerstyle_repository.cpp

# Объектные файлы
OBJS = $(SRCS:.cpp=.o)

# Имя исполняемого файла
TARGET = dancestudio

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)