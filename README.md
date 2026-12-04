# CryptoProg

Практическое задание № 4 по дисциплине «Технологии и методы программирования».
Использование криптографических библиотек. C++17, Crypto++.

## Установка и сборка (Arch Linux)

```bash
sudo pacman -S --needed gcc make crypto++
make -C hash
make -C cipher
```

## Хеширование SHA-256

```bash
./hash/hash example.txt
sha256sum example.txt
```

## AES-256-CBC

```bash
./cipher/cipher encrypt example.txt example.enc
./cipher/cipher decrypt example.enc restored.txt
cmp example.txt restored.txt && echo 'Files are identical'
```

В обоих случаях введите одинаковый пароль. Пароль читается со стандартного ввода (при интерактивном вводе отображается терминалом).
Ключ: PBKDF2-HMAC-SHA256, 600 000 итераций, случайная соль 16 байт.
Формат зашифрованного файла: соль (16 байт), IV (16 байт), шифротекст AES-256-CBC с PKCS#7.

Это учебный пример CBC: он не аутентифицирует шифротекст, не гарантирует обнаружение неверного пароля или изменения данных и загружает файл целиком в память. Для реальных данных нужен аутентифицированный режим или отдельный MAC.

## Тестирование

```bash
./test.sh
```

Проверяются текстовый, двоичный и пустой файлы, русский текст в UTF-8 с кириллическим именем файла и паролем, совпадение SHA-256 с `sha256sum`, восстановление содержимого через `cmp` и различие двух результатов шифрования при одном пароле.

## Debian
    sudo apt install build-essential libcrypto++-dev
    make -C hash && make -C cipher
