# PC - LAB7

# Роли
## Илья 1
## Вова 2
## Леша 3

Лабораторная работа #7 (Programarea Calculatoarelor, UTM).

## Сборка и запуск

Windows (PowerShell):

```powershell
New-Item -ItemType Directory -Force build | Out-Null
gcc -Wall -Wextra -g src/main.c -o build/app.exe
.\build\app.exe
```

Linux / macOS:

```bash
mkdir -p build
gcc -Wall -Wextra -g src/main.c -o build/app
./build/app
```

## Как подключиться одногруппникам

1. Склонировать репозиторий:
   ```bash
   git clone https://github.com/Kloowy/LAB7.git
   cd LAB7
   ```
2. Создать свою ветку для работы:
   ```bash
   git checkout -b feature/<твое-имя>
   ```
3. После изменений запушить ветку и открыть Pull Request:
   ```bash
   git add .
   git commit -m "feat: описание изменений"
   git push -u origin feature/<твое-имя>
   ```
