#!/bin/bash

# цвета для вывода
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# находим все .c файлы в папке
labs=()
for file in *.c; do
    [ -f "$file" ] && labs+=("$file")
done

# есть один файл хоть
if [ ${#labs[@]} -eq 0 ]; then
    echo -e "${RED}Нет файлов .c в текущей папке!${NC}"
    exit 1
fi

echo "Лабораторный менеджер запущен (для выхода нажмите Ctrl+C)"

while true; do
    echo ""
    echo "Выберите лабораторную:"

    # вывод меню
    for i in "${!labs[@]}"; do
        echo "$((i+1)). ${labs[$i]}"
    done
    echo "q. Выход"

    read -p "Ваш выбор: " choice

    # проверка выхода
    if [[ "$choice" == "q" || "$choice" == "exit" ]]; then
        echo "Выход из программы"
        exit 0
    fi

    # норм номер
    if ! [[ "$choice" =~ ^[0-9]+$ ]] || [ "$choice" -lt 1 ] || [ "$choice" -gt "${#labs[@]}" ]; then
        echo -e "${RED}Ошибка: введите корректный номер лабораторной${NC}"
        continue
    fi

    # получаем выбранный исходник и имя бинарника
    idx=$((choice-1))
    source_file="${labs[$idx]}"
    binary_file="./${source_file%.c}"

    echo "Выбрана лабораторная: $source_file"

    # компиляция при необходимости
    if [ ! -f "$binary_file" ] || [ "$source_file" -nt "$binary_file" ]; then
        echo -e "${YELLOW}Компиляция $source_file...${NC}"
        if gcc "$source_file" -o "$binary_file"; then
            echo -e "${GREEN}Компиляция успешно завершена${NC}"
        else
            echo -e "${RED}Ошибка компиляции!${NC}"
            continue
        fi
    else
        echo -e "${GREEN}Бинарный файл уже существует${NC}"
    fi

    # делаем бинарник исполняемым
    [ ! -x "$binary_file" ] && chmod +x "$binary_file"

    # запуск 
    echo -e "${YELLOW}Запуск $binary_file...${NC}"
    echo "========================================="
    "$binary_file"
    echo "========================================="
    echo -e "${GREEN}Лабораторная завершена${NC}"
done
