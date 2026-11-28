# Лабораторна робота №2 — варіант 11

Тема: адресний простір і віртуальна пам'ять. Мова C, Linux.

## Запуск у Ubuntu (VM або WSL2)
Розпакувати архів, перейти у lab2:
```bash
cd lab2
sudo apt update
sudo apt install build-essential strace util-linux time manpages-dev
sh check_env.sh
make
./part1-maps/maps
make -C part2-asan run
make -C part2-asan plain
./part4-pagefaults/pagefaults 4096
gcc -std=c11 -Wall -Wextra -g part4-pagefaults/pagefaults_populate.c -o part4-pagefaults/pagefaults_populate
./part4-pagefaults/pagefaults_populate 4096
seq 1 1000000 > ~/numbers.txt
./part5-mmap/mmap_read ~/numbers.txt
```

У кожній частині є answers.md з поясненнями; у part3-translation — розв'язок саме варіанта 11. results/ містить фактичні журнали запусків у доступному Linux (Debian 13, x86_64), не у вашій VM. Перед здачею варто повторити виміри у власній VM, як вимагає методичка.

Обмеження наданого середовища: LeakSanitizer і strace заблоковані ptrace; /usr/bin/time відсутній (проведено альтернативне вимірювання wait4), drop_caches та swap недоступні без привілеїв. Усі шість виправлених програм пройшли AddressSanitizer з відключеним тільки недоступним LeakSanitizer, а також звичайні запуски. Для повної перевірки витоків у VM використайте звичайний make -C part2-asan run. Бонусні виміри seq/stride/rand проведені; дослід swap не проведено.

Вихідні файли, Makefile та оригінальні методички у форматі MD збережені. Відповіді заповнені у MD (за вимогами дозволено MD або DOCX).
