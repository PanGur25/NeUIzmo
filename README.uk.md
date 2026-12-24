<picture>
  <source media="(prefers-color-scheme: dark)" srcset="neuizmo-logo-dark.svg">
  <img alt="NeUIzmo" src="neuizmo-logo-light.svg" width="700">
</picture>

[English](README.md) · **Українська**

Набір елементів [Neuklear](https://github.com/PanGur25/Neuklear) для роботи з 3D і не тільки, у дусі
[ImGuizmo](https://github.com/CedricGuillemet/ImGuizmo). Написано на чистому C.

![Приклад](images/sample.png)

## Елементи

Гізмо, осі виду, часова шкала, редактор вузлів, векторний редактор, редактор кривих і повзунок масштабу. Кожен
описано в [DESCRIPTION.ukr.md](_Documents/DESCRIPTION.ukr.md). Усе лежить у цьому репозиторії, завантажувати нічого не треба.

## Збірка прикладу

У Windows із MSVC:

```bat
build.bat
```

З'явиться `build\neuizmo.exe`. Прикладу потрібен OpenGL 3.3. Його вигляд – таблиця стилю
`build\styles\renaissance.nks`, текстовий файл, який можна змінити. Мову стилів описано в
[Neuklear](https://github.com/PanGur25/Neuklear/blob/main/resource/styles/README.uk.md).

`debug\test.bat` збирає й запускає тест прикладу. Вікна він не відкриває.

| Клавіша | Що робить |
|---|---|
| Ліва кнопка миші | Вибрати куб, тягнути ручку гізмо |
| Коліщатко | Відстань камери |
| Затиснуте коліщатко, із `Shift` | Обертати камеру, зсувати |
| Затиснута права кнопка | Вільний політ: миша озирається, `W` `A` `S` `D` або стрілки летять, `E` `Q` вгору та вниз, `Shift` швидше, коліщатко міняє швидкість |
| `1` `2` `3` | Увімкнути чи вимкнути рух, обертання, масштаб |
| `L` | Осі об'єкта або світу |
| `Ctrl` | Прив'язка до кроку, поки натиснуто |
| `Esc` | Скасувати перетягування |

Клітинка сітки – 1 одиниця. Коли камера віддаляється, їх змінюють клітинки по 10, а потім по 100, як у Blender.

## Що де лежить

| Тека | Що це |
|---|---|
| `src` | Міст між Winzigizmo і Neuklear |
| `example` | Приклад: сцена, камера, малювання через OpenGL, панелі |
| `debug` | Тест прикладу |
| `_Documents` | Опис елементів |
| `libs` | Готові копії Neuklear і Winzigizmo, див. [libs/README.md](libs/README.md) |

Зміни записано в [журналі змін](_Documents/CHANGELOG.ukr.md).

## Ліцензія

На вибір: суспільне надбання ([Unlicense](https://unlicense.org)) або Boost Software License 1.0.
Повний текст – у файлі [LICENSE](LICENSE).
