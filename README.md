# DanceStudio

# Зависимости
# Нужно становить всё необходимое в терминале WSL:
sudo apt update
sudo apt install postgresql postgresql-contrib cmake g++ libpq-dev libodb-dev libodb-pgsql-dev odb

# Настройка подключения к базе данных
# В PowerShell от имени администратора:
net start postgresql-x64-18


# Создать базу данных ds_STP надо вручную на Windows. 
# (Или в WSL: createdb -h $WIN_IP -U postgres ds_STP)

# Применение SQL-скрипта при инициализации:
psql -h $WIN_IP -U postgres -d ds_STP -f sql/init.sql

# Сборка проекта
rm -rf build
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j

# Запуск приложения
EQDB_USER=postgres EQDB_PASS=postgres EQDB_NAME=ds_STP EQDB_HOST=$(ip route show | grep -i default | awk '{print $3}') ./build/dancestudio