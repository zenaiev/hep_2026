# zpeak

Навчальний приклад до лекції «Вступ до сучасної розробки ПЗ у ФВЕ».

Програма генерує розпади Z → μμ, рахує інваріантну масу у **Fortran**, заповнює
гістограму і фітує пік за допомогою **ROOT** (C++). Результат: файли `zpeak.pdf` і `zpeak.root`.

## Що потрібно

CMake ≥ 3.25, компілятори C++17 і Fortran, ROOT. На Fedora, AlmaLinux (потрібні права
адміністратора) і macOS усе встановлює скрипт `ci/install-deps.sh`.

## Збірка, тести, запуск

```sh
cmake -S . -B zpeak-files                         # налаштувати
cmake --build zpeak-files                         # зібрати
ctest --test-dir zpeak-files --output-on-failure  # протестувати
./zpeak-files/zpeak                               # запустити: 100000 подій
./zpeak-files/zpeak 5000                          # інша кількість подій
cmake --install zpeak-files --prefix ~/zpeak-install
```

## Перевірки

| Команда | Що перевіряє |
|---|---|
| `ci/build.sh default` | звичайна збірка і тести |
| `ci/build.sh strict` | суворі попередження, кожне з них є помилкою |
| `ci/build.sh sanitize` | пам'ять і невизначена поведінка (санітайзери) |
| `ci/build.sh tidy` | статичний аналіз clang-tidy |
| `ci/quality.sh` | форматування, Valgrind, документація |

## Структура

| Шлях | Вміст |
|---|---|
| `src/kinematics.f90` | інваріантна маса, Fortran |
| `include/zpeak/Kinematics.h` | оголошення цієї функції для C++ |
| `src/Generator.cpp`, `src/PeakFit.cpp` | генератор подій і фіт, C++ і ROOT |
| `app/main.cpp` | програма |
| `tests/` | тести |
| `CMakeLists.txt` | збірка |
| `.github/workflows/ci.yml`, `.gitlab-ci.yml` | CI для GitHub і GitLab |
| `ci/` | скрипти, спільні для обох CI, і `Dockerfile` для готового образу |
| `LICENSE` | ліцензія |

## CI

GitHub і GitLab шукають файли CI лише у **корені** репозиторію, тому тут, у підкаталозі,
вони не запускаються. Щоб побачити CI в дії, скопіюйте цей каталог у власний новий репозиторій:

```sh
cp -r example ~/zpeak && cd ~/zpeak
git init && git add . && git commit -m "Add zpeak example"
```

## Ліцензія

BSD 3-Clause, див. [LICENSE](LICENSE). Код можна вільно використовувати, змінювати й
поширювати, якщо зберегти текст ліцензії та ім'я автора.
